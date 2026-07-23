# LyteEngine

LyteEngine is an early-stage C++ game engine project with a small but working foundation:

- an `Application` class with a game loop
- an SDL-based window layer
- a renderer interface
- an OpenGL renderer backend
- a sandbox application that draws a triangle

Right now, the codebase is best understood as an engine skeleton that proves the architecture. It is not yet a full game engine with scenes, assets, input mapping, ECS, cameras, or UI. The important thing is that the core loop already exists and the parts are connected in a clean way.

This README is intentionally detailed. It is both:

1. a guide for how to use the engine as it exists today
2. a lesson on how the engine works internally

It also includes C++ concepts that are important for understanding the code.

## Table of Contents

- [Current Status](#current-status)
- [Project Layout](#project-layout)
- [Dependencies](#dependencies)
- [Build and Run](#build-and-run)
- [How to Use the Engine So Far](#how-to-use-the-engine-so-far)
- [Annotated Example](#annotated-example)
- [How the Engine Works Internally](#how-the-engine-works-internally)
- [API Walkthrough](#api-walkthrough)
- [Important C++ Lessons for This Codebase](#important-c-lessons-for-this-codebase)
- [Current Limitations](#current-limitations)
- [Recommended Next Steps](#recommended-next-steps)

## Current Status

The engine currently supports:

- creating a native window through SDL3
- requesting an OpenGL window and OpenGL context
- running a frame loop
- receiving quit and resize events
- measuring frame delta time
- clearing the screen
- creating a mesh from raw vertex data
- compiling a shader program from GLSL source strings
- drawing the mesh every frame

The example app in `sandbox/sandbox2d/main.cpp` proves that the stack works end to end.

The engine does **not** currently include:

- textures
- index buffers
- uniforms or material systems
- cameras or transforms
- scene management
- input abstraction
- audio
- physics
- editor tools
- tests
- logging implementation

So the best mental model is:

"LyteEngine currently gives you a working application loop and a very small rendering layer."

## Project Layout

```text
LyteEngine/
|- CMakeLists.txt
|- CMakePresets.json
|- engine/
|  |- core/
|  |  |- include/engine/core/Application.hpp
|  |  |- include/engine/core/Log.hpp
|  |  `- src/Application.cpp
|  |- platform/
|  |  |- include/engine/platform/Window.hpp
|  |  |- include/engine/platform/Time.hpp
|  |  `- src/
|  |     |- Window.cpp
|  |     `- Time.cpp
|  |- renderer/
|  |  `- include/engine/renderer/Renderer.hpp
|  |- opengl/
|  |  |- include/engine/opengl/GLContext.hpp
|  |  |- include/engine/opengl/GLRenderer.hpp
|  |  `- src/
|  |     |- GLContext.cpp
|  |     `- GLRenderer.cpp
|  `- sdl/
|     `- include/engine/sdl/SDL.hpp
|- external/
|  `- glad/
|- sandbox/
|  `- sandbox2d/main.cpp
|- editor/
`- tests/
```

### What each part does

#### `engine/core`

Owns the high-level application lifecycle.

- `Application.hpp` defines the base class that user applications inherit from.
- `Application.cpp` implements initialization, the main loop, and shutdown.
- `Log.hpp` and `Log.cpp` exist, but are currently empty placeholders.

#### `engine/platform`

Owns platform-facing services.

- `Window.hpp` defines the window description, event types, and `Window` class.
- `Window.cpp` implements the SDL-backed window.
- `Time.hpp` / `Time.cpp` provide a tiny time API using SDL ticks.

#### `engine/renderer`

Defines the renderer abstraction, but not a backend.

- `Renderer.hpp` contains the `IRenderer` interface and all rendering-facing descriptors and handle types.

#### `engine/opengl`

Implements the renderer interface with OpenGL.

- `GLContext` manages the actual SDL OpenGL context.
- `GLRenderer` creates meshes, compiles shaders, clears the screen, and draws.

#### `engine/sdl`

Provides shared SDL integration for engine modules.

#### `sandbox/sandbox2d`

This is the reference example of how to use the engine today.

## Dependencies

### Runtime / engine dependencies

- SDL3 - fetched by CMake with `FetchContent`
- OpenGL - system-provided graphics API
- glad - local OpenGL function loader in `external/glad`

### Build requirements

- CMake 3.25 or newer
- a C++20 compiler
- a generator supported by your platform

The presets in `CMakePresets.json` use `Ninja`, so the easiest path is:

- install CMake
- install Ninja
- install a compiler that supports C++20

## Build and Run

## Configure

Debug build:

```bash
cmake --preset debug
```

Release build:

```bash
cmake --preset release
```

## Build

Debug build:

```bash
cmake --build --preset debug
```

Release build:

```bash
cmake --build --preset release
```

## Run

The main runnable example is `sandbox2d`.

Depending on platform and generator, the executable will be inside the build directory for the selected preset. Typical locations are similar to:

- `build/debug/sandbox/sandbox2d/sandbox2d`
- `build/release/sandbox/sandbox2d/sandbox2d`

If your generator places executables elsewhere, search inside the relevant preset build folder.

## Build options

The root `CMakeLists.txt` exposes these options:

- `MYENGINE_BUILD_EDITOR`
- `MYENGINE_BUILD_SANDBOX`
- `MYENGINE_BUILD_TESTS`

All are currently `ON` by default, although `editor/` and `tests/` are still mostly scaffolding.

## How to Use the Engine So Far

The intended usage pattern today is:

1. create a class that inherits from `Lyte::Application`
2. override lifecycle functions like `OnInitialize()` and `OnRender()`
3. create an OpenGL renderer and inject it with `SetRenderer(...)`
4. create a `Lyte::Platform::WindowDesc`
5. call `Initialize(...)`
6. call `Run()`
7. call `Shutdown()`

### Minimal flow

```cpp
#include "engine/core/Application.hpp"
#include "engine/opengl/GLRenderer.hpp"

class MyApp final : public Lyte::Application
{
  protected:
    void OnInitialize() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->SetClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        }
    }

    void OnRender() override
    {
        if (auto* renderer = GetRenderer())
        {
            renderer->Clear();
        }
    }
};

int main()
{
    MyApp app;
    app.SetRenderer(Lyte::OpenGL::CreateRenderer());

    Lyte::Platform::WindowDesc desc;
    desc.title = "My App";
    desc.width = 1280;
    desc.height = 720;
    desc.resizable = true;
    desc.graphicsApi = Lyte::Platform::GraphicsApi::OpenGL;

    if (!app.Initialize(desc))
    {
        return -1;
    }

    app.Run();
    app.Shutdown();
    return 0;
}
```

### Step-by-step explanation

#### 1. Inherit from `Lyte::Application`

`Application` is the engine's base app class. You do not write the main loop yourself. Instead, you inherit from the class and customize behavior through virtual functions.

These are the key hooks:

- `OnInitialize()` - called once after the window and renderer are ready
- `OnShutdown()` - called during shutdown before renderer destruction
- `OnUpdate(double deltaTime)` - called every frame for game logic
- `OnRender()` - called every frame for drawing
- `OnEvent(const Platform::Event& event)` - called for each polled event

#### 2. Inject a renderer

The engine does not automatically create a rendering backend for you. You provide one.

Right now the only backend is OpenGL:

```cpp
app.SetRenderer(Lyte::OpenGL::CreateRenderer());
```

This is useful because the `Application` class depends only on the renderer interface, not directly on OpenGL. That means future backends like Vulkan or Direct3D could fit the same pattern.

#### 3. Describe the window

`Lyte::Platform::WindowDesc` tells the platform layer what kind of window to create.

Important fields:

- `title` - window title text
- `width` / `height` - initial client size
- `resizable` - whether the user can resize the window
- `graphicsApi` - currently `None` or `OpenGL`
- `opengl` - nested OpenGL configuration such as version and depth/stencil bits

For the current engine, if you want rendering, you should set:

```cpp
desc.graphicsApi = Lyte::Platform::GraphicsApi::OpenGL;
```

#### 4. Initialize

`Initialize(desc)` performs two major steps:

1. create the platform window
2. initialize the renderer, if one was provided

Then it calls your `OnInitialize()` override.

This is where you usually create graphics resources like:

- meshes
- shader programs

#### 5. Run

`Run()` starts the main loop. While it runs, the engine:

- polls window events
- handles quit events
- handles resize events
- computes `deltaTime`
- calls `OnUpdate(deltaTime)`
- begins the frame on the renderer
- calls `OnRender()`
- ends the frame on the renderer

#### 6. Shutdown

`Shutdown()` performs cleanup in this order:

1. calls `OnShutdown()`
2. shuts down the renderer
3. destroys the window

If you created mesh or shader handles in `OnInitialize()`, you should destroy them in `OnShutdown()`.

## Annotated Example

The sandbox app in `sandbox/sandbox2d/main.cpp` is the best example of real usage right now.

### What it does

- sets a clear color
- creates a simple triangle vertex buffer
- defines a vertex shader and fragment shader as raw GLSL strings
- creates a shader program
- creates a mesh
- clears and draws every frame
- prints resize events to the console

### Key ideas inside the sandbox

#### Raw vertex data

```cpp
static constexpr float kTriangleVertices[] = {
    0.0f, 0.55f, 0.0f,
    0.55f, -0.45f, 0.0f,
    -0.55f, -0.45f, 0.0f,
};
```

This is three vertices. Each vertex has three float components: `x`, `y`, and `z`.

So the triangle data layout is:

- vertex 0 -> `(0.0, 0.55, 0.0)`
- vertex 1 -> `(0.55, -0.45, 0.0)`
- vertex 2 -> `(-0.55, -0.45, 0.0)`

#### Vertex layout description

```cpp
static constexpr Lyte::Renderer::VertexAttributeDesc kVertexAttributes[] = {
    {.location = 0, .componentCount = 3, .offset = 0},
};
```

This tells the renderer:

- shader attribute location `0` reads this data
- it reads `3` components per vertex
- the attribute starts at byte offset `0`

That matches the vertex shader:

```glsl
layout (location = 0) in vec3 aPosition;
```

#### Mesh creation

```cpp
m_triangleMesh = renderer->CreateMesh({
    .vertexData = kTriangleVertices,
    .vertexDataSize = sizeof(kTriangleVertices),
    .vertexCount = 3,
    .primitive = Lyte::Renderer::PrimitiveType::Triangles,
    .layout = {
        .stride = 3 * sizeof(float),
        .attributes = kVertexAttributes,
    },
});
```

Important details:

- `vertexData` points to the raw array in memory
- `vertexDataSize` is total size in bytes
- `vertexCount` is how many vertices to draw
- `stride` is how many bytes each vertex occupies
- `attributes` describes how the bytes are interpreted

#### Shader creation

```cpp
m_triangleShader = renderer->CreateShaderProgram({
    .vertexSource = kVertexShaderSource,
    .fragmentSource = kFragmentShaderSource,
});
```

The OpenGL backend compiles each shader, links them into a program, and returns an engine handle.

#### Per-frame rendering

```cpp
renderer->Clear();
renderer->DrawMesh(m_triangleMesh, m_triangleShader);
```

This is the entire draw path at the moment.

## How the Engine Works Internally

This section explains the startup path, loop, and rendering flow.

### Startup sequence

When your app calls:

```cpp
app.Initialize(desc);
```

the flow is:

1. `Application::Initialize` calls `m_window.Create(desc)`
2. `Window::Create` initializes SDL video if needed
3. if `graphicsApi == OpenGL`, SDL OpenGL window attributes are set
4. SDL creates the native window
5. back in `Application::Initialize`, the renderer is initialized
6. `GLRenderer::Initialize` creates an OpenGL context through `GLContext`
7. glad loads OpenGL function pointers
8. vsync is requested with `SetSwapInterval(1)`
9. the renderer sets the initial viewport size
10. your `OnInitialize()` hook runs

### Main loop sequence

When your app calls:

```cpp
app.Run();
```

the current loop behaves like this:

```text
while (running and window is not closing)
    poll all events
        if quit event -> stop running
        if resize event -> tell renderer to resize
        forward event to user OnEvent(...)

    currentTime = GetSeconds()
    deltaTime = currentTime - lastTime
    lastTime = currentTime

    OnUpdate(deltaTime)

    renderer->BeginFrame()
    OnRender()
    renderer->EndFrame()
```

### Event flow

SDL events are translated into small engine events.

Current engine event types are:

- `None`
- `Quit`
- `Resized`

This translation happens in `Window::PollEvent(Event& event)`.

Right now, non-handled SDL events are converted into `EventType::None`, and `OnEvent(...)` still receives them. That means the event system is intentionally minimal at this stage.

### Timing

`Platform::Time::GetSeconds()` returns:

```cpp
static_cast<double>(SDL_GetTicks()) / 1000.0
```

This means:

- SDL gives milliseconds since SDL initialization
- the engine converts it to seconds
- `Application::Run()` subtracts the previous value to compute `deltaTime`

That `deltaTime` is what you should use for frame-rate independent movement later.

### Renderer architecture

The rendering layer is split in two pieces.

#### 1. Renderer interface

`engine/renderer/include/engine/renderer/Renderer.hpp` defines `IRenderer`.

This is the contract the application talks to. It says a renderer must know how to:

- initialize and shut down
- resize
- begin and end a frame
- set clear color and clear
- create and destroy meshes
- create and destroy shader programs
- draw a mesh with a shader

#### 2. OpenGL backend

`engine/opengl` contains `GLRenderer`, which implements the interface.

Internally it stores:

- a pointer to the window
- a `GLContext`
- a map from engine mesh handles to OpenGL VAO/VBO resources
- a map from engine shader handles to OpenGL program objects

### Mesh creation path

When `CreateMesh(...)` is called:

1. the renderer validates the mesh description
2. it creates an OpenGL vertex array object
3. it creates an OpenGL vertex buffer
4. it uploads the raw vertex data with `glBufferData`
5. it configures vertex attributes with `glVertexAttribPointer`
6. it stores the OpenGL objects in a `MeshResource`
7. it returns a simple engine handle like `1`, `2`, `3`, and so on

This is an important design choice: user code does not deal with raw OpenGL IDs directly. It uses engine-level handles.

### Shader creation path

When `CreateShaderProgram(...)` is called:

1. the vertex shader source is compiled
2. the fragment shader source is compiled
3. both are attached to an OpenGL program
4. the program is linked
5. the temporary shader objects are deleted
6. the linked program ID is stored in the renderer's map
7. an engine shader handle is returned

If compilation or linking fails, the renderer prints an error to `std::cerr` and returns an invalid handle.

### Draw path

When `DrawMesh(meshHandle, shaderHandle)` is called:

1. the renderer looks up the mesh resource in its mesh map
2. the renderer looks up the program in its shader map
3. it binds the OpenGL program with `glUseProgram`
4. it binds the vertex array
5. it calls `glDrawArrays`
6. it unbinds the vertex array and program

### Shutdown and cleanup

The engine relies heavily on explicit cleanup and RAII-style cleanup.

Important cleanup paths:

- `Application::Shutdown()` destroys renderer resources before destroying the window
- `GLRenderer::Shutdown()` deletes all stored mesh and shader resources
- `GLContext::~GLContext()` destroys the OpenGL context if still alive
- `Window::~Window()` destroys the SDL window and quits SDL if still initialized

This matters because graphics resources are tied to a graphics context, and the context is tied to the window.

## API Walkthrough

This section documents the important classes and functions that currently exist.

## `Lyte::Application`

Declared in `engine/core/include/engine/core/Application.hpp`.

### Public functions

#### `bool Initialize(const Platform::WindowDesc& desc)`

- creates the window
- initializes the renderer if one was set
- calls `OnInitialize()`
- returns `true` on success, `false` on failure

Use this once before `Run()`.

#### `void Run()`

- starts the main loop
- processes events
- computes `deltaTime`
- calls update and render hooks each frame

This does not return until the app stops running.

#### `void Shutdown()`

- calls `OnShutdown()`
- shuts down the renderer
- destroys the window

Use this once after `Run()` completes.

#### `void SetRenderer(Renderer::RendererPtr renderer)`

- stores the renderer implementation inside the application
- uses `std::unique_ptr`, so ownership moves into the app

In practice, you call it with:

```cpp
app.SetRenderer(Lyte::OpenGL::CreateRenderer());
```

#### `Platform::Window& GetWindow()`

- returns the application's window object
- useful if you need width, height, title, or the native handle

#### `Renderer::IRenderer* GetRenderer() const`

- returns a raw pointer to the currently stored renderer
- may be `nullptr` if no renderer was assigned

### Protected virtual hooks

#### `virtual void OnInitialize()`

Override this for startup resource creation.

Typical current use cases:

- set clear color
- create shader program
- create mesh

#### `virtual void OnShutdown()`

Override this for app-specific cleanup.

Typical current use case:

- destroy created mesh and shader handles

#### `virtual void OnUpdate(double deltaTime)`

Override this for game logic that should run every frame.

`deltaTime` is measured in seconds.

#### `virtual void OnRender()`

Override this for drawing commands every frame.

#### `virtual void OnEvent(const Platform::Event& event)`

Override this to react to translated platform events.

Current event support is minimal, mainly quit and resize.

## `Lyte::Platform::Window`

Declared in `engine/platform/include/engine/platform/Window.hpp`.

### Related types

#### `enum class GraphicsApi`

- `None`
- `OpenGL`

This tells the platform layer what kind of graphics system the window should be prepared for.

#### `struct OpenGLWindowDesc`

Important fields:

- `majorVersion`
- `minorVersion`
- `coreProfile`
- `doubleBuffer`
- `depthBits`
- `stencilBits`

These are passed to SDL before the OpenGL context is created.

#### `struct WindowDesc`

Top-level window description.

Fields:

- `title`
- `width`
- `height`
- `resizable`
- `graphicsApi`
- `opengl`

#### `enum class EventType`

Current values:

- `None`
- `Quit`
- `Resized`

#### `struct Event`

Fields:

- `type`
- `width`
- `height`

`width` and `height` are mainly meaningful for resize events.

### Window member functions

#### `Window()` / `~Window()`

Construct and destroy the window wrapper.

The destructor calls `Destroy()`, so the class participates in automatic cleanup.

#### `bool Create(const WindowDesc& desc)`

- initializes SDL video if needed
- applies OpenGL attributes if requested
- creates the native SDL window
- stores width, height, and title

Returns `false` if setup fails.

#### `void Destroy()`

- destroys the native SDL window if present
- calls `SDL_Quit()` if SDL was initialized by this object

#### `bool PollEvent(Event& event)`

- polls one SDL event
- translates it into a `Lyte::Platform::Event`
- returns `true` if an event was read
- returns `false` if no event is available

#### `void PumpEvents()`

Calls `SDL_PumpEvents()` directly.

It exists, but the current app loop uses `PollEvent(...)` instead.

#### `bool ShouldClose() const`

Returns whether the window has been marked for closing.

#### `void RequestClose()`

Marks the window for closing on the engine side.

#### `int GetWidth() const`

Returns the last known window width.

#### `int GetHeight() const`

Returns the last known window height.

#### `const std::string& GetTitle() const`

Returns the current stored title.

#### `SDL_Window* GetNativeHandle() const`

Returns the raw SDL window pointer.

This is used by the OpenGL backend to create a graphics context.

## `Lyte::Platform::Time`

Declared in `engine/platform/include/engine/platform/Time.hpp`.

### `static std::uint64_t GetTicks()`

Returns the SDL tick count.

### `static double GetSeconds()`

Returns the tick count converted to seconds.

This is what `Application::Run()` uses for `deltaTime`.

## `Lyte::Renderer` API

Declared in `engine/renderer/include/engine/renderer/Renderer.hpp`.

### Data types

#### `enum class PrimitiveType`

Current value:

- `Triangles`

The design is ready for more primitive types later.

#### `struct VertexAttributeDesc`

Fields:

- `location` - shader attribute location
- `componentCount` - number of components, such as 3 for `vec3`
- `offset` - byte offset within a vertex

#### `struct VertexLayoutDesc`

Fields:

- `stride` - total bytes per vertex
- `attributes` - a `std::span` view over attribute descriptions

#### `struct MeshDesc`

Fields:

- `vertexData`
- `vertexDataSize`
- `vertexCount`
- `primitive`
- `layout`

This describes the CPU-side data needed to build a GPU mesh.

#### `struct ShaderProgramDesc`

Fields:

- `vertexSource`
- `fragmentSource`

Both are raw C strings containing GLSL source.

#### Handle types

- `using MeshHandle = std::uint32_t`
- `using ShaderProgramHandle = std::uint32_t`

Invalid values:

- `kInvalidMeshHandle = 0`
- `kInvalidShaderProgramHandle = 0`

### `class IRenderer`

This is the renderer interface. Every renderer backend must implement it.

#### `virtual bool Initialize(const Platform::Window& window) = 0`

Prepare the backend for rendering using the given window.

#### `virtual void Shutdown() = 0`

Release backend resources.

#### `virtual void Resize(int width, int height) = 0`

Update rendering state for a new window size.

In OpenGL this currently updates the viewport.

#### `virtual void BeginFrame() = 0`

Called before app rendering commands.

In the OpenGL backend this makes the context current.

#### `virtual void EndFrame() = 0`

Called after app rendering commands.

In the OpenGL backend this swaps buffers.

#### `virtual void SetClearColor(float r, float g, float b, float a) = 0`

Store the color used by `Clear()`.

#### `virtual void Clear() = 0`

Clear the current frame buffer.

#### `virtual MeshHandle CreateMesh(const MeshDesc& desc) = 0`

Create a mesh resource from raw vertex data.

#### `virtual void DestroyMesh(MeshHandle mesh) = 0`

Destroy a previously created mesh resource.

#### `virtual ShaderProgramHandle CreateShaderProgram(const ShaderProgramDesc& desc) = 0`

Create a linked shader program from vertex and fragment source strings.

#### `virtual void DestroyShaderProgram(ShaderProgramHandle program) = 0`

Destroy a previously created shader program.

#### `virtual void DrawMesh(MeshHandle mesh, ShaderProgramHandle program) = 0`

Draw the mesh with the selected shader program.

## `Lyte::OpenGL::GLContext`

Declared in `engine/opengl/include/engine/opengl/GLContext.hpp`.

### `bool Create(const Platform::Window& window)`

Creates an SDL OpenGL context from the window's native handle.

### `void Destroy()`

Destroys the stored context.

### `bool MakeCurrent(const Platform::Window& window)`

Makes this OpenGL context current on the calling thread.

### `bool SetSwapInterval(int interval)`

Requests a swap interval, such as `1` for vsync.

### `void SwapBuffers(const Platform::Window& window) const`

Swaps the window's buffers.

### `bool IsValid() const`

Returns whether the context currently exists.

## `Lyte::OpenGL::GLRenderer`

Declared in `engine/opengl/include/engine/opengl/GLRenderer.hpp`.

This is the concrete OpenGL implementation of `IRenderer`.

It owns:

- the window pointer used by the backend
- a `GLContext`
- mesh and shader resource tables
- the next handle IDs
- the current clear color

### Public functions

#### `~GLRenderer() override`

Calls `Shutdown()` to make cleanup automatic if the renderer object is destroyed.

#### `bool Initialize(const Platform::Window& window) override`

- stores a pointer to the window
- creates the OpenGL context
- loads OpenGL functions with glad
- enables vsync with swap interval `1`
- sets the initial viewport through `Resize(...)`

#### `void Shutdown() override`

- makes the context current if possible
- destroys all tracked mesh and shader resources
- destroys the OpenGL context
- clears the stored window pointer

#### `void Resize(int width, int height) override`

Calls `glViewport(0, 0, width, height)` when the context is valid.

#### `void BeginFrame() override`

Makes the OpenGL context current before rendering commands.

#### `void EndFrame() override`

Swaps buffers for the current window.

#### `void SetClearColor(float r, float g, float b, float a) override`

Stores the clear color in `m_clearColor`.

#### `void Clear() override`

Calls `glClearColor(...)` and then clears the color and depth buffers.

#### `Renderer::MeshHandle CreateMesh(const Renderer::MeshDesc& desc) override`

- validates the mesh description
- allocates a VAO and VBO
- uploads vertex data
- configures vertex attributes
- stores the resource in the mesh table
- returns a new engine mesh handle

#### `void DestroyMesh(Renderer::MeshHandle mesh) override`

Looks up the mesh handle, deletes the OpenGL buffer objects, and removes it from the mesh table.

#### `Renderer::ShaderProgramHandle CreateShaderProgram(const Renderer::ShaderProgramDesc& desc) override`

Compiles and links the shader sources, stores the resulting OpenGL program, and returns a new engine shader handle.

#### `void DestroyShaderProgram(Renderer::ShaderProgramHandle program) override`

Deletes the OpenGL program and removes it from the shader table.

#### `void DrawMesh(Renderer::MeshHandle mesh, Renderer::ShaderProgramHandle program) override`

Finds the mesh and shader resources, binds them, issues `glDrawArrays`, and unbinds them again.

### OpenGL-specific helper behavior

Inside `GLRenderer.cpp`, there are also two internal helper functions in an anonymous namespace:

- `CompileShader(GLenum type, const char* source)`
- `CreateShaderProgram(const char* vertexSource, const char* fragmentSource)`

They are not part of the public engine API, but they are key to understanding how shader compilation works.

There are also two private class helpers:

- `void DestroyResources()` - loops through all tracked meshes and shader programs and deletes them
- `static unsigned int ToOpenGLPrimitive(Renderer::PrimitiveType primitive)` - converts engine primitive enums into OpenGL primitive constants

### `Renderer::RendererPtr CreateRenderer()`

Returns a `std::unique_ptr<GLRenderer>` as a `RendererPtr`.

This is the main factory function user code calls.

## `Log` placeholders

`engine/core/include/engine/core/Log.hpp` and `engine/core/src/Log.cpp` are empty right now.

That means logging currently happens with `std::cout` and `std::cerr` in the application and engine code.

## Important C++ Lessons for This Codebase

If you are newer to C++, this section explains the concepts that matter most for reading this project.

## 1. Headers vs source files

This project uses the standard C++ split:

- `.hpp` files declare types and function signatures
- `.cpp` files define the function bodies

Example:

- `Application.hpp` says what `Application` looks like
- `Application.cpp` says what its functions actually do

You usually read the header first for structure, then the source file for behavior.

## 2. Namespaces

You will see names like:

```cpp
namespace Lyte::Platform
```

and types like:

```cpp
Lyte::Platform::Window
Lyte::Renderer::IRenderer
Lyte::OpenGL::GLRenderer
```

Namespaces are C++'s way of organizing code and preventing name collisions.

In this engine:

- `Lyte` is the root namespace
- `Platform` contains OS/window/time code
- `Renderer` contains rendering abstractions
- `OpenGL` contains the OpenGL implementation

## 3. Classes and objects

`Application`, `Window`, `GLContext`, and `GLRenderer` are classes.

A class bundles:

- data
- functions that act on that data

For example, `Window` stores:

- `m_window`
- `m_title`
- `m_width`
- `m_height`
- `m_shouldClose`

and provides functions like:

- `Create()`
- `Destroy()`
- `PollEvent()`

The `m_` prefix is a naming convention meaning "member variable".

## 4. Inheritance and virtual functions

The engine uses inheritance in a very important place:

```cpp
class Sandbox2DApp final : public Lyte::Application
```

This means `Sandbox2DApp` derives from `Application`.

`Application` has virtual hooks like:

```cpp
virtual void OnRender() {}
```

and the sandbox replaces them with its own implementations:

```cpp
void OnRender() override
```

Important words:

- `virtual` - this function can be replaced in a derived class
- `override` - tells the compiler you intend to override a virtual function
- `final` - prevents further inheritance from this derived class

This pattern is central to the engine. The engine owns the loop; your app fills in the behavior.

## 5. RAII and destructors

C++ often uses RAII, which means resources are tied to object lifetime.

Examples in this project:

- `Window::~Window() { Destroy(); }`
- `GLContext::~GLContext() { Destroy(); }`
- `GLRenderer::~GLRenderer() { Shutdown(); }`

This means if an object goes out of scope, it automatically tries to clean up its owned resources.

This is one of the biggest advantages of modern C++ for engine code.

## 6. `std::unique_ptr` and ownership

The application stores the renderer as:

```cpp
Renderer::RendererPtr m_renderer;
```

and `RendererPtr` is:

```cpp
using RendererPtr = std::unique_ptr<IRenderer>;
```

This means:

- exactly one owner owns the renderer object
- the renderer is automatically deleted when the owner dies
- ownership can be transferred with `std::move(...)`

That is why `SetRenderer(...)` takes ownership of the renderer passed in.

## 7. Raw pointers are not always ownership

You will also see raw pointers like:

- `SDL_Window*`
- `IRenderer*`
- `const Platform::Window* m_window`

In this codebase, a raw pointer usually means:

- non-owning access
- the object exists elsewhere

Example:

- `Application` owns the renderer with `unique_ptr`
- `GetRenderer()` returns a raw pointer for convenience
- `GLRenderer` stores a raw pointer to the window, but it does not own the window

Understanding ownership is critical in C++.

## 8. References and `const`

You will often see parameters like:

```cpp
const Platform::WindowDesc& desc
const Platform::Window& window
const Platform::Event& event
```

This means:

- the function avoids copying the object
- the function promises not to modify it

This is a very common C++ style for passing larger objects safely and efficiently.

## 9. `enum class`

The project uses `enum class` instead of old-style enums:

```cpp
enum class GraphicsApi
{
    None,
    OpenGL
};
```

Benefits:

- stronger type safety
- clearer names
- fewer accidental conversions

You must use the scoped name:

```cpp
Lyte::Platform::GraphicsApi::OpenGL
```

not just `OpenGL`.

## 10. Plain structs as descriptors

Many engine configuration objects are simple structs:

- `WindowDesc`
- `OpenGLWindowDesc`
- `MeshDesc`
- `ShaderProgramDesc`
- `VertexAttributeDesc`
- `VertexLayoutDesc`

This is common in engine code because data-only configuration types are easy to build, pass around, and inspect.

## 11. Designated initializers

You will see syntax like:

```cpp
{.location = 0, .componentCount = 3, .offset = 0}
```

or:

```cpp
renderer->CreateShaderProgram({
    .vertexSource = kVertexShaderSource,
    .fragmentSource = kFragmentShaderSource,
});
```

These are designated initializers. They make struct construction easier to read because every field is named.

## 12. `static constexpr`

The sandbox defines arrays like:

```cpp
static constexpr float kTriangleVertices[] = { ... };
```

Here is what the keywords suggest:

- `static` - one shared instance for that scope
- `constexpr` - compile-time constant when possible

This is a good fit for fixed shader source strings and fixed mesh data.

## 13. `std::span`

`VertexLayoutDesc` stores:

```cpp
std::span<const VertexAttributeDesc> attributes{};
```

`std::span` is a non-owning view over a contiguous block of memory.

That means:

- it does not allocate memory
- it does not own the array
- it simply points at an existing range

This is why passing a static attribute array works nicely.

## 14. Handles instead of exposing backend IDs

The engine uses:

- `MeshHandle`
- `ShaderProgramHandle`

instead of exposing raw OpenGL object IDs to user code.

This is an engine design pattern. It gives the backend freedom to manage its internal resources without leaking implementation details into the public API.

## 15. `nullptr`

Modern C++ uses `nullptr` instead of `NULL` or `0` for pointers.

Examples:

- `if (!m_window)`
- `if (source == nullptr)`

Use `nullptr` whenever you mean "no pointer".

## 16. Why `GetRenderer()` is checked with `if (auto* renderer = GetRenderer())`

You will see this pattern a lot:

```cpp
if (auto* renderer = GetRenderer())
{
    renderer->Clear();
}
```

This means:

1. call `GetRenderer()`
2. store the result in a local pointer named `renderer`
3. only enter the block if that pointer is not null

This is concise and safe.

## 17. Why cleanup is explicit even with destructors

You might ask: if C++ has destructors, why does the app still call `Shutdown()`?

The answer is control and ordering.

`Shutdown()` makes the destruction order explicit:

1. app-specific cleanup
2. renderer cleanup
3. window cleanup

That is especially useful in graphics code, where destroying things in the wrong order can break resource cleanup.

## 18. Why the renderer interface matters

Even though only OpenGL exists today, the engine already separates:

- application-level logic
- renderer API contract
- renderer backend implementation

That is a strong architectural choice because it allows the rest of the engine to avoid being hard-coded to OpenGL-specific types.

## Current Limitations

The current engine is intentionally small, so there are several limitations you should know about.

### Rendering limitations

- only `Triangles` are supported
- only vertex buffers are supported
- no index buffers
- no textures
- no uniform management layer
- no camera abstraction
- no transform system
- no batching
- no depth-state or blend-state API

### Event and platform limitations

- only quit and resize are translated into engine events
- no keyboard input abstraction yet
- no mouse input abstraction yet
- SDL is initialized inside `Window`, which is simple but may be too narrow later

### Resource and engine limitations

- no asset loading pipeline
- no hot reload
- no logging system implementation
- no editor features yet
- no automated tests yet

### Application limitations

- the example uses inline shader strings in the C++ source file
- the example uses hard-coded vertex data
- all rendering is immediate from the app layer

## Recommended Next Steps

If you keep building LyteEngine, the most logical next features are:

1. implement a real logging system in `engine/core/Log.*`
2. add keyboard and mouse event translation to `Window`
3. add index buffers and a richer mesh format
4. add uniforms, matrices, and a basic camera
5. move shaders out of inline strings and into asset files
6. add textures and sprite rendering for the sandbox
7. add tests for engine initialization and resource creation paths

## Final Mental Model

If you are trying to understand the engine as a beginner, this is the simplest accurate description:

- `Application` owns the program lifecycle
- `Window` owns the OS window through SDL
- `IRenderer` defines what a renderer must be able to do
- `GLRenderer` is the current renderer implementation
- the sandbox app derives from `Application` and fills in the hooks

If you are trying to extend the engine, the most important file to read first is:

- `sandbox/sandbox2d/main.cpp` for usage

Then read these in order:

1. `engine/core/include/engine/core/Application.hpp`
2. `engine/core/src/Application.cpp`
3. `engine/renderer/include/engine/renderer/Renderer.hpp`
4. `engine/platform/include/engine/platform/Window.hpp`
5. `engine/platform/src/Window.cpp`
6. `engine/opengl/include/engine/opengl/GLRenderer.hpp`
7. `engine/opengl/src/GLRenderer.cpp`

That sequence will take you from the highest-level architecture down to the backend details.
