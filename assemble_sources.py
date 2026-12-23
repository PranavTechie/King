#!/usr/bin/env python3
"""Reassemble c2_server.py and c2_agent.py from src_b64/*.b64 parts."""
from pathlib import Path
import base64
import hashlib

ROOT = Path(__file__).resolve().parent
B64 = ROOT / "src_b64"

def restore(name: str) -> None:
    parts = sorted(B64.glob(f"{name}.*.b64"), key=lambda p: int(p.stem.split(".")[-1]))
    if not parts:
        raise SystemExit(f"No parts for {name}")
    data = b"".join(base64.b64decode(p.read_text().encode("ascii")) for p in parts)
    (ROOT / name).write_bytes(data)
    print(f"[+] {name} ({len(data)} bytes) sha256={hashlib.sha256(data).hexdigest()[:16]}...")

if __name__ == "__main__":
    B64.mkdir(exist_ok=True)
    restore("c2_server.py")
    restore("c2_agent.py")
    print("Done. Run: python c2_server.py --help")
