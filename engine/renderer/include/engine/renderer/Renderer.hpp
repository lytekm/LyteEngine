#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

namespace Lyte::Platform
{
class Window;
}

namespace Lyte::Renderer
{
enum class PrimitiveType
{
    Triangles,
};

struct VertexAttributeDesc
{
    unsigned int location = 0;
    int componentCount = 0;
    std::size_t offset = 0;
};

struct VertexLayoutDesc
{
    std::size_t stride = 0;
    std::span<const VertexAttributeDesc> attributes{};
};

struct MeshDesc
{
    const void* vertexData = nullptr;
    std::size_t vertexDataSize = 0;
    int vertexCount = 0;
    PrimitiveType primitive = PrimitiveType::Triangles;
    VertexLayoutDesc layout{};
};

struct ShaderProgramDesc
{
    const char* vertexSource = nullptr;
    const char* fragmentSource = nullptr;
};

using MeshHandle = std::uint32_t;
using ShaderProgramHandle = std::uint32_t;

constexpr MeshHandle kInvalidMeshHandle = 0;
constexpr ShaderProgramHandle kInvalidShaderProgramHandle = 0;

class IRenderer
{
  public:
    virtual ~IRenderer() = default;

    virtual bool Initialize(const Platform::Window& window) = 0;
    virtual void Shutdown() = 0;

    virtual void Resize(int width, int height) = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;

    virtual void SetClearColor(float r, float g, float b, float a) = 0;
    virtual void Clear() = 0;

    virtual MeshHandle CreateMesh(const MeshDesc& desc) = 0;
    virtual void DestroyMesh(MeshHandle mesh) = 0;

    virtual ShaderProgramHandle CreateShaderProgram(const ShaderProgramDesc& desc) = 0;
    virtual void DestroyShaderProgram(ShaderProgramHandle program) = 0;

    virtual void DrawMesh(MeshHandle mesh, ShaderProgramHandle program) = 0;
};

using RendererPtr = std::unique_ptr<IRenderer>;
} // namespace Lyte::Renderer
