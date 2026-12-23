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
- **Terminal** — Sysinfo, Process List, Recon, Screenshot, Kill Process, Persist, CMD/PowerShell bar, live output
- **File Transfer** — single file upload/download, history with download buttons
- **Folder Transfer** — download folder (agent zips via PowerShell Compress-Archive, server serves ZIP), upload ZIP (agent Expand-Archive), folder history with ZIP download links

## Modules
cmd, ps, sysinfo, pslist, kill, recon, screenshot, upload, download, folder_download, folder_upload, persist (opt-in Startup .bat).

No credential theft, keylogging, injection, or AV bypass.
