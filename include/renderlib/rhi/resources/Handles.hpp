#pragma once

#include <cstdint>

namespace Renderlib::Resource
{

template <typename Tag> struct Handle
{
    uint32_t id = 0;

    bool operator==(const Handle &) const = default;
};

} // namespace Renderlib::Resource
