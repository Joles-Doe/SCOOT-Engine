#include "PhysicsManager.h"

void PhysicsManager::IntegrateRigidbodies(const std::vector<std::shared_ptr<Object>>& objects, float fixedDeltaTime)
{
    const glm::vec3 gravity{ 0.0f, -9.81f, 0.0f };

    for (const auto& object : objects)
    {
        if (!object) continue;

        auto* body = object->TryGetComponent<Rigidbody>();
        auto* transform = object->TryGetComponent<Transform>();

        if (!body || !transform) continue;
        if (!body->isActive) continue;
        if (body->type == BodyType::Static) continue;

        if (body->type == BodyType::Dynamic && body->mass > 0.0f)
        {
            glm::vec3 acceleration = gravity * body->gravityScale + body->accumulatedForce / body->mass;
            body->velocity += acceleration * fixedDeltaTime;
        }

        body->accumulatedForce = glm::vec3(0.0f);
        transform->position += body->velocity * fixedDeltaTime;

        float angularSpeed = glm::length(body->angularVelocity);
        if (angularSpeed > 0.000001f)
        {
            glm::vec3 angularAxis = body->angularVelocity / angularSpeed;

            float angle = angularSpeed * fixedDeltaTime;

            glm::vec3 radians = glm::radians(transform->rotation);
            glm::quat orientation = glm::quat_cast(glm::mat3(glm::eulerAngleXYZ(radians.x, radians.y, radians.z)));

            glm::quat deltaRotation = glm::angleAxis(angle, angularAxis);

            orientation = glm::normalize(deltaRotation * orientation);

            glm::vec3 result;
            glm::extractEulerAngleXYZ(glm::mat4_cast(orientation), result.x, result.y, result.z);

            transform->rotation = glm::degrees(result);
        }
    }
}

void PhysicsManager::ResolveCollisions(const std::vector<std::shared_ptr<Object>>& objects)
{
    auto physObjects = CreateCollisionList(objects);

    auto grid = BuildSpatialGrid(physObjects);

    auto pairs = FindCollisionPairs(grid);
    CollisionStates currentCollisions;
    std::owner_less<std::weak_ptr<Object>> less;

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

        if (info.collided)
        {
            ObjectCollisionPair pair{ objectA.owner, objectB.owner };
            CollisionInfo pairInfo = info;
            if (less(pair.second, pair.first))
            {
                std::swap(pair.first, pair.second);
                pairInfo.normal = -pairInfo.normal;
            }

            currentCollisions.emplace(pair, pairInfo);
            ApplyImpulse(objectA, objectB, info);
        }
    }

    for (const auto& [pair, info] : currentCollisions)
    {
        auto first = pair.first.lock();
        auto second = pair.second.lock();
        CollisionInfo reversedInfo = info;
        reversedInfo.normal = -reversedInfo.normal;

        if (activeCollisions.find(pair) == activeCollisions.end())
        {
            if (first) first->OnCollisionEnter(second, info);
            if (second) second->OnCollisionEnter(first, reversedInfo);
        }
        else
        {
            if (first) first->OnCollisionStay(second, info);
            if (second) second->OnCollisionStay(first, reversedInfo);
        }
    }

    for (const auto& [pair, info] : activeCollisions)
    {
        if (currentCollisions.find(pair) == currentCollisions.end())
        {
            auto first = pair.first.lock();
            auto second = pair.second.lock();
            CollisionInfo reversedInfo = info;
            reversedInfo.normal = -reversedInfo.normal;

            if (first) first->OnCollisionExit(second, info);
            if (second) second->OnCollisionExit(first, reversedInfo);
        }
    }

    activeCollisions.swap(currentCollisions);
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

        data.owner = obj;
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

    int winningAxis = -1;
    // check each axis
    for (int i = 0; i < 3; ++i)
    {
        float previousOverlap = minimumOverlap;
        if (!CheckAxis(axesA[i], axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
        if (minimumOverlap != previousOverlap) winningAxis = i;

        previousOverlap = minimumOverlap;
        if (!CheckAxis(axesB[i], axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
        if (minimumOverlap != previousOverlap) winningAxis = 3 + i;
    }

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            glm::vec3 axis = glm::cross(axesA[i], axesB[j]);

            float previousOverlap = minimumOverlap;
            if (!CheckAxis(axis, axesA, extentsA, axesB, extentsB, centerDifference, minimumOverlap, normal)) return info;
            if (minimumOverlap != previousOverlap) winningAxis = 6 + i * 3 + j;
        }
    }

    /// Currently, I'm keying the axis in a variable that determines whether a face or an edge is the point of contact.
    /// num 0 - 5: face contacts. 6 and above, edge contacts.0
    if (winningAxis >= 0 && winningAxis < 6)
    {
        bool referenceIsA = winningAxis < 3;
        int faceAxis = referenceIsA ? winningAxis : winningAxis - 3;

        glm::vec3 referenceCenter = referenceIsA ? centerA : centerB;
        glm::mat3 referenceAxes = referenceIsA ? axesA : axesB;
        glm::vec3 referenceExtents = referenceIsA ? extentsA : extentsB;
        glm::vec3 referenceNormal = referenceIsA ? normal : -normal;

        float faceSign =
            glm::dot(referenceAxes[faceAxis], referenceNormal) >= 0.0f
            ? 1.0f : -1.0f;

        glm::vec3 faceCenter = referenceCenter + referenceAxes[faceAxis] * referenceExtents[faceAxis] * faceSign;

        int sideAxisA = (faceAxis + 1) % 3;
        int sideAxisB = (faceAxis + 2) % 3;

        glm::vec3 sideA = referenceAxes[sideAxisA] * referenceExtents[sideAxisA];
        glm::vec3 sideB = referenceAxes[sideAxisB] * referenceExtents[sideAxisB];

        glm::vec3 incidentCenter = referenceIsA ? centerB : centerA;
        glm::mat3 incidentAxes = referenceIsA ? axesB : axesA;
        glm::vec3 incidentExtents = referenceIsA ? extentsB : extentsA;

        int incidentAxis = 0;

        for (int i = 1; i < 3; ++i)
        {
            float alignment = glm::abs(glm::dot(incidentAxes[i], referenceNormal));
            float bestAlignment = glm::abs(glm::dot(incidentAxes[incidentAxis], referenceNormal));

            if (alignment > bestAlignment) incidentAxis = i;
        }

        float incidentSign =
            glm::dot(incidentAxes[incidentAxis], referenceNormal) >= 0.0f
            ? -1.0f : 1.0f;

        glm::vec3 incidentNormal = incidentAxes[incidentAxis] * incidentSign;
        glm::vec3 incidentFaceCenter = incidentCenter + incidentNormal * incidentExtents[incidentAxis];

        int incidentSideAxisA = (incidentAxis + 1) % 3;
        int incidentSideAxisB = (incidentAxis + 2) % 3;

        glm::vec3 incidentSideA = incidentAxes[incidentSideAxisA] * incidentExtents[incidentSideAxisA];
        glm::vec3 incidentSideB = incidentAxes[incidentSideAxisB] * incidentExtents[incidentSideAxisB];
        
        // change this and the original corners into a helper function
        glm::vec3 incidentCorners[4] =
        {
            incidentFaceCenter - incidentSideA - incidentSideB,
            incidentFaceCenter + incidentSideA - incidentSideB,
            incidentFaceCenter + incidentSideA + incidentSideB,
            incidentFaceCenter - incidentSideA + incidentSideB
        };

        glm::vec3 normalA = referenceAxes[sideAxisA];
        glm::vec3 normalB = referenceAxes[sideAxisB];

        ClippingPlane planes[4] =
        {
            { normalA, faceCenter + sideA },
            { -normalA, faceCenter - sideA },
            { normalB, faceCenter + sideB },
            { -normalB, faceCenter - sideB }
        };
    
        std::vector<glm::vec3> clippedPoints(incidentCorners, incidentCorners + 4);

        for (const ClippingPlane& plane : planes)
        {
            if (clippedPoints.empty()) break;

            std::vector<glm::vec3> output;

            for (std::size_t i = 0; i < clippedPoints.size(); ++i)
            {
                glm::vec3 start = clippedPoints[i];
                glm::vec3 end = clippedPoints[(i + 1) % clippedPoints.size()];

                float distanceStart = glm::dot(start - plane.point, plane.normal);
                float distanceEnd = glm::dot(end - plane.point, plane.normal);

                bool startInside = distanceStart <= 0.0f;
                bool endInside = distanceEnd <= 0.0f;

                if (startInside != endInside)
                {
                    float t = distanceStart / (distanceStart - distanceEnd);

                    glm::vec3 intersection = start + t * (end - start);

                    output.push_back(intersection);
                }

                if (endInside)
                {
                    output.push_back(end);
                }
            }

            clippedPoints.swap(output);
        }

        glm::vec3 contactSum(0.0f);
        int contactCount = 0;

        for (const glm::vec3& point : clippedPoints)
        {
            float distance = glm::dot(point - faceCenter, referenceNormal);

            if (distance <= 0.0001f)
            {
                glm::vec3 contact = point - referenceNormal * distance * 0.5f;

                contactSum += contact;
                ++contactCount;
            }
        }

        if (contactCount > 0)
        {
            info.hasContactPoint = true;
            info.point = contactSum / static_cast<float>(contactCount);
        }
    }
    else
    {
        int edgeA = (winningAxis - 6) / 3;
        int edgeB = (winningAxis - 6) % 3;

        int sideA = (edgeA + 1) % 3;
        int sideB = (edgeA + 2) % 3;
        int sideC = (edgeB + 1) % 3;
        int sideD = (edgeB + 2) % 3;

        glm::vec3 edgeCenterA = centerA;
        glm::vec3 edgeCenterB = centerB;

        float signA = glm::dot(axesA[sideA], normal) >= 0.0f ? 1.0f : -1.0f;
        float signB = glm::dot(axesA[sideB], normal) >= 0.0f ? 1.0f : -1.0f;
        float signC = glm::dot(axesB[sideC], -normal) >= 0.0f ? 1.0f : -1.0f;
        float signD = glm::dot(axesB[sideD], -normal) >= 0.0f ? 1.0f : -1.0f;

        edgeCenterA += axesA[sideA] * extentsA[sideA] * signA;
        edgeCenterA += axesA[sideB] * extentsA[sideB] * signB;
        edgeCenterB += axesB[sideC] * extentsB[sideC] * signC;
        edgeCenterB += axesB[sideD] * extentsB[sideD] * signD;

        glm::vec3 edgeOffsetA = axesA[edgeA] * extentsA[edgeA];
        glm::vec3 edgeOffsetB = axesB[edgeB] * extentsB[edgeB];

        glm::vec3 edgeStartA = edgeCenterA - edgeOffsetA;
        glm::vec3 edgeEndA = edgeCenterA + edgeOffsetA;
        glm::vec3 edgeStartB = edgeCenterB - edgeOffsetB;
        glm::vec3 edgeEndB = edgeCenterB + edgeOffsetB;

        glm::vec3 directionA = edgeEndA - edgeStartA;
        glm::vec3 directionB = edgeEndB - edgeStartB;
        glm::vec3 offset = edgeStartA - edgeStartB;

        float a = glm::dot(directionA, directionA);
        float b = glm::dot(directionA, directionB);
        float c = glm::dot(directionA, offset);
        float e = glm::dot(directionB, directionB);
        float f = glm::dot(directionB, offset);

        constexpr float epsilon = 0.00000001f;

        float s = 0.0f;
        float t = 0.0f;

        if (a <= epsilon && e <= epsilon) {} // both edges have effectively zero length
        else if (a <= epsilon)
        {
            // edge A is effectively a point
            t = glm::clamp(f / e, 0.0f, 1.0f);
        }
        else if (e <= epsilon)
        {
            // edge B is effectively a point
            s = glm::clamp(-c / a, 0.0f, 1.0f);
        }
        else
        {
            float denominator = a * e - b * b;

            if (denominator > epsilon * a * e)
            {
                s = glm::clamp((b * f - c * e) / denominator, 0.0f, 1.0f);
            }

            t = (b * s + f) / e;

            if (t < 0.0f)
            {
                t = 0.0f;
                s = glm::clamp(-c / a, 0.0f, 1.0f);
            }
            else if (t > 1.0f)
            {
                t = 1.0f;
                s = glm::clamp((b - c) / a, 0.0f, 1.0f);
            }
        }

        glm::vec3 closestA = edgeStartA + s * directionA;
        glm::vec3 closestB = edgeStartB + t * directionB;

        info.point = (closestA + closestB) * 0.5f;
    }

    info.collided = true;
    info.normal = normal;
    info.penetrationDepth = minimumOverlap;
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
    info.hasContactPoint = true;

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
    info.hasContactPoint = true;
    info.penetrationDepth = radiusSum - distance;

    glm::vec3 pointA = centerA + info.normal * radiusA;
    glm::vec3 pointB = centerB - info.normal * radiusB;

    info.point = (pointA + pointB) * 0.5f;

    return info;
}

void PhysicsManager::ApplyImpulse(PhysicsData& objectA, PhysicsData& objectB, const CollisionInfo& info)
{
    if (!info.collided) return;

    float inverseMassA = GetInverseMass(objectA.rigidbody);
    float inverseMassB = GetInverseMass(objectB.rigidbody);

    float totalInverseMass = inverseMassA + inverseMassB;
    if (totalInverseMass <= 0.0f) return;

    glm::mat3 inverseInertiaA(0.0f);
    glm::mat3 inverseInertiaB(0.0f);

    glm::vec3 rA(0.0f);
    glm::vec3 rB(0.0f);

    if (info.hasContactPoint)
    {
        inverseInertiaA = GetWorldInverseInertia(objectA);
        inverseInertiaB = GetWorldInverseInertia(objectB);

        rA = info.point - objectA.transform->position;
        rB = info.point - objectB.transform->position;
    }

    glm::vec3 angularA = glm::cross(inverseInertiaA * glm::cross(rA, info.normal), rA);
    glm::vec3 angularB = glm::cross(inverseInertiaB * glm::cross(rB, info.normal), rB);

    float effectiveInverseMass = totalInverseMass + glm::dot(info.normal, angularA + angularB);

    constexpr float slop = 0.001f;
    constexpr float correctionPercent = 0.8f;

    float depth = glm::max(info.penetrationDepth - slop, 0.0f);

    glm::vec3 correction = info.normal * depth * correctionPercent / totalInverseMass;

    if (inverseMassA > 0.0f) objectA.transform->position -= correction * inverseMassA;
    if (inverseMassB > 0.0f) objectB.transform->position += correction * inverseMassB;

    glm::vec3 velocityA = GetContactVelocity(objectA.rigidbody, rA);
    glm::vec3 velocityB = GetContactVelocity(objectB.rigidbody, rB);

    glm::vec3 relativeVelocity = velocityB - velocityA;

    float velocityAlongNormal = glm::dot(relativeVelocity, info.normal);

    // early return if objects are already moving apart
    if (velocityAlongNormal >= 0.0f) return;
    if (effectiveInverseMass <= 0.0f) return;

    constexpr float restitution = 0.3f; /// Maybe change in favor for a physics material

    float impulseMagnitude = -(1.0f + restitution) * velocityAlongNormal / effectiveInverseMass;
    glm::vec3 impulse = info.normal * impulseMagnitude;

    if (inverseMassA > 0.0f)
    {
        objectA.rigidbody->velocity -= impulse * inverseMassA;
        if (info.hasContactPoint) objectA.rigidbody->angularVelocity -= inverseInertiaA * glm::cross(rA, impulse);
    }

    if (inverseMassB > 0.0f)
    {
        objectB.rigidbody->velocity += impulse * inverseMassB;
        if (info.hasContactPoint) objectB.rigidbody->angularVelocity += inverseInertiaB * glm::cross(rB, impulse);
    }

    // velocity needs to be re-calculated for friction
    velocityA = GetContactVelocity(objectA.rigidbody, rA);
    velocityB = GetContactVelocity(objectB.rigidbody, rB);

    relativeVelocity = velocityB - velocityA;
    glm::vec3 tangentVelocity = relativeVelocity - glm::dot(relativeVelocity, info.normal) * info.normal;

    float tangentSpeed = glm::length(tangentVelocity);
    if (tangentSpeed < 0.000001f) return;
    glm::vec3 tangent = tangentVelocity / tangentSpeed;

    // slightly different calculation to earlier since it uses tangent instead of normal
    angularA = glm::cross(inverseInertiaA * glm::cross(rA, tangent), rA);
    angularB = glm::cross(inverseInertiaB * glm::cross(rB, tangent), rB);

    float tangentInverseMass = totalInverseMass + glm::dot(tangent, angularA + angularB);
    if (tangentInverseMass <= 0.0f) return;

    constexpr float friction = 0.3f; /// Maybe change in favor for a physics material

    float frictionMagnitude = -tangentSpeed / tangentInverseMass;
    float maxFriction = friction * impulseMagnitude;

    frictionMagnitude = glm::clamp(frictionMagnitude, -maxFriction, maxFriction);

    glm::vec3 frictionImpulse = tangent * frictionMagnitude;

    if (inverseMassA > 0.0f)
    {
        objectA.rigidbody->velocity -= frictionImpulse * inverseMassA;
        if (info.hasContactPoint) objectA.rigidbody->angularVelocity -= inverseInertiaA * glm::cross(rA, frictionImpulse);
    }

    if (inverseMassB > 0.0f)
    {
        objectB.rigidbody->velocity += frictionImpulse * inverseMassB;
        if (info.hasContactPoint) objectB.rigidbody->angularVelocity += inverseInertiaB * glm::cross(rB, frictionImpulse);
    }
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

glm::mat3 PhysicsManager::GetWorldInverseInertia(const PhysicsData& data)
{
    if (!data.rigidbody || !data.transform) return glm::mat3(0.0f);
    if (data.rigidbody->type != BodyType::Dynamic) return glm::mat3(0.0f);

    float mass = data.rigidbody->mass;

    if (data.colliderType == ColliderType::SPHERE)
    {
        float radius = data.sphere->radius * glm::abs(data.transform->scale.x);
        return GetSphereInverseInertia(mass, radius);
    }

    if (data.colliderType == ColliderType::BOX)
    {
        glm::vec3 extents = data.box->halfExtents * glm::abs(data.transform->scale);

        glm::mat3 localInertia = GetBoxInverseInertia(mass, extents);

        glm::mat3 linear = GetLinearTransform(*data.transform);
        glm::mat3 rotation;

        for (int i = 0; i < 3; ++i)
        {
            if (glm::dot(linear[i], linear[i]) == 0.0f) return glm::mat3(0.0f);

            rotation[i] = glm::normalize(linear[i]);
        }

        return rotation * localInertia * glm::transpose(rotation);
    }

    return glm::mat3(0.0f);
}
