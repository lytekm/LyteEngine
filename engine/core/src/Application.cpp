#include "engine/core/Application.hpp"
#include "engine/platform/Inputs.hpp"
#include "engine/platform/Time.hpp"

#include <iostream>

namespace Lyte
{
bool Application::Initialize(const Platform::WindowDesc& desc)
{
    if (!m_window.Create(desc))
    {
        return false;
    }

    if (m_renderer && !m_renderer->Initialize(m_window))
    {
        m_window.Destroy();
        return false;
    }

    Platform::Inputs::keystates = SDL_GetKeyboardState(NULL);

    OnInitialize();
    return true;
}

void Application::Run()
{
    m_running = true;

    double lastTime = Platform::Time::GetSeconds();

    while (m_running && !m_window.ShouldClose())
    {
        Platform::Event event;
        while (m_window.PollEvent(event))
        {
            if (event.type == Platform::EventType::Quit)
            {
                m_running = false;
            }

            if (event.type == Platform::EventType::Resized && m_renderer)
            {
                m_renderer->Resize(event.width, event.height);
            }

            if (event.type == Platform::EventType::MouseMoved)
            {
                Platform::Inputs::SetMousePos(event.mouseX, event.mouseY);
            }
            OnEvent(event);
        }

        const double currentTime = Platform::Time::GetSeconds();
        const double deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        OnUpdate(deltaTime);

        if (m_renderer)
        {
            m_renderer->BeginFrame();
        }

        OnRender();

        if (m_renderer)
        {
            m_renderer->EndFrame();
        }
    }
}

void Application::Shutdown()
{
    OnShutdown();

    if (m_renderer)
    {
        m_renderer->Shutdown();
    }

    m_window.Destroy();
}

void Application::SetRenderer(Renderer::RendererPtr renderer) { m_renderer = std::move(renderer); }

Platform::Window& Application::GetWindow() { return m_window; }

Renderer::IRenderer* Application::GetRenderer() const { return m_renderer.get(); }
} // namespace Lyte
