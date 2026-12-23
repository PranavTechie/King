#pragma once
#include <string>

struct WebcamResult {
    bool ok = false;
    std::string path;
    std::string error;
};

WebcamResult capture_webcam_photo();
WebcamResult capture_webcam_video(int seconds = 5);
