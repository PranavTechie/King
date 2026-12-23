# King — Modular C++ Red Team C2 Lab

Authorized internal lab use only.

## Structure
```
RAT/
  server/          Python multi-agent server + web dashboard
    server.py
    history_store.py
    data/c2_history.db
    templates/dashboard.html
  agent/           Modular C++17 agent
```

## Server + Dashboard
```
cd RAT/server
pip install -r requirements.txt
python server.py
```
- C2 listener on TCP 4444
- Web dashboard at http://0.0.0.0:9000

## History persistence
File, folder, and webcam history is stored in `RAT/server/data/c2_history.db` (SQLite). Entries survive server restarts. Each history section in the dashboard has a **Clear History** button that can also optionally delete the associated files from disk.

## Dashboard tabs
- **Terminal** — Sysinfo, Process List, Recon, Screenshot, Kill, Persist, Unpersist, PANIC/DISARM, command bar
- **File Transfer** — upload/download + persistent history + Clear History
- **Folder Transfer** — folder zip download/upload + persistent history + Clear History
- **Webcam** — photo/5s video + persistent history with inline previews + Clear History

## Modules
cmd, ps, sysinfo, pslist, kill, recon, screenshot, upload, download, folder_download, folder_upload, webcam_photo, webcam_video, persist, unpersist, panic.

No credential theft, keylogging, injection, continuous recording, or AV bypass.
