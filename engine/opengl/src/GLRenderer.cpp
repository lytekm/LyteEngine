#include "engine/opengl/GLRenderer.hpp"

#include <glad/glad.h>

#include <array>
#include <iostream>
#include <memory>

namespace
{
GLuint CompileShader(GLenum type, const char* source)
{
    if (source == nullptr)
    {
        std::cerr << "OpenGL shader source was null\n";
        return 0;
    }

    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_TRUE)
    {
        return shader;
    }

    std::array<char, 1024> log{};
    glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), nullptr, log.data());
    std::cerr << "OpenGL shader compilation failed: " << log.data() << '\n';
    glDeleteShader(shader);
    return 0;
}

GLuint CreateShaderProgram(const char* vertexSource, const char* fragmentSource)
{
    const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
    if (vertexShader == 0)
    {
        return 0;
    }

    const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        return 0;
    }

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success == GL_TRUE)
    {
        return program;
    }

    std::array<char, 1024> log{};
    glGetProgramInfoLog(program, static_cast<GLsizei>(log.size()), nullptr, log.data());
    std::cerr << "OpenGL program link failed: " << log.data() << '\n';
    glDeleteProgram(program);
    return 0;
}
} // namespace

namespace Lyte::OpenGL
{
GLRenderer::~GLRenderer() { Shutdown(); }

bool GLRenderer::Initialize(const Platform::Window& window)
{
    m_window = &window;

    if (!m_context.Create(window))
    {
        m_window = nullptr;
        return false;
    }

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)))
    {
        std::cerr << "Failed to load OpenGL functions\n";
        Shutdown();
        return false;
    }

    m_context.SetSwapInterval(1);
    Resize(window.GetWidth(), window.GetHeight());

    return true;
}

void GLRenderer::Shutdown()
{
    if (m_window && m_context.IsValid())
    {
        m_context.MakeCurrent(*m_window);
    }

    DestroyResources();
    m_context.Destroy();
    m_window = nullptr;
}

void GLRenderer::Resize(int width, int height)
{
    if (!m_context.IsValid())
    {
        return;
    }

    glViewport(0, 0, width, height);
}

void GLRenderer::BeginFrame()
{
    if (!m_window)
    {
        return;
    }

    m_context.MakeCurrent(*m_window);
}

void GLRenderer::EndFrame()
{
    if (!m_window)
    {
        return;
    }

    m_context.SwapBuffers(*m_window);
}

void GLRenderer::SetClearColor(float r, float g, float b, float a)
{
    m_clearColor[0] = r;
    m_clearColor[1] = g;
    m_clearColor[2] = b;
    m_clearColor[3] = a;
}

void GLRenderer::Clear()
{
    if (!m_context.IsValid())
    {
        return;
    }

    glClearColor(m_clearColor[0], m_clearColor[1], m_clearColor[2], m_clearColor[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

Renderer::MeshHandle GLRenderer::CreateMesh(const Renderer::MeshDesc& desc)
{
    if (!m_context.IsValid() || !m_window)
    {
        return Renderer::kInvalidMeshHandle;
    }

    m_context.MakeCurrent(*m_window);

    if (desc.vertexData == nullptr || desc.vertexDataSize == 0 || desc.vertexCount <= 0 || desc.layout.stride == 0 ||
        desc.layout.attributes.empty())
    {
        std::cerr << "Invalid OpenGL mesh description\n";
        return Renderer::kInvalidMeshHandle;
    }

    MeshResource mesh{};
    mesh.primitive = ToOpenGLPrimitive(desc.primitive);
    mesh.vertexCount = desc.vertexCount;

    glGenVertexArrays(1, &mesh.vertexArray);
    glGenBuffers(1, &mesh.vertexBuffer);

    if (mesh.vertexArray == 0 || mesh.vertexBuffer == 0)
    {
        std::cerr << "Failed to allocate OpenGL mesh buffers\n";

        if (mesh.vertexBuffer != 0)
        {
            glDeleteBuffers(1, &mesh.vertexBuffer);
        }

        if (mesh.vertexArray != 0)
        {
            glDeleteVertexArrays(1, &mesh.vertexArray);
        }

        return Renderer::kInvalidMeshHandle;
    }

    glBindVertexArray(mesh.vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(desc.vertexDataSize), desc.vertexData, GL_STATIC_DRAW);

    for (const Renderer::VertexAttributeDesc& attribute : desc.layout.attributes)
    {
        glVertexAttribPointer(attribute.location,
                              attribute.componentCount,
                              GL_FLOAT,
                              GL_FALSE,
                              static_cast<GLsizei>(desc.layout.stride),
                              reinterpret_cast<const void*>(attribute.offset));
        glEnableVertexAttribArray(attribute.location);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    const Renderer::MeshHandle handle = m_nextMeshHandle++;
    m_meshes.emplace(handle, mesh);
    return handle;
}

void GLRenderer::DestroyMesh(Renderer::MeshHandle mesh)
{
    const auto it = m_meshes.find(mesh);
    if (it == m_meshes.end())
    {
        return;
    }

    if (it->second.vertexBuffer != 0)
    {
        glDeleteBuffers(1, &it->second.vertexBuffer);
    }

    if (it->second.vertexArray != 0)
    {
        glDeleteVertexArrays(1, &it->second.vertexArray);
    }

    m_meshes.erase(it);
}

Renderer::ShaderProgramHandle GLRenderer::CreateShaderProgram(const Renderer::ShaderProgramDesc& desc)
{
    if (!m_context.IsValid() || !m_window)
    {
        return Renderer::kInvalidShaderProgramHandle;
    }

    m_context.MakeCurrent(*m_window);

    const GLuint program = ::CreateShaderProgram(desc.vertexSource, desc.fragmentSource);
    if (program == 0)
    {
        return Renderer::kInvalidShaderProgramHandle;
    }

    const Renderer::ShaderProgramHandle handle = m_nextShaderProgramHandle++;
    m_shaderPrograms.emplace(handle, program);
    return handle;
}

void GLRenderer::DestroyShaderProgram(Renderer::ShaderProgramHandle program)
{
    const auto it = m_shaderPrograms.find(program);
    if (it == m_shaderPrograms.end())
    {
        return;
    }

    glDeleteProgram(it->second);
    m_shaderPrograms.erase(it);
}

void GLRenderer::DrawMesh(Renderer::MeshHandle mesh, Renderer::ShaderProgramHandle program)
{
    if (!m_context.IsValid())
    {
        return;
    }

    const auto meshIt = m_meshes.find(mesh);
    const auto programIt = m_shaderPrograms.find(program);
    if (meshIt == m_meshes.end() || programIt == m_shaderPrograms.end())
    {
        return;
    }

    glUseProgram(programIt->second);
    glBindVertexArray(meshIt->second.vertexArray);
    glDrawArrays(meshIt->second.primitive, 0, meshIt->second.vertexCount);
    glBindVertexArray(0);
    glUseProgram(0);
}

void GLRenderer::DestroyResources()
{
    while (!m_meshes.empty())
    {
        DestroyMesh(m_meshes.begin()->first);
    }

    while (!m_shaderPrograms.empty())
    {
        DestroyShaderProgram(m_shaderPrograms.begin()->first);
    }
}

unsigned int GLRenderer::ToOpenGLPrimitive(Renderer::PrimitiveType primitive)
{
    switch (primitive)
    {
        case Renderer::PrimitiveType::Triangles:
            return GL_TRIANGLES;
    }

    return GL_TRIANGLES;
}

Renderer::RendererPtr CreateRenderer() { return std::make_unique<GLRenderer>(); }
} // namespace Lyte::OpenGL
