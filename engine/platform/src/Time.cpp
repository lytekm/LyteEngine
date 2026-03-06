#include "engine/platform/Time.hpp"

#include <SDL3/SDL.h>

namespace Lyte::Platform
{
std::uint64_t Time::GetTicks() { return SDL_GetTicks(); }

double Time::GetSeconds() { return static_cast<double>(SDL_GetTicks()) / 1000.0; }
} // namespace Lyte::Platform