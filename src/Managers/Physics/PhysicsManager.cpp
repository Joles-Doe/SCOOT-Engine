#include "PhysicsManager.h"

void PhysicsManager::ResolveCollisions(const std::vector<std::shared_ptr<Object>>& objects)
{
    auto physObjects = CreateCollisionList(objects);

    auto grid = BuildSpatialGrid(physObjects);

    auto pairs = FindCollisionPairs(grid);

    for (const auto& [a, b] : pairs)
    {
        PhysicsData& objectA = physObjects[a];
        PhysicsData& objectB = physObjects[b];

        CollisionInfo info;
        switch (objectA.colliderType)
        {
        case ColliderType::BOX:
            switch (objectB.colliderType)
            {
            case ColliderType::BOX:
                info = BoxToBoxCollision(objectA, objectB);
                break;
            case ColliderType::SPHERE:
                info = BoxToSphereCollision(objectA, objectB);
                break;
            }
            break;
        case ColliderType::SPHERE:
            switch (objectB.colliderType)
            {
            case ColliderType::BOX:
                info = BoxToSphereCollision(objectB, objectA);
                // normal needs to be reversed if sphere is objectA
                info.normal = -info.normal;
                break;
            case ColliderType::SPHERE:
                info = SphereToSphereCollision(objectA, objectB);
                break;
            }
            break;
        }

        // collision
        if (info.collided)
        {

        }
    }
}

std::vector<PhysicsData> PhysicsManager::CreateCollisionList(const std::vector<std::shared_ptr<Object>>& objects)
{
    std::vector<PhysicsData> list;
    list.reserve(objects.size());

    for (const auto& obj : objects)
    {
        if (!obj) continue;

        auto* transform = obj->TryGetComponent<Transform>();
        if (!transform) continue;

        PhysicsData data;

        data.transform = transform;
        data.rigidbody = obj->TryGetComponent<Rigidbody>();

        if (auto* box = obj->TryGetComponent<BoxCollider>())
        {
            data.colliderType = ColliderType::BOX;
            data.box = box;
        }
        else if (auto* sphere = obj->TryGetComponent<SphereCollider>())
        {
            data.colliderType = ColliderType::SPHERE;
            data.sphere = sphere;
        }
        else
        {
            continue;
        }

        list.push_back(data);
    }

    return list;
}

AABB PhysicsManager::GetObjectWorldBounds(const PhysicsData& data)
{
    switch (data.colliderType)
    {
    case ColliderType::BOX:
        return GetObjectWorldBounds(*data.box, *data.transform);
    case ColliderType::SPHERE:
        return GetObjectWorldBounds(*data.sphere, *data.transform);
    default:
        return {};
    }
}

AABB PhysicsManager::GetObjectWorldBounds(const BoxCollider& collider, const Transform& transform)
{
    glm::mat3 linear = GetLinearTransform(transform);

    glm::vec3 center = transform.position + linear * collider.offset;

    glm::vec3 extents =
        glm::abs(linear[0]) * collider.halfExtents.x +
        glm::abs(linear[1]) * collider.halfExtents.y +
        glm::abs(linear[2]) * collider.halfExtents.z;

    return {
        center - extents,
        center + extents
    };
}

AABB PhysicsManager::GetObjectWorldBounds(const SphereCollider& collider, const Transform& transform)
{
    glm::mat3 linear = GetLinearTransform(transform);

    glm::vec3 center = transform.position + linear * collider.offset;

    glm::vec3 extents;
    for (int axis = 0; axis < 3; ++axis)
    {
        glm::vec3 row(
            linear[0][axis],
            linear[1][axis],
            linear[2][axis]);

        extents[axis] = glm::length(row) * collider.radius;
    }

    return {
        center - extents,
        center + extents
    };
}

CollisionInfo PhysicsManager::BoxToBoxCollision(const PhysicsData& boxA, const PhysicsData& boxB)
{
    CollisionInfo info;

    glm::mat3 linearA = GetLinearTransform(*boxA.transform);
    glm::mat3 linearB = GetLinearTransform(*boxB.transform);

    glm::vec3 centerA = boxA.transform->position + linearA * boxA.box->offset;
    glm::vec3 centerB = boxB.transform->position + linearB * boxB.box->offset;

    glm::vec3 extentsA = boxA.box->halfExtents * glm::abs(boxA.transform->scale);

    glm::vec3 extentsB = boxB.box->halfExtents * glm::abs(boxB.transform->scale);

    glm::mat3 axesA;
    glm::mat3 axesB;
    for (int i = 0; i < 3; ++i)
    {
        // early return if scale is 0
        if (glm::dot(linearA[i], linearA[i]) == 0.0f ||
            glm::dot(linearB[i], linearB[i]) == 0.0f)
        {
            return info;
        }

        axesA[i] = glm::normalize(linearA[i]);
        axesB[i] = glm::normalize(linearB[i]);
    }

    glm::vec3 centerDifference = centerB - centerA;

    float minimumOverlap = -1.0f;
    glm::vec3 normal(0.0f);

    // check each axis
    for (int i = 0; i < 3; ++i)
    {
        if (!CheckAxis(axesA[i], axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
        if (!CheckAxis(axesB[i], axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
    }

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            glm::vec3 axis = glm::cross(axesA[i], axesB[j]);

            if (!CheckAxis(axis, axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
        }
    }

    info.collided = true;
    info.normal = normal;
    info.penetrationDepth = minimumOverlap;
    // box to box contact generation is separate
    
    return info;
}

CollisionInfo PhysicsManager::BoxToSphereCollision(const PhysicsData& box, const PhysicsData& sphere)
{
    CollisionInfo info;

    glm::vec3 sphereCenter = sphere.transform->position + GetLinearTransform(*sphere.transform) * sphere.sphere->offset;

    // assumes scale is uniform
    float radius = sphere.sphere->radius * glm::abs(sphere.transform->scale.x);

    glm::mat3 linear = GetLinearTransform(*box.transform);
    glm::vec3 boxCenter = box.transform->position + linear * box.box->offset;
    glm::vec3 extents = box.box->halfExtents * glm::abs(box.transform->scale);

    glm::mat3 orientation;
    orientation[0] = glm::normalize(linear[0]);
    orientation[1] = glm::normalize(linear[1]);
    orientation[2] = glm::normalize(linear[2]);

    glm::vec3 localCenter = glm::transpose(orientation) * (sphereCenter - boxCenter);

    glm::vec3 closestPoint = glm::clamp(
        localCenter,
        -extents,
        extents);

    glm::vec3 difference = closestPoint - localCenter;
    float distanceSquared = glm::dot(difference, difference);

    if (distanceSquared > radius * radius) return info;

    info.collided = true;

    if (distanceSquared > 0.0f)
    {
        float distance = glm::sqrt(distanceSquared);

        info.normal = -(orientation * (difference / distance));
        info.penetrationDepth = radius - distance;
        info.point = boxCenter + orientation * closestPoint;
    }
    else
    {
        glm::vec3 faceDistances = extents - glm::abs(localCenter);

        int axis = 0;
        if (faceDistances.y < faceDistances[axis]) axis = 1;
        if (faceDistances.z < faceDistances[axis]) axis = 2;

        glm::vec3 outward(0.0f);
        outward[axis] = localCenter[axis] >= 0.0f ? 1.0f : -1.0f;

        info.normal = orientation * outward;
        info.penetrationDepth = radius + faceDistances[axis];

        closestPoint = localCenter;
        closestPoint[axis] = outward[axis] * extents[axis];

        info.point = boxCenter + orientation * closestPoint;
    }

    return info;
}

CollisionInfo PhysicsManager::SphereToSphereCollision(const PhysicsData& sphereA, const PhysicsData& sphereB)
{
    CollisionInfo info;

    // assumes scale is uniform
    glm::vec3 scaleA = glm::abs(sphereA.transform->scale);
    glm::vec3 scaleB = glm::abs(sphereB.transform->scale);

    glm::vec3 centerA = sphereA.transform->position + GetLinearTransform(*sphereA.transform) * sphereA.sphere->offset;
    glm::vec3 centerB = sphereB.transform->position + GetLinearTransform(*sphereB.transform) * sphereB.sphere->offset;

    float radiusA = sphereA.sphere->radius * scaleA.x;
    float radiusB = sphereB.sphere->radius * scaleB.x;

    glm::vec3 difference = centerB - centerA;
    float distanceSquared = glm::dot(difference, difference);
    float radiusSum = radiusA + radiusB;

    if (distanceSquared > radiusSum * radiusSum) return info;

    float distance = glm::sqrt(distanceSquared);

    if (distance > 0.000001f) info.normal = difference / distance;
    else info.normal = glm::vec3(1, 0, 0);

    info.collided = true;
    info.penetrationDepth = radiusSum - distance;

    glm::vec3 pointA = centerA + info.normal * radiusA;
    glm::vec3 pointB = centerB - info.normal * radiusB;

    info.point = (pointA + pointB) * 0.5f;

    return info;
}

PhysicsManager::GridCell PhysicsManager::GetCell(const glm::vec3& position)
{
    return {
        static_cast<int>(glm::floor(position.x / CellSize)),
        static_cast<int>(glm::floor(position.y / CellSize)),
        static_cast<int>(glm::floor(position.z / CellSize))
    };
}

PhysicsManager::SpatialGrid PhysicsManager::BuildSpatialGrid(const std::vector<PhysicsData>& objects)
{
    SpatialGrid grid;

    for (std::size_t i = 0; i < objects.size(); ++i)
    {
        AABB bounds = GetObjectWorldBounds(objects[i]);

        GridCell minCell = GetCell(bounds.min);
        GridCell maxCell = GetCell(bounds.max);

        for (int x = minCell[0]; x <= maxCell[0]; ++x)
        {
            for (int y = minCell[1]; y <= maxCell[1]; ++y)
            {
                for (int z = minCell[2]; z <= maxCell[2]; ++z)
                {
                    grid[{ x, y, z }].push_back(i);
                }
            }
        }
    }

    return grid;
}

std::vector<PhysicsManager::CollisionPair> PhysicsManager::FindCollisionPairs(const SpatialGrid& grid)
{
    std::vector<CollisionPair> pairs;

    for (const auto& [cell, indices] : grid)
    {
        for (std::size_t i = 0; i < indices.size(); ++i)
        {
            for (std::size_t j = i + 1; j < indices.size(); ++j)
            {
                pairs.emplace_back(indices[i], indices[j]);
            }
        }
    }

    std::sort(pairs.begin(), pairs.end());

    pairs.erase(
        std::unique(pairs.begin(), pairs.end()),
        pairs.end()
    );

    return pairs;
}
