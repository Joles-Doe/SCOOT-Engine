#pragma once

#include <array>
#include <map>
#include <vector>
#include <utility>
#include <algorithm>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>

#include "PhysicsHelper.h"
#include "Collision/CollisionInfo.h"

#include "Object/Object.h"
#include "Object/Components/Collider/Collider.h"
#include "Object/Components/Rigidbody/Rigidbody.h"
#include "Object/Components/Transform/Transform.h"

enum class ColliderType
{
    BOX,
    SPHERE
};

struct PhysicsData
{
    Transform* transform{ nullptr };
    Rigidbody* rigidbody{ nullptr };

    ColliderType colliderType{ 0 };
    BoxCollider* box{ nullptr };
    SphereCollider* sphere{ nullptr };
};

struct AABB
{
    glm::vec3 min;
    glm::vec3 max;
};

struct ClippingPlane
{
    glm::vec3 normal;
    glm::vec3 point;
};

class PhysicsManager
{
public:
    void IntegrateRigidbodies(const std::vector<std::shared_ptr<Object>>& objects, float fixedDeltaTime);
    void ResolveCollisions(const std::vector<std::shared_ptr<Object>>& objects);

private:
    static constexpr float CellSize = 10.0f;

    using GridCell = std::array<int, 3>;

    using SpatialGrid = std::map<
        GridCell,
        std::vector<std::size_t>
    >;

    using CollisionPair = std::pair<
        std::size_t,
        std::size_t
    >;

    std::vector<PhysicsData> CreateCollisionList(const std::vector<std::shared_ptr<Object>>& objects);

    AABB GetObjectWorldBounds(const PhysicsData& data);
    AABB GetObjectWorldBounds(const BoxCollider& collider, const Transform& transform);
    AABB GetObjectWorldBounds(const SphereCollider& collider, const Transform& transform);

    CollisionInfo BoxToBoxCollision(const PhysicsData& boxA, const PhysicsData& boxB);
    CollisionInfo BoxToSphereCollision(const PhysicsData& box, const PhysicsData& sphere);
    CollisionInfo SphereToSphereCollision(const PhysicsData& sphereA, const PhysicsData& sphereB);

    void ApplyImpulse(PhysicsData& objectA, PhysicsData& objectB, const CollisionInfo& info);

    GridCell GetCell(const glm::vec3& position);

    SpatialGrid BuildSpatialGrid(const std::vector<PhysicsData>& objects);

    std::vector<CollisionPair> FindCollisionPairs(const SpatialGrid& grid);

    static glm::mat3 GetWorldInverseInertia(const PhysicsData& data);
};
