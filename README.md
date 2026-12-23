# King — Modular C++ Red Team C2 Lab

Authorized internal lab use only.

## Structure
```
RAT_Package/
  server/          Python multi-agent server + web dashboard
    server.py
    templates/dashboard.html
  agent/           Modular C++17 agent
    src/
    agent.json
    build.bat
```

## Build agent (MinGW)
```
cd RAT_Package/agent
build.bat
```
Produces headless `NetworkDiagnosticTool.exe`. Place `agent.json` next to it.

## Server + Dashboard
```
cd RAT_Package/server
pip install -r requirements.txt
python server.py
```
- C2 listener on TCP 4443
- Web dashboard at http://127.0.0.1:8080
- CLI still available in the same terminal

## Dashboard tabs
- **Terminal** — Sysinfo, Process List, Recon, Screenshot, Kill Process, Persist, Unpersist, Webcam Photo, Webcam Video (5s), PANIC / DISARM, CMD/PowerShell bar, live output
- **File Transfer** — single file upload/download, history with download buttons
- **Folder Transfer** — download folder (agent zips via PowerShell Compress-Archive, server serves ZIP), upload ZIP (agent Expand-Archive), folder history with ZIP download links
- **Webcam** — history of photo/video captures with inline preview and download links

## Webcam
Requires FFmpeg in PATH on the target. Agent uses `ffmpeg -f dshow` to capture:
- `webcam_photo` — one JPEG frame
- `webcam_video` — hard-capped 5-second MP4 (no audio)

Errors (no camera, ffmpeg missing, capture failed) are returned as text. Files are saved under `downloads/webcam/` and listed in the Webcam tab with inline `<img>` / `<video>` previews.

## Persistence & Watchdog (lab-visible, no stealth)
Methods (all documented, no AV evasion):
- Startup folder `.bat` (`lab_agent.bat`)
- HKCU `Run` key `KingLabAgent`
- Scheduled tasks `KingLabAgent` (on logon) and `KingLabAgentWatch` (every 5 min)

Watchdog (`--watchdog` mode) checks every ~20s whether the main EXE is running and relaunches it if not. Single-instance mutex prevents spam. Both agent and watchdog refuse to run if the DISARMED marker exists.

## Lab safety (safe-by-default)
In `agent.json`:
```json
{
  "lab_test_mode": true,
  "persistence_enabled": false,
  "watchdog_enabled": false
}
```
While `lab_test_mode` is true and `persistence_enabled` is false, the `persist` command is rejected.

## Panic / Disarm
Dashboard **PANIC / DISARM** button (or send mode `panic`):
- Removes Startup .bat, Run key, and scheduled tasks
- Writes `%ProgramData%\King\DISARMED`
- Exits via `ExitProcess(0)`
- Watchdog will not relaunch while the marker exists

`unpersist` removes the same artifacts without exiting the agent.

## Manual emergency cleanup
1. Delete `%ProgramData%\King\DISARMED` only if you want to re-arm.
2. `reg delete HKCU\Software\Microsoft\Windows\CurrentVersion\Run /v KingLabAgent /f`
3. `schtasks /Delete /TN KingLabAgent /F` and `schtasks /Delete /TN KingLabAgentWatch /F`
4. Delete `lab_agent.bat` from the Startup folder.
5. Kill any `NetworkDiagnosticTool.exe` processes.

## Modules
cmd, ps, sysinfo, pslist, kill, recon, screenshot, upload, download, folder_download, folder_upload, webcam_photo, webcam_video, persist, unpersist, panic.

No credential theft, keylogging, injection, continuous recording, or AV bypass.
