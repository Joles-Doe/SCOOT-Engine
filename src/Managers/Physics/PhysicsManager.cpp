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

        // collision detection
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
        else if (auto* capsule = obj->TryGetComponent<CapsuleCollider>())
        {
            data.colliderType = ColliderType::CAPSULE;
            data.capsule = capsule;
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

    case ColliderType::CAPSULE:
        return GetObjectWorldBounds(*data.capsule, *data.transform);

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

AABB PhysicsManager::GetObjectWorldBounds(const CapsuleCollider& collider, const Transform& transform)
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

        float radiusExtent = glm::length(row) * collider.radius;

        float segmentExtent = std::abs(linear[1][axis]) * collider.halfHeight;

        extents[axis] = radiusExtent + segmentExtent;
    }

    return {
        center - extents,
        center + extents
    };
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
