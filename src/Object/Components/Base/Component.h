#pragma once

#include <memory>
#include <utility>

class Object;

class Component
{
	public:
		bool isActive{ true };

		virtual ~Component() = default;

		std::weak_ptr<Object> Parent() const
		{
			return parent;
		}

	private:
		friend class Object;

		std::weak_ptr<Object> parent;
};

class IComponent
{
	public:
		virtual ~IComponent() = default;
};

template <typename T>
class ComponentModel final : public IComponent
{
	public:
	template <typename... Args>
	explicit ComponentModel(Args&&... args)
		: value(std::forward<Args>(args)...)
	{}
	T value;
};
