#include "webcam.h"
#include "shell.h"
#include <windows.h>
#include <string>

static std::string temp_path(const char* ext) {
    char tmp[MAX_PATH]{};
    GetTempPathA(MAX_PATH, tmp);
    return std::string(tmp) + "webcam_" + std::to_string(GetTickCount()) + ext;
}

static bool ffmpeg_available() {
    return run_cmd("where ffmpeg").find("ffmpeg") != std::string::npos;
}

static std::string first_dshow_camera() {
    std::string out = run_cmd("ffmpeg -list_devices true -f dshow -i dummy 2>&1");
    auto p = out.find("\"");
    if (p == std::string::npos) return {};
    auto e = out.find("\"", p + 1);
    if (e == std::string::npos) return {};
    return out.substr(p + 1, e - p - 1);
}

WebcamResult capture_webcam_photo() {
    WebcamResult r;
    if (!ffmpeg_available()) { r.error = "ffmpeg not found"; return r; }
    auto cam = first_dshow_camera();
    if (cam.empty()) { r.error = "no camera"; return r; }
    r.path = temp_path(".jpg");
    std::string cmd = "ffmpeg -y -f dshow -i video=\"" + cam + "\" -frames:v 1 \"" + r.path + "\"";
    run_cmd(cmd);
    if (GetFileAttributesA(r.path.c_str()) == INVALID_FILE_ATTRIBUTES) { r.error = "capture failed"; return r; }
    r.ok = true;
    return r;
}

WebcamResult capture_webcam_video(int seconds) {
    if (seconds > 5) seconds = 5;
    WebcamResult r;
    if (!ffmpeg_available()) { r.error = "ffmpeg not found"; return r; }
    auto cam = first_dshow_camera();
    if (cam.empty()) { r.error = "no camera"; return r; }
    r.path = temp_path(".mp4");
    std::string cmd = "ffmpeg -y -f dshow -i video=\"" + cam + "\" -t " + std::to_string(seconds) + " -c:v libx264 -an \"" + r.path + "\"";
    run_cmd(cmd);
    if (GetFileAttributesA(r.path.c_str()) == INVALID_FILE_ATTRIBUTES) { r.error = "record failed"; return r; }
    r.ok = true;
    return r;
}
