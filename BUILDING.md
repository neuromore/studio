# Building

We provide two integrated build systems in this repository:

- GNU Makefiles for building with Clang/LLVM on all platforms
- (deprecated) Visual Studio solution for intuitive Windows development using MSVC++ as compiler

## Get the source

```
git clone https://github.com/neuromore/studio.git
cd studio
```

The prebuilt visualizations are stored in Git LFS. Install [Git LFS](https://git-lfs.com/) before you clone if you want them or want to create packages.

A build from `master` is 1.8.2 (see [src/Studio/Version.h](src/Studio/Version.h)). It still needs a neuromore account. See [Source builds](https://docs.neuromore.com/neuromore-studio/editions/#source-builds).

## GNU Make + Clang

This is our main multi-platform build environment based on [GNU Make](https://www.gnu.org/software/make/) and [Clang](https://clang.llvm.org/).

It supports the following platforms:

- Windows
- Linux
- Mac OSX

### Prerequisites

#### Linux (Ubuntu)

_Get the required build tools:_

```
sudo apt-get install make clang llvm lld
```

_Verify the build tool versions:_

```
make -v
clang++ -v
ar
```

_Get the required development packages of linked libraries:_

```
sudo apt-get install \
 libgstreamer1.0-dev \
 libgstreamer-plugins-base1.0-dev \
 libgstreamer-plugins-good1.0-dev \
 libglib2.0-dev \
 libgl1-mesa-dev \
 libglu1-mesa-dev \
 libsm-dev \
 libx11-dev \
 libx11-xcb-dev \
 libexpat-dev \
 libxkbcommon-dev \
 libxcb1-dev \
 libxcb-glx0-dev \
 libxcb-icccm4-dev \
 libxcb-image0-dev \
 libxcb-keysyms1-dev \
 libxcb-randr0-dev \
 libxcb-render0-dev \
 libxcb-render-util0-dev \
 libxcb-shape0-dev \
 libxcb-shm0-dev \
 libxcb-sync-dev \
 libxcb-xfixes0-dev \
 libxcb-xinerama0-dev \
 libxcb-xkb-dev \
 libxcb-util-dev \
 libpulse-dev \
 libasound2-dev
```

#### Mac OSX

_Install these_

```
Xcode
Xcode Command Line Tools
```

_Verify the build tool versions:_

```
make -v
clang++ -v
ar
```

#### Windows

- [Download](https://github.com/llvm/llvm-project/releases) and install LLVM. Enable the checkbox to add it to the path during installation.
- Install GNU Make (the ezwinports native Windows build, 4.4 or newer):
  ```
  winget install ezwinports.make
  ```
  Do not use the old GnuWin32 build (3.81): its parallel builds (`-j`) are broken on Windows.
- [Download](https://visualstudio.microsoft.com/downloads/) and install Visual Studio with the **Desktop development with C++** workload.
- Make sure the `LIB` environment variable is set, so the linker finds the MSVC libraries. The easiest way is to build from a **Developer Command Prompt for VS 2022** (or the **x64 Native Tools Command Prompt**), which sets it for you. Otherwise add these paths to a system `LIB` variable, with the version numbers of your install:
  ```
  C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\{version}\lib\x64
  C:\Program Files (x86)\Windows Kits\10\lib\{sdk-version}\ucrt\x64
  C:\Program Files (x86)\Windows Kits\10\lib\{sdk-version}\um\x64
  ```
- Reboot

_Verify:_

```
make -v
clang++ -v
llvm-ar --version
```

#### Troubleshooting (Windows)

**`lld-link: error: undefined symbol: WinMainCRTStartup`**

The linker cannot find `libcmt.lib`, the MSVC C runtime. The `LIB` environment variable is not set, usually because the build runs in a plain Git Bash, CMD or PowerShell window. Pick one fix:

1. Start the **x64 Native Tools Command Prompt for VS 2022** from the Start menu and build there. To use Git Bash, start it from that prompt:
   ```cmd
   "C:\Program Files\Git\bin\bash.exe"
   ```
2. Run `vcvarsall.bat` in your current shell before building:
   ```cmd
   "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
   ```
3. Set `LIB` permanently as a system environment variable (see Prerequisites).

Check with `echo %LIB%`: it should list the MSVC and Windows SDK library folders.

### Building (all platforms)

#### Makefile Parameters

Following Parameters are supported. Defaults will be used if not provided.

| Parameter   | Values                      | Default    |
| ----------- | --------------------------- | ---------- |
| MODE        | debug, release              | release    |
| TARGET_OS   | win, osx, linux, android    | {host-os}  |
| TARGET_ARCH | x86, x64, arm, arm64        | {host-cpu} |

#### Basic Builds with Defaults

_Building third party dependencies in release mode for operating system and CPU of the current host:_

```
make Dependencies
```

_Building all neuromore projects in release mode for operating system and CPU of the current host:_

```
make
```

_Building in parallel: `make` starts all projects at once with no ordering, so with `-j` build one target at a time, in the same order as the CI builds:_

```
make -j8 Dependencies
make -j8 Engine
make -j8 QtBase
make -j8 Studio
make -j8 EngineLIB
```

_Cleaning release third party dependencies for operating system and CPU of the current host:_

```
make Dependencies-clean
```

_Cleaning all neuromore projects in release mode for operating system and CPU of the current host:_

```
make clean
```

#### Customized Examples

_Building with customized parameters (build the Qt tools for this computer first, in the same mode):_

```
make MODE=release QtTools
make MODE=release TARGET_OS=win TARGET_ARCH=x86 Dependencies
make MODE=release TARGET_OS=win TARGET_ARCH=x86 Engine
make MODE=release TARGET_OS=win TARGET_ARCH=x86 QtBase
make MODE=release TARGET_OS=win TARGET_ARCH=x86 Studio
```

#### Build Output Folders

_Example Outputs of Executables:_

| OS  | Arch  | Mode    | Folder                                   |
| --- | ----- | ------- | ---------------------------------------- |
| win | x64   | debug   | /build/make/bin/win-x64/NMStudio_d.exe   |
| win | x64   | release | /build/make/bin/win-x64/NMStudio.exe     |
| osx | x64   | release | /build/make/bin/osx-x64/NMStudio         |
| osx | arm64 | release | /build/make/bin/osx-arm64/NMStudio       |
| ... | ...   | ...     | ...                                      |

Debug builds add the `_d` suffix. macOS and Linux have no file extension.

_Example Outputs Third Party Libraries:_

| OS  | Arch | Folder                                  |
| --- | ---- | --------------------------------------- |
| win | x86  | /deps/build/make/lib/win-x86/zlib_d.lib |
| osx | x64  | /deps/build/make/lib/osx-x64/zlib.a     |
| ... | ...  | ...                                     |


## Visual Studio (deprecated)

Deprecated. Use GNU Make and Clang instead.

_Folder:_ [/build/vs](https://github.com/neuromore/studio/tree/master/build/vs)

_Requirements:_

- Visual Studio 2022 (platform toolset v143)
- Installed VS-Feature: Desktop Development (C/MSVC++ tools/components)
- Installed VS-Feature: Windows 10 SDK (any version, the later the better)

_Steps:_

- Open [Neuromore.sln](https://github.com/neuromore/studio/blob/master/Neuromore.sln) in Visual Studio
- Build the "Studio" project in release mode or start it directly in debug mode

_Configurations:_

| Name       | Optimized | Debuggable | Logging | Notes                          |
| ---------- | --------- | ---------- | ------- | ------------------------------ |
| Debug      | No        | Yes        | Max     |                                |
| Release    | Yes       | No         | Medium  | Also called DEVELOPMENT        |
| Production | Yes       | No         | Min     | Release + PRODUCTION_BUILD set |

_Build Output Studio:_

| Arch | Folder            |
| ---- | ----------------- |
| x86  | /build/vs/bin/x86 |
| x64  | /build/vs/bin/x64 |

_Notes:_

- Creates portable, stand-alone executable not requiring any special DLLs


## Customizing the Build

- Using preprocessor C/C++ macro defines.
- Set in Config.h files or in build environment.

##### General

| Macro/Define     | Description                                               |
| ---------------- | --------------------------------------------------------- |
| PRODUCTION_BUILD | Tweaks builds for production instead of development usage |

##### Engine Devices

- Configure in Engine [Config.h](https://github.com/neuromore/studio/blob/master/src/Engine/Config.h)
- Enabling these requires proprietary contents from compatible SDK versions at compile/link/run time
- Compile-Time: Headers from SDK go to: /deps/include/some-device/
- Link-Time: Prebuilt proprietary Libs from SDK go to: /deps/prebuilt/win/x86/ (respectively /linux/ or /x64/)
- Run-Time: Prebuilt proprietary DLLs from SDK go to wherever you place and start your Studio.exe from
- For each device's status, files and steps, see [Adding a driver](https://docs.neuromore.com/neuromore-studio/biosensors/#adding-a-driver-in-a-source-build).

| Macro/Define                           | Version                                           | Description           |
| -------------------------------------- | ------------------------------------------------- | --------------------- |
| INCLUDE_DEVICE_EMOTIV                  | ?                                                 | Emotiv EEG            |
| INCLUDE_DEVICE_MITSAR                  | ?                                                 | Mitsar EEG            |
| INCLUDE_DEVICE_NEUROSKY_MINDWAVE       | 1.2.0                                             | MindWave EEG          |
| INCLUDE_DEVICE_TOBIIEYEX               | ?                                                 | TobiEyeX Eye Tracking |
| INCLUDE_DEVICE_ADVANCEDBRAINMONITORING | ?                                                 | ABM EEG               |
| INCLUDE_DEVICE_BRAINQUIRY              | ?                                                 | Brainquiry EEG        |
| INCLUDE_DEVICE_ACTICHAMP               | ?                                                 | ActiChamp EEG         |
| INCLUDE_DEVICE_EEMAGINE                | 1.3.19                                            | eego Amplifiers/EEG   |
| INCLUDE_DEVICE_BRAINMASTER             | ?                                                 | BrainMaster EEG       |

##### Studio Features

- Configure in Studio [Config.h](https://github.com/neuromore/studio/blob/master/src/Studio/Config.h)

| Macro/Define            | Description                               |
| ----------------------- | ----------------------------------------- |
| BACKEND_LOGGING         | Controls Backend Logging                  |
| OPENCV_SUPPORT          | OpenCV support in Studio                  |
| USE_QTDATAVISUALIZATION | Not supported / WIP                       |
