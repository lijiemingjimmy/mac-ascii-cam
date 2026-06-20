# macOS ASCII Cam

A lightweight real-time ASCII webcam renderer for macOS, built with C++17 and OpenCV.

This project captures frames from the MacBook camera, maps image brightness to ASCII characters, and renders the live camera feed directly in the terminal. It also includes macOS-specific fixes for terminal rendering, camera selection, and aspect-ratio correction.

## Features

* Real-time webcam-to-ASCII rendering
* True-color terminal output using ANSI escape sequences
* macOS-compatible terminal control
* Built-in MacBook camera support through OpenCV / AVFoundation
* Automatic aspect-ratio correction for readable ASCII output
* No GUI framework required
* C++17 + OpenCV + CMake + Ninja

## Demo

Run the program in a terminal window with a wide layout, for example:

```text
120 columns × 34 rows
```

The output looks best when the terminal is wide and not too tall.

## Why aspect ratio matters

Terminal characters are not square. A typical terminal character is roughly twice as tall as it is wide, so directly mapping a camera frame to the full terminal size often produces vertically stretched and noisy output.

For a 16:9 camera feed, this project uses the approximate correction:

```text
rows ≈ columns × 9 / 32
```

Examples:

```text
80 columns  -> about 22 rows
100 columns -> about 28 rows
120 columns -> about 34 rows
140 columns -> about 39 rows
```

This makes the rendered ASCII image much closer to the original camera geometry.

## Requirements

Tested on macOS with Apple Silicon.

Install dependencies with Homebrew:

```bash
brew install opencv cmake ninja
```

Optional, for listing camera/audio devices:

```bash
brew install ffmpeg
```

## Build

```bash
git clone https://github.com/YOUR_USERNAME/mac-ascii-cam.git
cd mac-ascii-cam

mkdir build
cd build

OPENCV_CONFIG=$(find "$(brew --prefix)" -name "OpenCVConfig.cmake" 2>/dev/null | grep -i "opencv" | head -n 1)
OPENCV_DIR=$(dirname "$OPENCV_CONFIG")

cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DOpenCV_DIR="$OPENCV_DIR"

ninja
```

## Run

```bash
./ascii-cam
```

Exit with:

```text
Ctrl + C
```

## Camera selection on macOS

To list available AVFoundation devices:

```bash
ffmpeg -f avfoundation -list_devices true -i ""
```

Example output:

```text
AVFoundation video devices:
[0] MacBook Pro Camera
[1] MacBook Pro Desk View Camera
[2] Capture screen 0

AVFoundation audio devices:
[0] MacBook Pro Microphone
[1] OrayVirtualAudioDevice
```

For the normal built-in webcam, use:

```text
MacBook Pro Camera -> device 0
```

The default camera device is configured in:

```text
include/config.hpp
```

```cpp
constexpr int DEFAULT_DEVICE = 0;
```

If your built-in camera has a different index, change this value and rebuild.

## Avoiding iPhone Continuity Camera

macOS may expose an iPhone as a camera or microphone through Continuity Camera. If you want to force the Mac to use its own built-in camera and microphone, turn off Continuity Camera on the iPhone:

```text
iPhone Settings
-> General
-> AirPlay & Continuity
-> Continuity Camera
-> Off
```

For microphone input, choose the built-in microphone on macOS:

```text
System Settings
-> Sound
-> Input
-> MacBook Pro Microphone
```

## Troubleshooting

### OpenCV not found by CMake

If CMake cannot find OpenCV, locate `OpenCVConfig.cmake` manually:

```bash
find "$(brew --prefix)" -name "OpenCVConfig.cmake" 2>/dev/null
```

Then pass its parent directory to CMake:

```bash
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DOpenCV_DIR="/path/to/opencv4"
```

### Homebrew protobuf / OpenCV dynamic library mismatch

If running the binary gives an error like:

```text
Library not loaded: libprotobuf.xx.dylib
```

try:

```bash
brew update
brew reinstall protobuf opencv
brew link --overwrite protobuf
brew link --overwrite opencv
```

Then rebuild the project.

### Output looks like random noise

Resize your terminal window. The recommended shape is approximately:

```text
width : height ≈ 3.5 : 1
```

Good starting points:

```text
100 columns × 28 rows
120 columns × 34 rows
140 columns × 39 rows
```

Also reduce the terminal font size if the image looks too coarse.

## Project structure

```text
.
├── CMakeLists.txt
├── main.cpp
├── include/
│   ├── ascii_mapper.hpp
│   ├── camera.hpp
│   ├── config.hpp
│   ├── frame.hpp
│   ├── matrix_renderer.hpp
│   ├── renderer.hpp
│   ├── terminal.hpp
│   └── timer.hpp
├── src/
│   ├── ascii_mapper.cpp
│   ├── camera.cpp
│   ├── frame.cpp
│   ├── matrix_renderer.cpp
│   ├── renderer.cpp
│   ├── terminal.cpp
│   └── timer.cpp
└── assets/
```

## Roadmap

* Configurable camera device through command-line arguments
* Configurable charset
* Edge-only rendering mode
* Face contour / face mesh ASCII mode
* GIF or video export
* Better terminal color controls
* Optional grayscale-only mode

## Acknowledgements

This project is a macOS-focused adaptation of a C++ / OpenCV ASCII camera renderer.

## License

MIT License.
