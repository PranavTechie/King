# King — Modular C++ Red Team C2 Lab

Authorized internal lab use only.

## Structure
```
RAT_Package/
  server/          Python multi-agent TLS server
  agent/           Modular C++17 agent sources
    src/           one module per feature
    agent.json     config next to EXE
    build.bat      MinGW build
    CMakeLists.txt MSVC/CMake
```

## Build agent (MinGW)
```
cd RAT_Package/agent
build.bat
```
Produces headless `NetworkDiagnosticTool.exe` (no console).  
Place `agent.json` in the same folder. Run with no arguments.  
Optional: `NetworkDiagnosticTool.exe --console`

## Build (CMake/MSVC)
```
cd RAT_Package/agent
mkdir build && cd build
cmake .. -G "NMake Makefiles"   # or Visual Studio generator
cmake --build . --config Release
```

## Server
```
cd RAT_Package/server
python server.py
```
CLI: `agents` → `use <id>` → `cmd whoami` / `sysinfo` / `pslist` / `recon` / `screenshot`

## Modules
cmd, ps, sysinfo, pslist, kill, upload, download, screenshot, recon, persist (opt-in Startup .bat only).

No credential theft, keylogging, injection, or AV bypass.
