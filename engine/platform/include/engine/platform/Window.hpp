#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <string>

struct SDL_Window;

namespace Lyte::Platform
{
enum class GraphicsApi
{
    None,
    OpenGL
};

struct OpenGLWindowDesc
{
    int majorVersion = 3;
    int minorVersion = 3;
    bool coreProfile = true;
    bool doubleBuffer = true;
    int depthBits = 24;
    int stencilBits = 8;
};

struct WindowDesc
{
    std::string title = "LyteEngine";
    int width = 1280;
    int height = 720;
    bool resizable = true;
    GraphicsApi graphicsApi = GraphicsApi::None;
    OpenGLWindowDesc opengl;
};

enum class EventType
{
    None,
    Quit,
    Resized,
    KeyPressed,
    KeyReleased,
    MouseButtonPressed,
    MouseButtonReleased,
    MouseMoved
};

struct Event
{
    EventType type = EventType::None;
    int width = 0;
    int height = 0;
    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float deltaX = 0.0f;
    float deltaY = 0.0f;
    SDL_Keycode key = 0;
    bool repeat = false;
    int button = 0;
};

class Window
{
  public:
    Window();
    ~Window();

    bool Create(const WindowDesc& desc);
    void Destroy();

    bool PollEvent(Event& event);
    void PumpEvents();

    bool ShouldClose() const;
    void RequestClose();

    int GetWidth() const;
    int GetHeight() const;
    const std::string& GetTitle() const;

    SDL_Window* GetNativeHandle() const;

  private:
    SDL_Window* m_window = nullptr;
    std::string m_title;
    int m_width = 0;
    int m_height = 0;
    bool m_shouldClose = false;
    bool m_sdlInitialized = false;
};
} // namespace Lyte::Platform
