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

## Dashboard
Cyberpunk operator UI: agent list, quick actions (sysinfo/pslist/recon/screenshot), command bar (cmd/ps), live terminal.

## Modules
cmd, ps, sysinfo, pslist, kill, recon, screenshot, persist (opt-in).

No credential theft, keylogging, injection, or AV bypass.
