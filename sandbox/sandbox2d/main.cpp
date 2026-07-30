#include "engine/core/Application.hpp"
#include "engine/opengl/GLRenderer.hpp"
#include "engine/platform/Inputs.hpp"

#include <cstddef>
#include <iostream>

class Sandbox2DApp final : public Lyte::Application
{
  protected:
    void OnInitialize() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->SetClearColor(0.07f, 0.11f, 0.16f, 1.0f);

            static constexpr float kTriangleVertices[] = {
                0.0f, 0.55f, 0.0f, 0.55f, -0.45f, 0.0f, -0.55f, -0.45f, 0.0f,
            };

            static constexpr Lyte::Renderer::VertexAttributeDesc kVertexAttributes[] = {
                {.location = 0, .componentCount = 3, .offset = 0},
            };

            static constexpr char kVertexShaderSource[] = R"(
                #version 330 core
                layout (location = 0) in vec3 aPosition;

                void main()
                {
                    gl_Position = vec4(aPosition, 1.0);
                }
                )";

            static constexpr char kFragmentShaderSource[] = R"(
                #version 330 core
                out vec4 FragColor;

                void main()
                {
                    FragColor = vec4(0.94, 0.58, 0.24, 1.0);
                }
                )";

            m_triangleShader = renderer->CreateShaderProgram({
                .vertexSource = kVertexShaderSource,
                .fragmentSource = kFragmentShaderSource,
            });

            m_triangleMesh = renderer->CreateMesh({
                .vertexData = kTriangleVertices,
                .vertexDataSize = sizeof(kTriangleVertices),
                .vertexCount = 3,
                .primitive = Lyte::Renderer::PrimitiveType::Triangles,
                .layout =
                    {
                        .stride = 3 * sizeof(float),
                        .attributes = kVertexAttributes,
                    },
            });
        }

        std::cout << "Sandbox2D initialized\n";
    }

    void OnShutdown() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->DestroyMesh(m_triangleMesh);
            renderer->DestroyShaderProgram(m_triangleShader);
        }

        std::cout << "Sandbox2D shutdown\n";
    }

    void OnUpdate(double deltaTime) override
    {
        (void)deltaTime;
        if (Lyte::Platform::Inputs::CheckKey(SDL_SCANCODE_W))
        {
            std::cout << "w press" << std::endl;
        }
        if (Lyte::Platform::Inputs::CheckKey(SDL_SCANCODE_A))
        {
            std::cout << "a press" << std::endl;
        }
    }

    void OnRender() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->Clear();
            renderer->DrawMesh(m_triangleMesh, m_triangleShader);
        }
    }

    void OnEvent(const Lyte::Platform::Event& event) override
    {
        if (event.type == Lyte::Platform::EventType::Resized)
        {
            std::cout << "Window resized: " << event.width << " x " << event.height << '\n';
        }
    }

  private:
    Lyte::Renderer::MeshHandle m_triangleMesh = Lyte::Renderer::kInvalidMeshHandle;
    Lyte::Renderer::ShaderProgramHandle m_triangleShader =
        Lyte::Renderer::kInvalidShaderProgramHandle;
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
