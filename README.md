# Eagle Eye (OpenComputerVision) - Learning Project

**OpenComputerVision** is a C++ utility built with **OpenCV** for video processing, real-time computer vision operations, and interactive drawing. It supports video playback, face detection, image filtering, color detection, optical flow, feature detection, histogram analysis, background removal, video stabilization, segmentation, and a full-featured paint canvas.

<img width="386" height="531" alt="image" src="https://github.com/user-attachments/assets/f85c2e02-d0de-45df-af10-a836487bc643" />

---

## Features

* **Video Playback & Interaction**

  * Play video from file or webcam.
  * Trackbar for interactive frame seeking.
  * Pause and resume functionality.

* **Image Processing & Analysis**

  * Grayscale conversion (`convert_gray`).
  * Binary conversion (`convert_binary`).
  * Gaussian blur (`blur`).
  * Edge detection (`detect_edges`).
  * Color detection (`detect_color`).
  * Histogram display (`show_histogram`).
  * Histogram equalization (`equalize_histogram`).
  * Background removal (`remove_background`).
  * Video stabilization (`stabilize_video`).
  * Optical flow visualization (`optical_flow`).
  * Feature/keypoint detection (`detect_features`).
  * Image segmentation with watershed (`segment_image`).

* **Interactive Paint Canvas**

  * Full-screen drawing application (`draw`).
  * Adjustable brush size and color.
  * Clear canvas and save drawings.
  * Instruction overlay.

* **Face Detection**

  * Real-time detection using Haar Cascades.
  * Draw rectangles around faces.

---

## Prerequisites

* **C++17** or newer compiler
* **OpenCV 4.x**
* CMake (optional for building)

---

## Installation

1. **Clone the repository**:

```bash
git clone https://github.com/essam-tobgi-dev/Eagle-Eye-OpenCV-CPP.git
cd Eagle-Eye-OpenCV-CPP
```

2. **Install OpenCV**:

* On Ubuntu:

```bash
sudo apt update
sudo apt install libopencv-dev
```

* On Windows, use OpenCV pre-built binaries or vcpkg.

3. **Build the project** (if using CMake):

```bash
mkdir build
cd build
cmake ..
make
```

---

## Usage

```cpp
#include "OpenComputerVision.h"

int main() {
    OpenComputerVision ocv("video.mp4", "Video Playback");

    // Play video
    ocv.play();

    // Apply Gaussian blur
    ocv.blur();

    // Detect edges
    ocv.detect_edges();

    // Convert video to grayscale
    ocv.convert_gray();

    // Interactive drawing canvas
    ocv.draw();

    return 0;
}
```

* For **webcam**, pass `"0"` as the source:

```cpp
OpenComputerVision ocv("0", "Webcam Feed");
```

* Keyboard shortcuts in `draw()`:

  * `Left Mouse Drag` → Draw
  * `c` → Clear canvas
  * `s` → Save drawing
  * `q` → Quit
  * `b/r/g/u` → Change brush color
  * `+/-` → Adjust brush size

---

## Notes

* Video processing requires sufficient system resources for real-time performance.
* Segmentation, optical flow, and stabilization may be slower on high-resolution videos.
* Face detection uses Haar Cascades and is not designed for identity recognition.

---

## License

This project is licensed under the **MIT License** – see the [LICENSE](LICENSE) file for details.

---

## Acknowledgements

* [OpenCV](https://opencv.org/) – Open-source computer vision library
* Inspired by common computer vision tutorials and educational resources
