# King — Lightweight C2 Remote Shell Agent (Lab Only)

Authorized Red Team cybersecurity lab tooling.

## Components

| File | Role |
|------|------|
| `c2_server.py` | Operator-side socket server |
| `c2_agent.py` | Windows target agent |

## Features

- CMD access (`cmd <command>`)
- PowerShell access (`ps <command>`)
- Shared-secret token handshake (SHA-256)
- Auto-reconnect on drop
- Server-side audit logging (`c2_audit.log`)
- Standalone EXE via PyInstaller

## Quick start

1. Edit `SECRET`, `HOST`/`PORT` in `c2_server.py` and matching values in `c2_agent.py`.
2. Operator: `python c2_server.py`
3. Target (Windows): `python c2_agent.py` or build EXE:
   ```
   pip install pyinstaller
   pyinstaller --onefile --noconsole --name c2_agent c2_agent.py
   ```
4. At `c2>` prompt:
   - `cmd whoami`
   - `ps Get-Process | Select-Object -First 5`

## Scope

Strictly for authorized lab testing. No persistence, no privilege escalation, no AV evasion, no data exfiltration.
