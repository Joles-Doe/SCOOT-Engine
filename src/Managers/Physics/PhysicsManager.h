#pragma once

#include <array>
#include <map>
#include <memory>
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

/** @brief Shape used for collision detection. */
enum class ColliderType
{
    BOX,
    SPHERE
};

/** @brief Component references used to process a collidable object. */
struct PhysicsData
{
    std::weak_ptr<Object> owner;
    Transform* transform{ nullptr };
    Rigidbody* rigidbody{ nullptr };

    ColliderType colliderType{ 0 };
    BoxCollider* box{ nullptr };
    SphereCollider* sphere{ nullptr };
};

/** @brief Axis-aligned bounding box in world space. */
struct AABB
{
    glm::vec3 min;
    glm::vec3 max;
};

/** @brief Plane used when clipping collision geometry. */
struct ClippingPlane
{
    glm::vec3 normal;
    glm::vec3 point;
};

/** @brief Integrates rigidbodies and resolves scene collisions. */
class PhysicsManager
{
public:
    /** @brief Advances rigidbody motion by one fixed physics step. */
    void IntegrateRigidbodies(const std::vector<std::shared_ptr<Object>>& objects, float fixedDeltaTime);

    /** @brief Detects and resolves collisions and dispatches collision callbacks. */
    void ResolveCollisions(const std::vector<std::shared_ptr<Object>>& objects);

private:
    static constexpr float CellSize = 10.0f;

    /** @brief Integer coordinates of a spatial grid cell. */
    using GridCell = std::array<int, 3>;

    /** @brief Maps grid cells to indices in the collision object list. */
    using SpatialGrid = std::map<
        GridCell,
        std::vector<std::size_t>
    >;

    /** @brief Indices of two potentially colliding objects. */
    using CollisionPair = std::pair<
        std::size_t,
        std::size_t
    >;

    /** @brief Weak references identifying a pair of colliding objects. */
    using ObjectCollisionPair = std::pair<
        std::weak_ptr<Object>,
        std::weak_ptr<Object>
    >;

    /** @brief Orders collision pairs by object ownership. */
    struct ObjectCollisionPairLess
    {
        /** @brief Compares collision pairs for use as map keys. */
        bool operator()(const ObjectCollisionPair& lhs, const ObjectCollisionPair& rhs) const
        {
            std::owner_less<std::weak_ptr<Object>> less;
            if (less(lhs.first, rhs.first)) return true;
            if (less(rhs.first, lhs.first)) return false;
            return less(lhs.second, rhs.second);
        }
    };

    /** @brief Collision information keyed by object pair. */
    using CollisionStates = std::map<ObjectCollisionPair, CollisionInfo, ObjectCollisionPairLess>;
    CollisionStates activeCollisions;

    /** @brief Collects components required for collision detection. */
    std::vector<PhysicsData> CreateCollisionList(const std::vector<std::shared_ptr<Object>>& objects);

    /** @brief Computes world-space bounds for a collidable object. */
    AABB GetObjectWorldBounds(const PhysicsData& data);
    /** @brief Computes world-space bounds for a transformed box. */
    AABB GetObjectWorldBounds(const BoxCollider& collider, const Transform& transform);
    /** @brief Computes world-space bounds for a transformed sphere. */
    AABB GetObjectWorldBounds(const SphereCollider& collider, const Transform& transform);

    /** @brief Tests two boxes for collision. */
    CollisionInfo BoxToBoxCollision(const PhysicsData& boxA, const PhysicsData& boxB);
    /** @brief Tests a box and sphere for collision. */
    CollisionInfo BoxToSphereCollision(const PhysicsData& box, const PhysicsData& sphere);
    /** @brief Tests two spheres for collision. */
    CollisionInfo SphereToSphereCollision(const PhysicsData& sphereA, const PhysicsData& sphereB);

    /** @brief Corrects penetration and applies collision and friction impulses. */
    void ApplyImpulse(PhysicsData& objectA, PhysicsData& objectB, const CollisionInfo& info);

    /** @brief Converts a world position to grid cell coordinates. */
    GridCell GetCell(const glm::vec3& position);

    /** @brief Assigns collidable objects to spatial grid cells. */
    SpatialGrid BuildSpatialGrid(const std::vector<PhysicsData>& objects);

    /** @brief Finds potentially colliding object pairs in the grid. */
    std::vector<CollisionPair> FindCollisionPairs(const SpatialGrid& grid);

    /** @brief Computes the body's inverse inertia tensor in world space. */
    static glm::mat3 GetWorldInverseInertia(const PhysicsData& data);
};
