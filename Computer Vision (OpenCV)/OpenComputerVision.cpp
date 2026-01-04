#include "OpenComputerVision.h"

/**
 * @brief Prompts the user to enter a video source or camera index, then opens it.
 *
 * This function reads a line from standard input. If the input is enclosed in
 * double quotes, they are removed. If the input consists entirely of digits,
 * it is treated as a camera index; otherwise, it is treated as a video file path.
 * The video capture object (`cap`) is then opened accordingly.
 *
 * @note Prints an error message if the video cannot be opened.
 */
void OpenComputerVision::getSourceFromUser() {
    // Ignore any leftover input from previous operations
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter a valid video path: " << std::endl;
    std::getline(std::cin, source);

    // Remove surrounding double quotes if present
    if (source.size() >= 2 && source.front() == '"' && source.back() == '"') {
        source = source.substr(1, source.size() - 2);
    }

    // Open as camera index if all digits, else as video file
    if (std::all_of(source.begin(), source.end(), ::isdigit)) {
        cap.open(std::stoi(source));
    }
    else {
        cap.open(source);
    }

    // Check if capture opened successfully
    if (!cap.isOpened()) {
        std::cerr << "Cannot open video: " << source << std::endl;
        return;
    }
}


/**
 * @brief Callback triggered when the video position trackbar is moved.
 *
 * Seeks the video capture to the specified frame index.
 * If the player is not locked by `dontset`, playback resumes automatically.
 *
 * @param pos Trackbar position representing the frame index to seek to.
 * @param unused Unused callback argument required by OpenCV trackbar API.
 */
void OpenComputerVision::onTrackbarSlide(int pos, void* unused) {
    cap.set(cv::CAP_PROP_POS_FRAMES, pos);

    if (!dontset)
        run = 1;
    dontset = 0;
}

/**
 * @brief Static wrapper for the trackbar callback to allow class member invocation.
 *
 * Casts the provided user data back to an `OpenComputerVision` instance
 * and forwards the call to the non-static `onTrackbarSlide` method.
 *
 * @param pos Trackbar position (frame index).
 * @param userdata Pointer to the class instance passed during trackbar creation.
 */
void OpenComputerVision::onTrackbarSlideStatic(int pos, void* userdata) {
    OpenComputerVision* self = static_cast<OpenComputerVision*>(userdata);
    if (self) {
        self->onTrackbarSlide(pos, nullptr);
    }
}

/**
 * @brief Opens a video file and launches an interactive playback window.
 *
 * Prompts the user for a video path via stdin, removes surrounding quotes if present,
 * loads the video using OpenCV, and displays frames in a window with a trackbar for seeking.
 *
 * Keyboard controls:
 *  - 's' → Pause playback
 *  - 'r' → Resume playback
 *  - ESC (27) → Exit
 *
 * Video information (frame count, resolution) is printed to stdout.
 */
void OpenComputerVision::play() {
	getSourceFromUser();

    int frames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
    int width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));

    std::cout << "Video has " << frames << " frames and size of "
        << width << "x" << height << std::endl;

    slider_position = 0;
    run = 1;

    cv::namedWindow(windowName);
    cv::createTrackbar("Position", windowName, &slider_position, frames - 1,
        OpenComputerVision::onTrackbarSlideStatic, this);

    cv::Mat frame;
    while (true) {
        if (run != 0) {
            cap >> frame;
            if (frame.empty()) break;

            slider_position = static_cast<int>(cap.get(cv::CAP_PROP_POS_FRAMES));
            cv::setTrackbarPos("Position", windowName, slider_position);

            cv::imshow(windowName, frame);
        }

        if (cv::getWindowProperty(windowName, cv::WND_PROP_AUTOSIZE) < 0) {
            std::cout << "Window closed by user." << std::endl;
            break;
        }

        char c = (char)cv::waitKey(30);
        if (c == 's') {
            run = 0;
            std::cout << "Paused" << std::endl;
        }
        if (c == 'r') {
            run = 1;
            std::cout << "Running" << std::endl;
        }
        if (c == 27) break;
    }

    cv::destroyAllWindows();
    cap.release();
    std::cout << "Done!!" << std::endl;
}

/**
 * @brief Performs real-time face detection using Haar Cascade classifier.
 *
 * Attempts to load `haarcascade_frontalface_default.xml` from the working directory,
 * or from a fallback debug build path if not found.
 *
 * The `source` member variable determines the capture mode:
 *  - "0", "", "webcam", "cam" → Default webcam
 *  - Numeric string → Camera index
 *  - Otherwise → Treated as a video/stream path
 *
 * Detected faces are drawn as rectangles and displayed in a live window.
 */
void OpenComputerVision::detect_faces() {
    cv::CascadeClassifier face_cascade;

    if (!face_cascade.load(R"(..\x64\Debug\haarcascade_frontalface_default.xml)")) {
        if (!face_cascade.load("haarcascade_frontalface_default.xml")) {
            std::cerr << "Error loading cascade classifier" << std::endl;
            return;
        }
    }

	getSourceFromUser();

    if (cap.isOpened()) {
        cv::Mat frame;
        while (true) {
            cap >> frame;
            if (frame.empty()) {
                std::cerr << "No captured frame -- Break!" << std::endl;
                break;
            }

            std::vector<cv::Rect> faces;
            cv::Mat gray;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

            face_cascade.detectMultiScale(gray, faces, 1.1, 5, 0, cv::Size(30, 30));

            for (size_t i = 0; i < faces.size(); i++) {
                cv::rectangle(frame, faces[i], cv::Scalar(255, 0, 0), 2);
            }

            cv::imshow("Face Detection", frame);
            if (cv::waitKey(30) >= 0) break;
        }
        cap.release();
        cv::destroyAllWindows();
    }
    else {
        std::cerr << "Error opening video stream" << std::endl;
    }
}

/**
 * @brief Applies Gaussian blur to the video stream.
 *
 * Prompts the user for blur intensity (odd number) and then applies a Gaussian blur
 * to each frame of the selected video or camera stream.
 */
void OpenComputerVision::blur() {
    std::cout << "Choose blur intensity(odd number) : " << std::endl;
    uint8_t blur_intensity;
    std::cin >> blur_intensity;
    getSourceFromUser();
    if (cap.isOpened()) {
        cv::Mat frame;
        while (true) {
            cap >> frame;
            if (frame.empty()) {
                std::cerr << "No captured frame -- Break!" << std::endl;
                break;
            }
            cv::Mat blurred;
            cv::GaussianBlur(frame, blurred, cv::Size(blur_intensity, blur_intensity), 0);
            cv::imshow("Blurred Video", blurred);
            if (cv::waitKey(30) >= 0) break;
        }
        cap.release();
        cv::destroyAllWindows();
    }
    else {
        std::cerr << "Error opening video stream" << std::endl;
    }
}

/**
 * @brief Performs edge detection on the video stream using Canny algorithm.
 *
 * Allows dynamic adjustment of low and high thresholds via trackbars.
 */
void OpenComputerVision::detect_edges() {
    getSourceFromUser();

    int l_threshold = 100, h_threshold = 150;
    cv::namedWindow("Edge Detection", cv::WINDOW_AUTOSIZE);

    cv::createTrackbar("Low Threshold", "Edge Detection", &l_threshold, 500);
    cv::createTrackbar("High Threshold", "Edge Detection", &h_threshold, 500);

    if (cap.isOpened()) {
        cv::Mat frame, gray, edges;
        while (true) {
            cap >> frame;
            if (frame.empty()) break;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            l_threshold = cv::getTrackbarPos("Low Threshold", "Edge Detection");
            h_threshold = cv::getTrackbarPos("High Threshold", "Edge Detection");
            cv::Canny(gray, edges, l_threshold, h_threshold);
            cv::imshow("Edge Detection", edges);
            if (cv::waitKey(30) >= 0) break;
        }
        cap.release();
        cv::destroyAllWindows();
    }
    else {
        std::cerr << "Error opening video stream" << std::endl;
    }
}

/**
 * @brief Detects a specific color (Red, Green, or Blue) in the video stream.
 *
 * Prompts the user to choose a color and highlights it in real time using HSV thresholding.
 */
void OpenComputerVision::detect_color() {
    std::cout << "Choose color to detect (R)ed, (G)reen, (B)lue: ";
    char color_choice;
    std::cin >> color_choice;

    cv::Scalar lower1, upper1, lower2, upper2;
    bool valid_choice = true;
    bool is_red = false;

    switch (color_choice) {
    case 'R':
    case 'r':
        lower1 = cv::Scalar(0, 120, 70);
        upper1 = cv::Scalar(10, 255, 255);
        lower2 = cv::Scalar(170, 120, 70);
        upper2 = cv::Scalar(180, 255, 255);
        is_red = true;
        break;
    case 'G':
    case 'g':
        lower1 = cv::Scalar(36, 100, 100);
        upper1 = cv::Scalar(86, 255, 255);
        break;
    case 'B':
    case 'b':
        lower1 = cv::Scalar(94, 80, 2);
        upper1 = cv::Scalar(126, 255, 255);
        break;
    default:
        std::cout << "Invalid color choice" << std::endl;
        valid_choice = false;
        break;
    }

    if (!valid_choice) return;

    getSourceFromUser();

    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::namedWindow("Color Detection", cv::WINDOW_AUTOSIZE);

    cv::Mat frame, hsv, mask, result;

    while (true) {
        if (!cap.read(frame)) {
            std::cerr << "Failed to grab frame!" << std::endl;
            break;
        }
        cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

        mask = cv::Mat::zeros(frame.size(), CV_8UC1);

        if (is_red) {
            cv::Mat mask1, mask2;
            cv::inRange(hsv, lower1, upper1, mask1);
            cv::inRange(hsv, lower2, upper2, mask2);
            mask = mask1 | mask2;
        }
        else {
            cv::inRange(hsv, lower1, upper1, mask);
        }

        result = cv::Mat::zeros(frame.size(), frame.type());

        cv::bitwise_and(frame, frame, result, mask);

        cv::imshow("Color Detection", result);

        if (cv::waitKey(30) >= 0) break;
    }

    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Converts the video stream to grayscale.
 *
 * Displays each frame in a separate window in real time.
 */
void OpenComputerVision::convert_gray() {
    getSourceFromUser();
    if (cap.isOpened()) {
        cv::Mat frame, gray;
        while (true) {
            cap >> frame;
            if (frame.empty()) break;
            gray = cv::Mat::zeros(frame.size(), CV_8UC1);
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            cv::imshow("Grayscale Video", gray);
            if (cv::waitKey(30) >= 0) break;
        }
        cap.release();
        cv::destroyAllWindows();
    }
    else {
        std::cerr << "Error opening video stream" << std::endl;
    }
}

/**
 * @brief Converts the video stream to a binary (black-and-white) image.
 *
 * Uses adaptive thresholding for each frame and displays the result in real time.
 */
void OpenComputerVision::convert_binary() {
    getSourceFromUser();
    cv::namedWindow("Binary Conversion", cv::WINDOW_AUTOSIZE);
    if (cap.isOpened()) {
        cv::Mat frame, gray, binary;
        while (true) {
            cap >> frame;
            if (frame.empty()) break;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            cv::adaptiveThreshold(gray, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                cv::THRESH_BINARY, 11, 2);
            cv::imshow("Binary Conversion", binary);
            if (cv::waitKey(30) >= 0) break;
        }
        cap.release();
        cv::destroyAllWindows();
    }
    else {
        std::cerr << "Error opening video stream" << std::endl;
    }
}

/**
 * @brief Performs image segmentation using the Watershed algorithm.
 *
 * Converts each frame to grayscale, applies Gaussian blur, thresholds to binary,
 * computes sure foreground and background regions, and visualizes watershed boundaries.
 */
void OpenComputerVision::segment_image() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::Mat frame, gray, blur, binary, kernel, dist, sure_fg, sure_bg, unknown, markers, result;

    while (true) {
        if (!cap.read(frame) || frame.empty()) break;

        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, blur, cv::Size(5, 5), 0);
        cv::threshold(blur, binary, 0, 255, cv::THRESH_BINARY_INV + cv::THRESH_OTSU);
        kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3, 3));
        cv::morphologyEx(binary, binary, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 2);
        cv::dilate(binary, sure_bg, kernel, cv::Point(-1, -1), 3);
        cv::distanceTransform(binary, dist, cv::DIST_L2, 5);
        cv::normalize(dist, dist, 0, 1.0, cv::NORM_MINMAX);
        cv::threshold(dist, sure_fg, 0.5, 1.0, cv::THRESH_BINARY);
        sure_fg.convertTo(sure_fg, CV_8U);
        unknown = sure_bg - sure_fg;
        cv::connectedComponents(sure_fg, markers);
        markers = markers + 1;
        markers.setTo(0, unknown);
        cv::Mat frame_copy = frame.clone();
        cv::watershed(frame_copy, markers);
        result = frame.clone();
        result.setTo(cv::Scalar(0, 0, 255), markers == -1);
        cv::imshow("Original", frame);
        cv::imshow("Binary", binary);
        cv::imshow("Watershed Result", result);
        if (cv::waitKey(30) >= 0) break;
    }

    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Computes and displays the grayscale histogram of the video stream.
 *
 * Normalizes the histogram and visualizes it alongside the original and grayscale frames.
 */
void OpenComputerVision::show_histogram() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }
    cv::Mat frame, gray;
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        int histSize = 256;
        float range[] = { 0, 256 };
        const float* histRange = { range };
        cv::Mat hist;
        cv::calcHist(&gray, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange);
        cv::normalize(hist, hist, 0, 400, cv::NORM_MINMAX);
        int hist_w = 512; int hist_h = 400;
        int bin_w = cvRound((double)hist_w / histSize);
        cv::Mat histImage(hist_h, hist_w, CV_8UC3, cv::Scalar(0, 0, 0));
        for (int i = 1; i < histSize; i++) {
            cv::line(histImage,
                cv::Point(bin_w * (i - 1), hist_h - cvRound(hist.at<float>(i - 1))),
                cv::Point(bin_w * (i), hist_h - cvRound(hist.at<float>(i))),
                cv::Scalar(255, 255, 255), 2);
        }
        cv::imshow("Video Frame", frame);
        cv::imshow("Grayscale Frame", gray);
        cv::imshow("Histogram", histImage);
        if (cv::waitKey(30) >= 0) break;
    }
    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Performs histogram equalization on the Y channel of each frame.
 *
 * Enhances image contrast while preserving color information.
 */
void OpenComputerVision::equalize_histogram() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::Mat frame, ycrcb, result;
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        cv::cvtColor(frame, ycrcb, cv::COLOR_BGR2YCrCb);
        std::vector<cv::Mat> channels;
        cv::split(ycrcb, channels);
        cv::equalizeHist(channels[0], channels[0]);
        cv::merge(channels, ycrcb);
        cv::cvtColor(ycrcb, result, cv::COLOR_YCrCb2BGR);
        cv::imshow("Original Frame", frame);
        cv::imshow("Equalized RGB Histogram", result);
        if (cv::waitKey(30) >= 0) break;
    }

    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Removes the background from the video stream using MOG2 background subtraction.
 *
 * Keeps the foreground objects and displays the masked frame in real time.
 */
void OpenComputerVision::remove_background() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::Ptr<cv::BackgroundSubtractor> pBackSub = cv::createBackgroundSubtractorMOG2();
    cv::Mat frame, fgMask, result;
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        pBackSub->apply(frame, fgMask);
        cv::Mat mask_rgb;
        cv::cvtColor(fgMask, mask_rgb, cv::COLOR_GRAY2BGR);
        cv::bitwise_and(frame, mask_rgb, result);
        cv::imshow("Original Frame", frame);
        cv::imshow("Foreground RGB", result);
        if (cv::waitKey(30) >= 0) break;
    }

    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Stabilizes a shaky video stream using optical flow and affine transformations.
 *
 * Displays both the original and stabilized frames in real time.
 */
void OpenComputerVision::stabilize_video() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::Mat prev_frame, prev_gray;
    cv::Mat frame, gray, stabilized_frame;
    cap >> prev_frame;
    if (prev_frame.empty()) {
        std::cerr << "No frames in video!" << std::endl;
        return;
    }
    cv::cvtColor(prev_frame, prev_gray, cv::COLOR_BGR2GRAY);
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        std::vector<cv::Point2f> prev_pts, curr_pts;
        cv::goodFeaturesToTrack(prev_gray, prev_pts, 200, 0.01, 30);
        std::vector<uchar> status;
        std::vector<float> err;
        cv::calcOpticalFlowPyrLK(prev_gray, gray, prev_pts, curr_pts, status, err);
        std::vector<cv::Point2f> filtered_prev_pts, filtered_curr_pts;
        for (size_t i = 0; i < status.size(); i++) {
            if (status[i]) {
                filtered_prev_pts.push_back(prev_pts[i]);
                filtered_curr_pts.push_back(curr_pts[i]);
            }
        }
        cv::Mat T = cv::estimateAffinePartial2D(filtered_prev_pts, filtered_curr_pts);
        cv::warpAffine(frame, stabilized_frame, T, frame.size());
        cv::imshow("Original Frame", frame);
        cv::imshow("Stabilized Frame", stabilized_frame);
        if (cv::waitKey(30) >= 0) break;
        prev_gray = gray.clone();
    }
    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Computes and visualizes dense optical flow between consecutive frames.
 *
 * Uses Farneback's method to compute flow vectors and overlays them on the video
 * as arrows and points, showing motion patterns in real time.
 */
void OpenComputerVision::optical_flow() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }

    cv::Mat prev_frame, prev_gray;
    cv::Mat frame, gray, flow;
    cap >> prev_frame;
    if (prev_frame.empty()) {
        std::cerr << "No frames in video!" << std::endl;
        return;
    }
    cv::cvtColor(prev_frame, prev_gray, cv::COLOR_BGR2GRAY);

    const int step = 16;

    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::calcOpticalFlowFarneback(prev_gray, gray, flow,
            0.5, 3, 15, 3, 5, 1.2, 0);

        for (int y = 0; y < frame.rows; y += step) {
            for (int x = 0; x < frame.cols; x += step) {
                const cv::Point2f& fxy = flow.at<cv::Point2f>(y, x);
                cv::line(frame,
                    cv::Point(x, y),
                    cv::Point(cvRound(x + fxy.x), cvRound(y + fxy.y)),
                    cv::Scalar(0, 255, 0), 1, cv::LINE_AA);
                cv::circle(frame,
                    cv::Point(x, y),
                    1, cv::Scalar(0, 0, 255), -1);
            }
        }

        cv::imshow("Optical Flow Lines", frame);
        if (cv::waitKey(30) >= 0) break;
        prev_gray = gray.clone();
    }

    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Detects key feature points in the video using ORB detector.
 *
 * Draws keypoints on each frame and displays them in real time.
 */
void OpenComputerVision::detect_features() {
    getSourceFromUser();
    if (!cap.isOpened()) {
        std::cerr << "Error opening video stream" << std::endl;
        return;
    }
    cv::Ptr<cv::Feature2D> detector = cv::ORB::create();
    cv::Mat frame, gray, keypoints_frame;
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        std::vector<cv::KeyPoint> keypoints;
        detector->detect(gray, keypoints);
        cv::drawKeypoints(frame, keypoints, keypoints_frame, cv::Scalar(0, 255, 0),
            cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
        cv::imshow("Feature Detection", keypoints_frame);
        if (cv::waitKey(30) >= 0) break;
    }
    cap.release();
    cv::destroyAllWindows();
}

/**
 * @brief Opens a full-screen drawing canvas for freehand painting.
 *
 * Supports mouse-based drawing, brush size/color adjustment, clearing, and saving
 * the canvas. Real-time display with instructional overlay.
 */
void OpenComputerVision::draw() {
    cv::namedWindow("Paint", cv::WINDOW_NORMAL);
    cv::setWindowProperty("Paint", cv::WND_PROP_FULLSCREEN, cv::WINDOW_FULLSCREEN);

    int canvas_width = 1920;
    int canvas_height = 1080;
    cv::Mat canvas(canvas_height, canvas_width, CV_8UC3, cv::Scalar(255, 255, 255));

    int brush_size = 5;
    cv::Scalar brush_color = cv::Scalar(0, 0, 0);

    bool drawing = false;
    cv::Point prev_point(-1, -1);

    auto onMouse = [](int event, int x, int y, int flags, void* userdata) {
        auto data = reinterpret_cast<std::tuple<cv::Mat*, bool*, cv::Point*, int*, cv::Scalar*>*>(userdata);
        cv::Mat* canvas = std::get<0>(*data);
        bool* drawing = std::get<1>(*data);
        cv::Point* prev_point = std::get<2>(*data);
        int* brush_size = std::get<3>(*data);
        cv::Scalar* brush_color = std::get<4>(*data);

        if (event == cv::EVENT_LBUTTONDOWN) {
            *drawing = true;
            *prev_point = cv::Point(x, y);
        }
        else if (event == cv::EVENT_MOUSEMOVE && *drawing) {
            cv::line(*canvas, *prev_point, cv::Point(x, y), *brush_color, *brush_size, cv::LINE_AA);
            *prev_point = cv::Point(x, y);
        }
        else if (event == cv::EVENT_LBUTTONUP) {
            *drawing = false;
            *prev_point = cv::Point(-1, -1);
        }
        };

    std::tuple<cv::Mat*, bool*, cv::Point*, int*, cv::Scalar*> callback_data =
    { &canvas, &drawing, &prev_point, &brush_size, &brush_color };
    cv::setMouseCallback("Paint", onMouse, &callback_data);

    while (true) {
        cv::Mat display;
        canvas.copyTo(display);

        cv::Rect panel_rect(0, 0, 600, 300);
        cv::Mat panel_roi = display(panel_rect);
        cv::Mat dark(panel_rect.height, panel_rect.width, display.type(), cv::Scalar(50, 50, 50));
        double alpha = 0.6;
        cv::addWeighted(dark, alpha, panel_roi, 1 - alpha, 0, panel_roi);

        int y = 40, dy = 40;
        double font_scale = 0.9;
        int thickness = 2;

        cv::putText(display, "Paint App Controls:", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(255, 255, 255), thickness);
        y += dy;
        cv::putText(display, "Left Mouse Drag - Draw", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;
        cv::putText(display, "c - Clear Canvas", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;
        cv::putText(display, "s - Save Drawing", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;
        cv::putText(display, "q - Quit", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;
        cv::putText(display, "b/r/g/u - Brush Color (Black/Red/Green/Blue)", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;
        cv::putText(display, "+/- - Brush Size (" + std::to_string(brush_size) + ")", cv::Point(10, y), cv::FONT_HERSHEY_SIMPLEX, font_scale, cv::Scalar(200, 200, 255), 2);
        y += dy;

        cv::rectangle(display, cv::Point(200, y - 25), cv::Point(240, y + 5), brush_color, cv::FILLED);

        cv::imshow("Paint", display);

        char key = (char)cv::waitKey(1);
        if (key == 'q') break;
        else if (key == 'c') canvas.setTo(cv::Scalar(255, 255, 255));
        else if (key == 's') {
            std::string filename = "drawing_" + std::to_string(time(0)) + ".png";
            cv::imwrite(filename, canvas);
            std::cout << "Saved drawing as " << filename << std::endl;
        }
        else if (key == 'b') brush_color = cv::Scalar(0, 0, 0);
        else if (key == 'r') brush_color = cv::Scalar(0, 0, 255);
        else if (key == 'g') brush_color = cv::Scalar(0, 255, 0);
        else if (key == 'u') brush_color = cv::Scalar(255, 0, 0);
        else if (key == '+') brush_size = std::min(50, brush_size + 1);
        else if (key == '-') brush_size = std::max(1, brush_size - 1);
    }

    cv::destroyAllWindows();
}
