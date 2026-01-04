#pragma once
#ifndef OPEN_COMPUTER_VISION_H
#define OPEN_COMPUTER_VISION_H

#include <string>
#include <limits>
#include <filesystem>
#include <opencv2/opencv.hpp>

/**
 * @class OpenComputerVision
 * @brief Simple video player and real-time computer vision utility using OpenCV.
 *
 * Supports playback from a video file or webcam stream, interactive frame seeking
 * using an OpenCV trackbar, face detection, image processing, and video analysis.
 */
class OpenComputerVision {
private:
    std::string source;     ///< Video path or camera index as string ("0" = default webcam)
    std::string windowName; ///< Name of the OpenCV display window

    cv::VideoCapture cap;   ///< OpenCV video capture object
    int slider_position = 0;///< Current position of the trackbar (frame index)
    int run = 1;            ///< Playback state (1 = playing, 0 = paused)
    int dontset = 0;        ///< Internal flag to prevent recursive trackbar updates

public:
    /**
     * @brief Constructs the OpenComputerVision handler.
     * @param s  Video file path or camera index as string.
     * @param wn Window name for video display.
     */
    OpenComputerVision(const std::string& s, const std::string& wn)
        : source(s), windowName(wn) {
    }

    /**
     * @brief Default constructor.
     */
    OpenComputerVision() {}

    /**
     * @brief Destructor. Releases video capture resources.
     */
    ~OpenComputerVision() { cap.release(); }

    /**
     * @brief Sets the video source path or camera index.
     * @param s Video file path or camera index as string.
     */
    void setSource(const std::string& s) { source = s; }

    /**
     * @brief Sets the OpenCV display window name.
     * @param wn Window name.
     */
    void setWindowName(const std::string& wn) { windowName = wn; }

    /**
     * @brief Prompts the user to enter a video source or camera index.
     */
    void getSourceFromUser();

    /**
     * @brief Opens and plays the selected video source with trackbar seeking.
     *
     * Controls:
     *  - 's' → Pause
     *  - 'r' → Resume
     *  - ESC → Exit
     */
    void play();

    /**
     * @brief Trackbar slide event handler (member function).
     *
     * Seeks the video stream to the given frame.
     * @param pos Trackbar frame index.
     * @param unused Required by OpenCV API, not used.
     */
    void onTrackbarSlide(int pos, void* unused);

    /**
     * @brief Performs real-time face detection using Haar Cascade classifier.
     *
     * Draws rectangles around detected faces and displays a live preview window.
     * @note This function performs detection, not identity recognition.
     */
    void detect_faces(); // should later be renamed to face_detection()

    /**
     * @brief Static wrapper to forward OpenCV trackbar callback to class instance.
     * @param pos      Trackbar position.
     * @param userdata Pointer to `OpenComputerVision` instance.
     */
    static void onTrackbarSlideStatic(int pos, void* userdata);

    /**
     * @brief Applies Gaussian blur to the current frame.
     */
    void blur();

    /**
     * @brief Performs edge detection on the current frame (e.g., using Canny).
     */
    void detect_edges();

    /**
     * @brief Detects and highlights colors in the current frame.
     */
    void detect_color();

    /**
     * @brief Converts the current frame to grayscale.
     */
    void convert_gray();

    /**
     * @brief Converts the current frame to a binary image using thresholding.
     */
    void convert_binary();

    /**
     * @brief Performs image segmentation (e.g., watershed or threshold-based).
     */
    void segment_image();

    /**
     * @brief Displays the histogram of the current frame.
     */
    void show_histogram();

    /**
     * @brief Performs histogram equalization to enhance image contrast.
     */
    void equalize_histogram();

    /**
     * @brief Removes the background from the current frame (background subtraction).
     */
    void remove_background();

    /**
     * @brief Stabilizes a shaky video using frame-to-frame motion compensation.
     */
    void stabilize_video();

    /**
     * @brief Computes and visualizes optical flow between consecutive frames.
     */
    void optical_flow();

    /**
     * @brief Detects image features (e.g., keypoints, corners) in the current frame.
     */
    void detect_features();

    /**
     * @brief Draws overlays or annotations on the current frame (for visualization).
     */
    void draw();
};

#endif
