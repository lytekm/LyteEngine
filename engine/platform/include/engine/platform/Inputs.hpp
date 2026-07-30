#pragma once

#include <sdl3/SDL.h>

namespace Lyte::Platform
{
enum class MouseButton
{
    Left,
    Right,
    Middle
};

class Inputs
{
  public:
    static float mouseX;
    static float mouseY;
    static const bool* keystates;
    static void SetMousePos(float& x, float& y);
    static bool CheckKey(SDL_Scancode key);
};

} // namespace Lyte::Platform