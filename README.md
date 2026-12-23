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
- **Terminal** — Sysinfo, Process List, Recon, Screenshot, Kill Process (PID prompt), Persist (Startup), CMD/PowerShell bar
- **File Transfer** — Download from target (remote path), Upload to target (file picker + remote path)
- **Screenshots** — inline viewer of captured images
- **System Info** — selected agent cards

## Modules
cmd, ps, sysinfo, pslist, kill, recon, screenshot, upload, download, persist (opt-in Startup .bat).

No credential theft, keylogging, injection, or AV bypass.
