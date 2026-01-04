#include <memory>
#include <iostream>
#include <string>
#include <chrono>
#include "OpenComputerVision.h"

// ANSI color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[97m"
#define BOLD    "\033[1m"

void display_intro() {
    std::cout << BOLD << CYAN;
    std::cout << R"(

       .,oo8888888888888888ooo,.
    ,od88888888888888888888888888oo,
 ,o0MMMMMMMMNMMMMM8888888888888888888o.
d888888888V'.o   ```VoooooooOOOOOOOOIII,
l888LLLLl:  O , ,O    ``VlMM88888IIAMMMMMOMb,
l8888888LLb `VooV',O,MoodlM88888IIIMMMMV'ddMOMb,
l88888888888booooooOlllllIIIIIIIIIAMMV',dMMOOMMMb,
888888888888888888LLLLIAMMMMMMMMMMMMMMMMMOOOMMMMMMb,
8M8888888888LLLMMMAAMMMAAMMMMMMMMMMMMMMOOOOMMMMMMMMb
88M8888888lll888888mmmmmmmmmmmmmmvvvvvvvvvvvvv,`MMMM
8888M888888llllllllllllllV::::V''~~        ~~'V lMMV
M8888MMM888888TTTMl8lllllb:::V'                `IiM'
MMMMM8888M8k88888l8Mklllllk:A'                  `V'
lMMMMMM888888888888MMMMMlll:M  Essam El-Tobgi
l8MM8MMMM8888888888888MMMMllM

    )" << RESET;

    std::cout << BOLD << YELLOW
        "EAGLE EYE"
        << RESET << "\n\n";

    std::cout << GREEN << "Author: Essam El-Tobgi" << RESET << "\n";
    auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char dateStr[26] = {};
    ctime_s(dateStr, sizeof(dateStr), &now);
    std::cout << GREEN << "Date: " << dateStr << RESET << "\n";

    std::cout << MAGENTA << BOLD << "Available Options:\n" << RESET;
    std::cout << BLUE << "1  - Face Detection\n"
        << "2  - Media Player\n"
        << "3  - Blurring\n"
        << "4  - Detect Edges\n"
        << "5  - Color Filter\n"
        << "6  - Convert Gray\n"
        << "7  - Convert Binary (Adaptive)\n"
        << "8  - Segment Video\n"
        << "9  - Show Histogram\n"
        << "10 - Equalize Histogram\n"
        << "11 - Remove Background\n"
        << "12 - Stabilize Video\n"
        << "13 - Optical Flow\n"
        << "14 - Detect Features\n"
        << "15 - Magic Draw\n"
        << "99 - Exit\n" << RESET << std::endl;
}

int main(int argc, char** argv) {
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_WARNING);
    display_intro();

    int choice;
    bool running = true;
    std::string source = "0";
    auto ocv = std::make_unique<OpenComputerVision>(source, "Eagle Eye");

    while (running) {
        std::cout << BOLD << CYAN << "\nEnter your choice: " << RESET;
        std::cin >> choice;

        switch (choice) {
        case 1:  ocv->detect_faces(); break;
        case 2:  ocv->play(); break;
        case 3:  ocv->blur(); break;
        case 4:  ocv->detect_edges(); break;
        case 5:  ocv->detect_color(); break;
        case 6:  ocv->convert_gray(); break;
        case 7:  ocv->convert_binary(); break;
        case 8:  ocv->segment_image(); break;
        case 9:  ocv->show_histogram(); break;
        case 10: ocv->equalize_histogram(); break;
        case 11: ocv->remove_background(); break;
        case 12: ocv->stabilize_video(); break;
        case 13: ocv->optical_flow(); break;
        case 14: ocv->detect_features(); break;
        case 15: ocv->draw(); break;
        case 99: running = false; break;
        default: std::cout << RED << "Please enter a valid option!" << RESET << std::endl;
        }
    }

    std::cout << GREEN << "\nThank you for using Eagle Eye! Goodbye.\n" << RESET;
    return 0;
}
