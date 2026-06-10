#include "engine/opengl/GLContext.hpp"

#include <iostream>

namespace Lyte::OpenGL
{
GLContext::~GLContext() { Destroy(); }

bool GLContext::Create(const Platform::Window& window)
{
    SDL_Window* nativeWindow = window.GetNativeHandle();
    if (!nativeWindow)
    {
        std::cerr << "Cannot create OpenGL context without a window\n";
        return false;
    }

    m_context = SDL_GL_CreateContext(nativeWindow);
    if (!m_context)
    {
        std::cerr << "SDL_GL_CreateContext failed: " << SDL_GetError() << '\n';
        return false;
    }

    if (!MakeCurrent(window))
    {
        Destroy();
        return false;
    }

    return true;
}

void GLContext::Destroy()
{
    if (m_context)
    {
        SDL_GL_DestroyContext(m_context);
        m_context = nullptr;
    }
}

bool GLContext::MakeCurrent(const Platform::Window& window)
{
    if (!m_context)
    {
        return false;
    }

    if (!SDL_GL_MakeCurrent(window.GetNativeHandle(), m_context))
    {
        std::cerr << "SDL_GL_MakeCurrent failed: " << SDL_GetError() << '\n';
        return false;
    }

    return true;
}

bool GLContext::SetSwapInterval(int interval)
{
    if (!SDL_GL_SetSwapInterval(interval))
    {
        std::cerr << "SDL_GL_SetSwapInterval failed: " << SDL_GetError() << '\n';
        return false;
    }

    return true;
}

void GLContext::SwapBuffers(const Platform::Window& window) const
{
    SDL_GL_SwapWindow(window.GetNativeHandle());
}

bool GLContext::IsValid() const { return m_context != nullptr; }
} // namespace Lyte::OpenGL
