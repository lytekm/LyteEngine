#include "engine/core/Application.hpp"
#include "engine/platform/Time.hpp"

namespace Lyte
{
bool Application::Initialize(const Platform::WindowDesc& desc)
{
    if (!m_window.Create(desc))
    {
        return false;
    }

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

            OnEvent(event);
        }

        const double currentTime = Platform::Time::GetSeconds();
        const double deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        OnUpdate(deltaTime);
        OnRender();
    }
}

void Application::Shutdown()
{
    OnShutdown();
    m_window.Destroy();
}

Platform::Window& Application::GetWindow() { return m_window; }
} // namespace Lyte