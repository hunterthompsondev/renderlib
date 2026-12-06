#pragma once

#include <cstdint>
#include <stdexcept>
#include <unordered_map>

#include "Handles.hpp"

namespace Renderlib::Resource
{

template <typename Tag> class HandleGenerator
{
  public:
    Handle<Tag> next()
    {
        return Handle<Tag>{++m_counter};
    }

  private:
    uint32_t m_counter = 0;
};

template <typename T, typename Tag> class ResourcePool
{
  public:
    Handle<Tag> Create(T &&resource)
    {
        Handle<Tag> handle = m_generator.next();
        m_resources.emplace(handle.id, std::move(resource));
        return handle;
    }

    void Destroy(Handle<Tag> handle)
    {
        m_resources.erase(handle.id);
    }

    T *Get(Handle<Tag> handle)
    {
        auto it = m_resources.find(handle.id);
        if (it == m_resources.end())
        {
            throw std::runtime_error("Resource not found");
        }
        return &it->second;
    }

    const T *Get(Handle<Tag> handle) const
    {
        auto it = m_resources.find(handle.id);
        if (it == m_resources.end())
        {
            throw std::runtime_error("Resource not found");
        }
        return &it->second;
    }

  private:
    HandleGenerator<Tag> m_generator;
    std::unordered_map<uint32_t, T> m_resources;
};

} // namespace Renderlib::Resource
