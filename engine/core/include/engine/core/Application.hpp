#pragma once

#include "engine/platform/Window.hpp"
#include "engine/renderer/Renderer.hpp"

#include <memory>
#include <utility>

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

    void SetRenderer(Renderer::RendererPtr renderer);

    Platform::Window& GetWindow();
    Renderer::IRenderer* GetRenderer() const;

  protected:
    virtual void OnInitialize() {}
    virtual void OnShutdown() {}
    virtual void OnUpdate(double deltaTime) {}
    virtual void OnRender() {}
    virtual void OnEvent(const Platform::Event& event) {}

  private:
    Platform::Window m_window;
    Renderer::RendererPtr m_renderer;
    bool m_running = false;
};
} // namespace Lyte
