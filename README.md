# \# TocinoEngine

# 

# Motor gráfico 3D escrito en \*\*C++20\*\* sobre \*\*Direct3D 11\*\* para Windows. Por ahora dibuja un \*\*cubo con colores por vértice que gira\*\* sobre los ejes X e Y.

# 

# La solución tiene dos proyectos propios:

# 

# \- \*\*Engine\*\*: el motor, compilado como DLL (`Engine.dll`).

# \- \*\*Sandbox\*\*: la aplicación de prueba, que abre una ventana y usa el motor.

# 

# \## Documentación

# 

# La documentación generada con Doxygen está en <https://lalovicko.github.io/TocinoEngine/>.

# 

# \## Qué tiene

# 

# \- Device y swap chain de Direct3D 11, con respaldo a WARP (render por software) si falla el hardware.

# \- Wrappers para device, device context, buffers, texturas, render target view, depth stencil view y rasterizer state.

# \- Shaders HLSL (shader model 5.0) compilados en tiempo de ejecución desde `Shaders/Cube.hlsl`.

# \- Cámara en perspectiva y animación según el tiempo transcurrido.

# \- Ventana Win32 en el Sandbox.

# \- Interfaz pública del motor con el patrón PImpl.

# 

# \## Estructura

# 

# ```

# TocinoEngine/                 <- raíz del repositorio

# └── TocinoEngine/             <- carpeta de la solución

# &#x20;   ├── TocinoEngine.slnx

# &#x20;   ├── Engine/

# &#x20;   │   ├── include/engine/       (API, Engine, MeshComponent, Prerequisites)

# &#x20;   │   ├── include/rendering/    (headers de los wrappers)

# &#x20;   │   └── source/               (Engine.cpp y rendering/)

# &#x20;   ├── Sandbox/

# &#x20;   │   ├── include/              (Window.h)

# &#x20;   │   └── source/               (Main.cpp, Window.cpp)

# &#x20;   ├── Shaders/                  (Cube.hlsl, Triangle.hlsl)

# &#x20;   └── ThirdParties/DirectXTK/

# ```

# 

# \## Requisitos

# 

# \- Windows 10 u 11 (x64).

# \- Visual Studio con \*\*Desarrollo para el escritorio con C++\*\*.

# \- Toolset \*\*v145\*\* para Engine y Sandbox, y \*\*v143\*\* para DirectXTK.

# 

# \## Cómo compilar y ejecutar

# 

# 1\. Clona el repositorio:

# &#x20;  ```bash

# &#x20;  git clone -b Abstraction https://github.com/lalovicko/TocinoEngine.git

# &#x20;  ```

# 2\. Abre `TocinoEngine/TocinoEngine.slnx`.

# 3\. Elige \*\*Debug | x64\*\* y marca \*\*Sandbox\*\* como proyecto de inicio.

# 4\. En \*Sandbox → Propiedades → Depuración → Directorio de trabajo\* pon `$(SolutionDir)`. Sin esto no encuentra los shaders.

# 5\. Compila y ejecuta con \*\*F5\*\*.

# 

# \## Pendiente

# 

# \- `ShaderProgram`, `InputLayout` y `SwapChain` todavía no se usan: los shaders, el input layout y la swap chain se manejan directo en `Engine.cpp`.

# 

# \## Dependencias

# 

# \- \[DirectX Tool Kit](https://github.com/microsoft/DirectXTK) (Microsoft, licencia MIT).

# \- Direct3D 11, DXGI y D3DCompiler (vienen con el SDK de Windows).

