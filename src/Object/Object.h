#pragma once

#include <memory>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "Components/Base/Component.h"
#include "Object/Components/Base/Component.h"
#include "Object/Components/Camera/Camera.h"
#include "Object/Components/Collider/Collider.h"
#include "Object/Components/Light/Light.h"
#include "Object/Components/Transform/Transform.h"
#include "Object/Components/Renderer/Renderer.h"
#include "Object/Components/Input/Input.h"
#include "Object/Components/UI/UIInteractable.h"
#include "Object/Components/Time/Time.h"
#include "Object/Components/Rigidbody/Rigidbody.h"

struct CollisionInfo;

/** @brief Base scene object that owns components and receives lifecycle calls. */
class Object : public std::enable_shared_from_this<Object>
{
public:
	/** @brief Constructs an object with no components. */
	Object();
	/** @brief Destroys the object and its owned components. */
	virtual ~Object() = default;

	/**
	 * @brief Constructs and attaches a component of type T.
	 * @tparam T Component type to construct.
	 * @tparam Args Constructor argument types.
	 * @param args Arguments forwarded to the component constructor.
	 * @return A reference to the newly attached component.
	 */
	template <typename T, typename... Args>
	T& AddComponent(Args&&... args)
	{
		auto component = std::make_shared<ComponentModel<T>>(
			std::forward<Args>(args)...);
		T& result = component->value;
		result.parent = weak_from_this();
		components.push_back(std::move(component));
		return result;
	}

	/**
	 * @brief Removes the first component of type T, if present.
	 * @tparam T Component type to remove.
	 * @return True if a component was removed; otherwise false.
	 */
	template <typename T>
	bool RemoveComponent()
	{
		for (auto it = components.begin(); it != components.end(); ++it)
		{
			if (dynamic_cast<ComponentModel<T>*>(it->get()))
			{
				components.erase(it);
				return true;
			}
		}

		return false;
	}

	/**
	 * @brief Gets the component of type T, or null when none is attached.
	 * @tparam T Component type to find.
	 * @return A pointer to the component, or null when no matching component exists.
	 */
	template <typename T>
	T* TryGetComponent()
	{
		for (const auto& component : components)
		{
			if (auto* model = dynamic_cast<ComponentModel<T>*>(component.get()))
				return &model->value;
		}

		return nullptr;
	}

	/** @brief Performs one-time object initialization. */
	virtual void Start();

	/** @brief Updates the object for the current frame. */
	virtual void Update();

	/** @brief Updates the object during the physics step. */
	virtual void FixedUpdate();

	/** @brief Called when a collision begins. The normal points toward the other object. */
	virtual void OnCollisionEnter(const std::shared_ptr<Object>& other, const CollisionInfo& info);

	/** @brief Called on subsequent physics steps while the collision continues. */
	virtual void OnCollisionStay(const std::shared_ptr<Object>& other, const CollisionInfo& info);

	/** @brief Called when a collision ends. Other may be null if it was destroyed. */
	virtual void OnCollisionExit(const std::shared_ptr<Object>& other, const CollisionInfo& info);
private:
	std::vector<std::shared_ptr<IComponent>> components;

	bool hasStarted{ false };
};
