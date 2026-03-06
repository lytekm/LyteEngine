#include "engine/core/Application.hpp"

#include <iostream>

class Sandbox2DApp final : public Lyte::Application
{
  protected:
    void OnInitialize() override { std::cout << "Sandbox2D initialized\n"; }

    void OnShutdown() override { std::cout << "Sandbox2D shutdown\n"; }

    void OnUpdate(double deltaTime) override { (void)deltaTime; }

    void OnRender() override {}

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

    Lyte::Platform::WindowDesc desc;
    desc.title = "LyteEngine Sandbox2D";
    desc.width = 1280;
    desc.height = 720;
    desc.resizable = true;

    if (!app.Initialize(desc))
    {
        std::cerr << "Failed to initialize application\n";
        return -1;
    }

    app.Run();
    app.Shutdown();

    return 0;
}