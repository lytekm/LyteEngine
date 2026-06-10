#pragma once

#include "engine/opengl/GLContext.hpp"
#include "engine/renderer/Renderer.hpp"

namespace Lyte::OpenGL
{
class GLRenderer final : public Renderer::IRenderer
{
  public:
    ~GLRenderer() override;

    bool Initialize(const Platform::Window& window) override;
    void Shutdown() override;

    void Resize(int width, int height) override;
    void BeginFrame() override;
    void EndFrame() override;

    void SetClearColor(float r, float g, float b, float a) override;
    void Clear() override;

  private:
    bool CreateTriangleResources();
    void DestroyTriangleResources();

    const Platform::Window* m_window = nullptr;
    GLContext m_context;
    unsigned int m_vertexArray = 0;
    unsigned int m_vertexBuffer = 0;
    unsigned int m_shaderProgram = 0;
    float m_clearColor[4] = {0.08f, 0.09f, 0.12f, 1.0f};
};

Renderer::RendererPtr CreateRenderer();
} // namespace Lyte::OpenGL
