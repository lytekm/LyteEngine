#pragma once

#include <memory>

namespace Lyte::Platform
{
class Window;
}

namespace Lyte::Renderer
{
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
};

using RendererPtr = std::unique_ptr<IRenderer>;
} // namespace Lyte::Renderer
