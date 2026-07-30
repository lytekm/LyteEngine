#include "engine/platform/Window.hpp"

#include <engine/sdl/SDL.hpp>
#include <iostream>

namespace Lyte::Platform
{
Window::Window() = default;

Window::~Window() { Destroy(); }

bool Window::Create(const WindowDesc& desc)
{
    if (!m_sdlInitialized)
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
            return false;
        }
        m_sdlInitialized = true;
    }

    Uint32 flags = 0;
    if (desc.resizable)
    {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    if (desc.graphicsApi == GraphicsApi::OpenGL)
    {
        flags |= SDL_WINDOW_OPENGL;

        const int profileMask = desc.opengl.coreProfile ? SDL_GL_CONTEXT_PROFILE_CORE
                                                        : SDL_GL_CONTEXT_PROFILE_COMPATIBILITY;

        if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, desc.opengl.majorVersion) ||
            !SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, desc.opengl.minorVersion) ||
            !SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, profileMask) ||
            !SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, desc.opengl.doubleBuffer ? 1 : 0) ||
            !SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, desc.opengl.depthBits) ||
            !SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, desc.opengl.stencilBits))
        {
            std::cerr << "SDL_GL_SetAttribute failed: " << SDL_GetError() << '\n';
            return false;
        }
    }

    m_window = SDL_CreateWindow(desc.title.c_str(), desc.width, desc.height, flags);

    if (!m_window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        return false;
    }

    m_title = desc.title;
    m_width = desc.width;
    m_height = desc.height;
    m_shouldClose = false;

    return true;
}

void Window::Destroy()
{
    if (m_window)
    {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    if (m_sdlInitialized)
    {
        SDL_Quit();
        m_sdlInitialized = false;
    }
}

bool Window::PollEvent(Event& event)
{
    event = {};

    SDL_Event sdlEvent;
    if (!SDL_PollEvent(&sdlEvent))
    {
        return false;
    }

    switch (sdlEvent.type)
    {
    case SDL_EVENT_QUIT:
    {
        m_shouldClose = true;
        event.type = EventType::Quit;
        return true;
    }

    case SDL_EVENT_WINDOW_RESIZED:
    {
        m_width = sdlEvent.window.data1;
        m_height = sdlEvent.window.data2;
        event.type = EventType::Resized;
        event.width = m_width;
        event.height = m_height;
        return true;
    }
    case SDL_EVENT_KEY_DOWN:
        event.type = EventType::KeyPressed;
        event.key = sdlEvent.key.key;
        event.repeat = sdlEvent.key.repeat;
        return true;
    case SDL_EVENT_KEY_UP:
        event.type = EventType::KeyReleased;
        event.key = sdlEvent.key.key;
        return true;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        event.type = EventType::MouseButtonPressed;
        event.button = sdlEvent.button.button;
        event.mouseX = sdlEvent.button.x;
        event.mouseY = sdlEvent.button.y;
        return true;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        event.type = EventType::MouseButtonReleased;
        event.button = sdlEvent.button.button;
        event.mouseX = sdlEvent.button.x;
        event.mouseY = sdlEvent.button.y;
        return true;
    case SDL_EVENT_MOUSE_MOTION:
        event.type = EventType::MouseMoved;
        event.mouseX = sdlEvent.motion.x;
        event.mouseY = sdlEvent.motion.y;
        event.deltaX = sdlEvent.motion.xrel;
        event.deltaY = sdlEvent.motion.yrel;
        return true;

    default:
    {
        event.type = EventType::None;
        return true;
    }
    }
}

void Window::PumpEvents() { SDL_PumpEvents(); }

bool Window::ShouldClose() const { return m_shouldClose; }

void Window::RequestClose() { m_shouldClose = true; }

int Window::GetWidth() const { return m_width; }

int Window::GetHeight() const { return m_height; }

const std::string& Window::GetTitle() const { return m_title; }

SDL_Window* Window::GetNativeHandle() const { return m_window; }
} // namespace Lyte::Platform
