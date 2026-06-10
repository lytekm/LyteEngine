#include "engine/core/Application.hpp"
#include "engine/opengl/GLRenderer.hpp"

#include <iostream>

class Sandbox2DApp final : public Lyte::Application
{
  protected:
    void OnInitialize() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->SetClearColor(0.07f, 0.11f, 0.16f, 1.0f);
        }

        std::cout << "Sandbox2D initialized\n";
    }

    void OnShutdown() override { std::cout << "Sandbox2D shutdown\n"; }

    void OnUpdate(double deltaTime) override { (void)deltaTime; }

    void OnRender() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->Clear();
        }
    }

    void OnEvent(const Lyte::Platform::Event& event) override
    {
        if (event.type == Lyte::Platform::EventType::Resized)
        {
            std::cout << "Window resized: " << event.width << " x " << event.height << '\n';
        }
    }
};

int main()
{
    Sandbox2DApp app;
    app.SetRenderer(Lyte::OpenGL::CreateRenderer());

    Lyte::Platform::WindowDesc desc;
    desc.title = "LyteEngine Sandbox2D";
    desc.width = 1280;
    desc.height = 720;
    desc.resizable = true;
    desc.graphicsApi = Lyte::Platform::GraphicsApi::OpenGL;

    if (!app.Initialize(desc))
    {
        std::cerr << "Failed to initialize application\n";
        return -1;
    }

    app.Run();
    app.Shutdown();

    return 0;
}
