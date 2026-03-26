# RayTracing

A real-time ray tracing application built with OpenGL, GLFW, GLM, and Dear ImGui.

## Prerequisites

### All Platforms
- [CMake 3.16+](https://cmake.org/download/)
- [Git](https://git-scm.com/)
- A C++20-capable compiler

Dependencies (**GLFW** and **GLM**) are fetched automatically at configure time via CMake's `FetchContent` — no manual installs required.

---

## macOS (CLion)

### System Requirements
- macOS 10.15 Catalina or later
- Xcode Command Line Tools
- CLion 2022.1+

### 1. Install Xcode Command Line Tools
```bash
xcode-select --install
```

### 2. Install CMake (if not already installed)
```bash
brew install cmake
```
Or download the installer from [cmake.org](https://cmake.org/download/).

### 3. Open the Project in CLion
1. Launch CLion
2. **File → Open** and select the project root folder (the one containing `CMakeLists.txt`)
3. CLion will detect the `CMakeLists.txt` and prompt to configure — click **Trust Project**

### 4. Configure the CMake Profile
1. Go to **CLion → Settings → Build, Execution, Deployment → CMake**
2. Ensure a profile exists (e.g. `Debug` or `Release`)
3. Set **CMake options** if desired, e.g. `-DCMAKE_BUILD_TYPE=Release`
4. Click **OK** — CLion will run CMake and download GLFW and GLM automatically

### 5. Build and Run
- Select the `RayTracing` target from the run configuration dropdown (top right)
- Click the **▶ Run** button or press `⌃R`

> **Note:** macOS deprecates OpenGL as of 10.14 Mojave, but it still works fully. The `GL_SILENCE_DEPRECATION` flag in `CMakeLists.txt` suppresses the related compiler warnings.

---

## Windows

### Visual Studio

#### System Requirements
- Windows 10 or later
- [Visual Studio 2019 or 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- CMake 3.16+ (bundled with Visual Studio, or install separately)

#### Steps
1. **Clone the repository**
   ```bat
   git clone https://github.com/Tamely/RayTracing
   cd RayTracing
   ```

2. **Generate the Visual Studio solution**

   **Option A — CMake GUI:**
    - Open **CMake GUI**
    - Set *Where is the source code* to the project root
    - Set *Where to build the binaries* to a `build/` subfolder
    - Click **Configure**, choose your Visual Studio generator (e.g. `Visual Studio 17 2022`), click **Finish**
    - Click **Generate**
    - Click **Open Project**

   **Option B — Developer Command Prompt:**
   ```bat
   cmake -B build -G "Visual Studio 17 2022" -A x64
   start build\RayTracing.sln
   ```

3. **Build in Visual Studio**
    - Set the solution configuration to `Release` (top toolbar)
    - Right-click **RayTracing** in the Solution Explorer → **Set as Startup Project**
    - Press `Ctrl+Shift+B` to build, then `F5` to run

---

### CLion on Windows

#### System Requirements
- Windows 10 or later
- CLion 2022.1+
- One of the following toolchains:
    - **Visual Studio** (recommended): Install Visual Studio 2019/2022 with the C++ workload
    - **MinGW-w64**: Install via [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-ucrt-x86_64-gcc`)

#### Steps
1. Launch CLion
2. **File → Open** and select the project root folder
3. Go to **Settings → Build, Execution, Deployment → Toolchains** and verify your compiler is detected
4. Go to **Settings → Build, Execution, Deployment → CMake** and confirm the toolchain is selected
5. CLion will configure the project and fetch dependencies automatically
6. Select the `RayTracing` run configuration and click **▶ Run**

---

## Linux (Terminal — Ubuntu/Mint)

### System Requirements
- GCC 10+ or Clang 12+ (for C++20 support)
- CMake 3.16+
- OpenGL and X11 development headers

### 1. Install Dependencies
```bash
sudo apt update
sudo apt install build-essential cmake git libgl-dev xorg-dev
```

> `xorg-dev` installs the X11/Wayland headers that GLFW needs to build from source.

### 2. Clone and Configure
```bash
git clone https://github.com/Tamely/RayTracing
cd RayTracing
cmake -B build -DCMAKE_BUILD_TYPE=Release
```
CMake will automatically download and build GLFW and GLM during this step.

### 3. Build
```bash
cmake --build build --parallel
```

### 4. Run
```bash
./build/RayTracing
```

---

## Dependencies

| Library | Version | How obtained |
|---------|---------|--------------|
| [GLFW](https://www.glfw.org/) | 3.4 | CMake FetchContent |
| [GLM](https://github.com/g-truc/glm) | 1.0.1 | CMake FetchContent |
| [Dear ImGui](https://github.com/ocornut/imgui) | — | Bundled with project |
| [stb_image](https://github.com/nothings/stb) | — | Bundled with project |
| OpenGL | 4.1 Core | System |