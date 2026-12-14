#pragma once

#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>

/** @brief Stores named resources in a centralised store. */
template <typename... Types>
class ResourceStore
{
public:
    using ResourceVariant = std::variant<Types...>;

    /** @brief Inserts a resource or replaces the value stored under its key. */
    void Set(const std::string& name, ResourceVariant resource)
    {
        resources.insert_or_assign(name, std::move(resource));
    }

    /** @brief Replaces a named resource, returning false when the name is absent. */
    bool Replace(const std::string& name, ResourceVariant resource)
    {
        auto it = resources.find(name);
        if (it == resources.end()) return false;

        it->second = std::move(resource);
        return true;
    }

    /** @brief Gets a named resource as type T, or null if absent or mismatched. */
    template <typename T>
    T* Get(const std::string& name)
    {
        auto it = resources.find(name);

        if (it != resources.end()) return std::get_if<T>(&it->second);

        return nullptr;
    }

    /** @brief Gets the named resource variant, or null when the name is absent. */
    ResourceVariant* Get(const std::string& name)
    {
        auto it = resources.find(name);

        if (it != resources.end()) return &it->second;

        return nullptr;
    }

private:
    std::unordered_map<std::string, ResourceVariant> resources;
};
