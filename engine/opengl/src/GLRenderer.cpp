#include "engine/opengl/GLRenderer.hpp"

#include <glad/glad.h>

#include <array>
#include <iostream>
#include <memory>

namespace
{
constexpr const char* kVertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPosition;

void main()
{
    gl_Position = vec4(aPosition, 1.0);
}
)";

constexpr const char* kFragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

void main()
{
    FragColor = vec4(0.94, 0.58, 0.24, 1.0);
}
)";

GLuint CompileShader(GLenum type, const char* source)
{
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

GLuint CreateShaderProgram()
{
    const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, kVertexShaderSource);
    if (vertexShader == 0)
    {
        return 0;
    }

    const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, kFragmentShaderSource);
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

    if (!CreateTriangleResources())
    {
        Shutdown();
        return false;
    }

    return true;
}

void GLRenderer::Shutdown()
{
    DestroyTriangleResources();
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
    glClearColor(m_clearColor[0], m_clearColor[1], m_clearColor[2], m_clearColor[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_shaderProgram != 0 && m_vertexArray != 0)
    {
        glUseProgram(m_shaderProgram);
        glBindVertexArray(m_vertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);
        glUseProgram(0);
    }
}

bool GLRenderer::CreateTriangleResources()
{
    static constexpr float vertices[] = {
        0.0f, 0.55f, 0.0f,
        0.55f, -0.45f, 0.0f,
        -0.55f, -0.45f, 0.0f,
    };

    m_shaderProgram = CreateShaderProgram();
    if (m_shaderProgram == 0)
    {
        return false;
    }

    glGenVertexArrays(1, &m_vertexArray);
    glGenBuffers(1, &m_vertexBuffer);

    if (m_vertexArray == 0 || m_vertexBuffer == 0)
    {
        std::cerr << "Failed to allocate OpenGL triangle buffers\n";
        DestroyTriangleResources();
        return false;
    }

    glBindVertexArray(m_vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return true;
}

void GLRenderer::DestroyTriangleResources()
{
    if (m_vertexBuffer != 0)
    {
        glDeleteBuffers(1, &m_vertexBuffer);
        m_vertexBuffer = 0;
    }

    if (m_vertexArray != 0)
    {
        glDeleteVertexArrays(1, &m_vertexArray);
        m_vertexArray = 0;
    }

    if (m_shaderProgram != 0)
    {
        glDeleteProgram(m_shaderProgram);
        m_shaderProgram = 0;
    }
}

Renderer::RendererPtr CreateRenderer() { return std::make_unique<GLRenderer>(); }
} // namespace Lyte::OpenGL
