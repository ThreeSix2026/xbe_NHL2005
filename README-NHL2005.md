# NHL 2005 - XBE Recomp

An unofficial native PC port of the original Xbox version of NHL 2005 NTSC USA version, with extended graphics options and other enhancements.

This port was created using the [Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp) tool.

> [!NOTE]
> This project does not include any game assets. You must provide the files from your own legally acquired copy of the game to install or build.

## Installation

- Put your game files in the `assets` folder. This can be an ISO, or the extracted data files.
- Run `Game.exe`. The first start compiles the game's code for your PC, this only happens once.
- Recomp settings can be adjusted through the Settings overlay, which is opened with F10 by default.

## Features

### Display
- **Monitor** - Picks the monitor the game shows on, for Fullscreen and Borderless (and where Windowed opens). Lists every connected monitor by its Windows number and desktop resolution.
- **Display Mode** - Switch between Fullscreen, Borderless and Windowed.
- **Resolution** - Defaults to your desktop resolution, replacing the original 640x480 resolution.
- **Aspect Ratio**  - switch between 4:3 or stretched to monitor width. No proper widescreen at this time.
- **Render Resolution** - Renders the game at 20% to 200% of the output resolution, allowing supersampling or downscaling independent of the window size.
- **V-Sync** - Reduces screen tearing.
- **HDR Output** - Enables HDR10 output on displays with Windows HDR turned on, detected automatically. Highlights extend up to the display's peak brightness.
- **Max Frame Rate** - Caps the frame rate to the rate the game was made for or a custom value, or removes the cap entirely.
- **Colour Blind Mode** - Adjusts the colours for Protanopia, Deuteranopia or Tritanopia.

### Graphics
- **Renderer** - Choose between DirectX 12, DirectX 11 and Vulkan.
- **Multisample Antialiasing (MSAA)** - Enables 2x, 4x or 8x MSAA to smooth jagged edges while preserving a sharp image.
- **Anisotropic Filtering** - Forces the selected anisotropic filtering level on all textures.

### Textures
- **Texture Replacement** - Replaces the game's textures with the .dds or .png images in the textures\replacement folder beside the exe.
- **Texture Dumping** - Saves every texture the game uses into the textures\dumps folder beside the exe.
- **Dump Format** - Choose between PNG or DDS, which keeps the original compression and mipmaps.

### Controller
Supports Xbox, PlayStation and Switch controllers, with hot plugging and rumble.

### General
- **Pause On Focus Loss** - Pauses the game and its sound while the window is in the background or minimized.
- **Audio Mode** - Plays in 5.1 surround, stereo or mono, picked automatically by default.

### Miscellaneous
- **Boot Splash** - Place a `splash.png` (or `.bmp`) beside the exe to display a splash screen at launch.

## System Requirements

### Minimum
- **OS**
  - Windows 10 64-bit
- **GPU** with support for Direct3D 12, Direct3D 11 or Vulkan 1.3

### Software required:
- GIT for Windows
- Visual Studio 2022 with **Desktop development with C++**, **C++ Clang tools for Windows** and **C++ CMake tools for Windows** (`build.bat` offers to add the last two).

## Building

### 1. Clone the Repository
Use these commands to create the recompilation folders in C:\. You can customise this however you like.

mkdir C:\recomp
cd C:\recomp
git clone https://github.com/TGP482/XboxXBE-Recomp
xcopy XboxXBE-Recomp\templates\game NHL2005 /E /I /H
xcopy XboxXBE-Recomp NHL2005\sdk /E /I /H

### 2. Copy NHL 2005 Game Files

Copy zipped files from github to C:\recomp\NHL2005\ or whichever directory you chose to use in Step 1.

### 3. Add the Required Game Files
Place your extracted game data files in C:\recomp\NHL2005\assets\ folder. `default.xbe` must be there, with the game's folders beside it.

### 4. Install Dependencies
Install Visual Studio 2022 with **Desktop development with C++**, **C++ Clang tools for Windows** and **C++ CMake tools for Windows** (`build.bat` offers to add the last two).

### 5. Build the Project
Run `build.bat`. The first build recompiles the game and takes a while. The exe is written to `out\build\release\NHL2005.exe`.

### Additional notes:
High detail mod works but does not work with helmets. Haven't investigated, suspect filename for helmet EBO file changed between 2005 and 06+.
Exit Game shortcut: Hold Back + Start for 3 seconds to automatically exit the game
F10 Menu Shortcut: Hold Back + Y for 1 second.

## Credits

- [Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp), the recompiler and runtime this is built on.
- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) for the overridable function layout and instruction hooks.
- [Zydis](https://github.com/zyantific/zydis) for decoding x86 instructions, [toml++](https://github.com/marzer/tomlplusplus) for the configs, [Dear ImGui](https://github.com/ocornut/imgui) for the settings overlay and [SDL](https://github.com/libsdl-org/SDL) for the window, input and controllers.
