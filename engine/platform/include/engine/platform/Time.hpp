#pragma once

#include <cstdint>

namespace Lyte::Platform
{
class Time
{
  public:
    static std::uint64_t GetTicks();
    static double GetSeconds();
};
} // namespace Lyte::Platform