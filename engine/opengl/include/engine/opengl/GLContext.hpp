#pragma once

#include "engine/platform/Window.hpp"

#include <engine/sdl/SDL.hpp>

namespace Lyte::OpenGL
{
class GLContext
{
  public:
    GLContext() = default;
    ~GLContext();

    bool Create(const Platform::Window& window);
    void Destroy();

    bool MakeCurrent(const Platform::Window& window);
    bool SetSwapInterval(int interval);
    void SwapBuffers(const Platform::Window& window) const;

    bool IsValid() const;

  private:
    SDL_GLContext m_context = nullptr;
};
} // namespace Lyte::OpenGL
