#pragma once

#include "engine/opengl/GLContext.hpp"
#include "engine/renderer/Renderer.hpp"

#include <cstdint>
#include <unordered_map>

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

    Renderer::MeshHandle CreateMesh(const Renderer::MeshDesc& desc) override;
    void DestroyMesh(Renderer::MeshHandle mesh) override;

    Renderer::ShaderProgramHandle CreateShaderProgram(const Renderer::ShaderProgramDesc& desc) override;
    void DestroyShaderProgram(Renderer::ShaderProgramHandle program) override;

    void DrawMesh(Renderer::MeshHandle mesh, Renderer::ShaderProgramHandle program) override;

  private:
    struct MeshResource
    {
        unsigned int vertexArray = 0;
        unsigned int vertexBuffer = 0;
        unsigned int primitive = 0;
        int vertexCount = 0;
    };

    void DestroyResources();
    static unsigned int ToOpenGLPrimitive(Renderer::PrimitiveType primitive);

    const Platform::Window* m_window = nullptr;
    GLContext m_context;
    std::unordered_map<Renderer::MeshHandle, MeshResource> m_meshes;
    std::unordered_map<Renderer::ShaderProgramHandle, unsigned int> m_shaderPrograms;
    Renderer::MeshHandle m_nextMeshHandle = 1;
    Renderer::ShaderProgramHandle m_nextShaderProgramHandle = 1;
    float m_clearColor[4] = {0.08f, 0.09f, 0.12f, 1.0f};
};

Renderer::RendererPtr CreateRenderer();
} // namespace Lyte::OpenGL
