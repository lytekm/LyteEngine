#pragma once

#include "engine/platform/Window.hpp"

namespace Lyte
{
class Application
{
  public:
    Application() = default;
    virtual ~Application() = default;

    bool Initialize(const Platform::WindowDesc& desc);
    void Run();
    void Shutdown();

    Platform::Window& GetWindow();

  protected:
    virtual void OnInitialize() {}
    virtual void OnShutdown() {}
    virtual void OnUpdate(double deltaTime) {}
    virtual void OnRender() {}
    virtual void OnEvent(const Platform::Event& event) {}

  private:
    Platform::Window m_window;
    bool m_running = false;
};
} // namespace Lyte