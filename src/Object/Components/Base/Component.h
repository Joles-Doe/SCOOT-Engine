#pragma once

#include <memory>
#include <utility>

class Object;

/** @brief Base class for data and behavior attached to an object. */
class Component
{
	public:
		bool isActive{ true };

		/** @brief Destroys the component through its base type. */
		virtual ~Component() = default;

		/** @brief Gets the object that owns this component. */
		std::weak_ptr<Object> Parent() const
		{
			return parent;
		}

	private:
		friend class Object;

		std::weak_ptr<Object> parent;
};

/** @brief Type-erased base interface for component storage. */
class IComponent
{
	public:
		/** @brief Destroys a stored component through its type-erased interface. */
		virtual ~IComponent() = default;
};

/** @brief Stores a concrete component value behind the type-erased interface. */
template <typename T>
class ComponentModel final : public IComponent
{
	public:
	/** @brief Constructs the stored component from forwarded arguments. */
	template <typename... Args>
	explicit ComponentModel(Args&&... args)
		: value(std::forward<Args>(args)...)
	{}
	T value;
};
