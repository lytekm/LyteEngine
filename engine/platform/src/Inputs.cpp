#include "engine/platform/Inputs.hpp"

namespace Lyte::Platform
{

const bool* Inputs::keystates = nullptr;
float Inputs::mouseX = 0.0f;
float Inputs::mouseY = 0.0f;
void Inputs::SetMousePos(float& x, float& y)
{
    Inputs::mouseX = x;
    Inputs::mouseY = y;
}

bool Inputs::CheckKey(SDL_Scancode key) { return Inputs::keystates[key]; }
} // namespace Lyte::Platform