# King — Lab C2 (Python server + native C++ agent)

Authorized internal red-team lab only. No credential theft, keylogging, injection, or AV bypass.

## Architecture
- `server/server.py` — TLS multi-agent Python server, length-prefixed JSON, CLI (`agents`, `use <id>`, commands), `c2_audit.log`.
- `agent/src/` — modular C++17 agent. Compiles to standalone `NetworkDiagnosticTool.exe`.

## Build (MinGW)
```
cd agent
build.bat
```
Produces headless `NetworkDiagnosticTool.exe`. Place `config.json` next to the EXE. Run with no arguments.

Optional debug console: `NetworkDiagnosticTool.exe --console`

## Build (MSVC / CMake)
```
cd agent
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

## Lab usage
1. Generate lab cert: `openssl req -x509 -newkey rsa:2048 -keyout server.key -out server.crt -days 30 -nodes -subj "/CN=lab"`
2. `python server/server.py`
3. Drop `NetworkDiagnosticTool.exe` + `config.json` on lab Windows host.
4. Server CLI: `agents` → `use <id>` → `cmd whoami` / `sysinfo` / `pslist` / `recon` / `screenshot`

## Safety
All modules limited to documented admin functions. Persist is opt-in via config and writes a visible Startup `.bat` only.
