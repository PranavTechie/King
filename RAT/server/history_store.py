"""SQLite history store for C2 dashboard."""
import sqlite3
import time
from pathlib import Path

DB_PATH = Path(__file__).parent / "data" / "c2_history.db"
DB_PATH.parent.mkdir(parents=True, exist_ok=True)

def _conn():
    c = sqlite3.connect(DB_PATH)
    c.row_factory = sqlite3.Row
    return c

def init():
    with _conn() as c:
        c.executescript("""
        CREATE TABLE IF NOT EXISTS files (
            id INTEGER PRIMARY KEY,
            agent_id TEXT, direction TEXT, name TEXT, remote TEXT,
            status TEXT, ts TEXT, size INTEGER, saved_path TEXT
        );
        CREATE TABLE IF NOT EXISTS folders (
            id INTEGER PRIMARY KEY,
            agent_id TEXT, direction TEXT, name TEXT, remote TEXT,
            status TEXT, ts TEXT, size INTEGER, saved_path TEXT
        );
        CREATE TABLE IF NOT EXISTS webcam (
            id INTEGER PRIMARY KEY,
            agent_id TEXT, type TEXT, name TEXT,
            ts TEXT, size INTEGER, saved_path TEXT
        );
        """)

def add_file(agent_id, direction, name, remote, status, size, saved_path):
    ts = time.strftime("%Y-%m-%d %H:%M:%S")
    with _conn() as c:
        c.execute("INSERT INTO files VALUES (NULL,?,?,?,?,?,?,?,?)",
                  (agent_id, direction, name, remote, status, ts, size, saved_path))

def add_folder(agent_id, direction, name, remote, status, size, saved_path):
    ts = time.strftime("%Y-%m-%d %H:%M:%S")
    with _conn() as c:
        c.execute("INSERT INTO folders VALUES (NULL,?,?,?,?,?,?,?,?)",
                  (agent_id, direction, name, remote, status, ts, size, saved_path))

def add_webcam(agent_id, wtype, name, size, saved_path):
    ts = time.strftime("%Y-%m-%d %H:%M:%S")
    with _conn() as c:
        c.execute("INSERT INTO webcam VALUES (NULL,?,?,?,?,?,?)",
                  (agent_id, wtype, name, ts, size, saved_path))

def list_files(agent_id):
    with _conn() as c:
        rows = c.execute("SELECT * FROM files WHERE agent_id=? ORDER BY id DESC", (agent_id,)).fetchall()
    return [dict(r) for r in rows]

def list_folders(agent_id):
    with _conn() as c:
        rows = c.execute("SELECT * FROM folders WHERE agent_id=? ORDER BY id DESC", (agent_id,)).fetchall()
    return [dict(r) for r in rows]

def list_webcam(agent_id):
    with _conn() as c:
        rows = c.execute("SELECT * FROM webcam WHERE agent_id=? ORDER BY id DESC", (agent_id,)).fetchall()
    return [dict(r) for r in rows]

def clear(kind, agent_id=None):
    table = {"files": "files", "folders": "folders", "webcam": "webcam"}[kind]
    with _conn() as c:
        if agent_id:
            c.execute(f"DELETE FROM {table} WHERE agent_id=?", (agent_id,))
        else:
            c.execute(f"DELETE FROM {table}")
        return c.total_changes
