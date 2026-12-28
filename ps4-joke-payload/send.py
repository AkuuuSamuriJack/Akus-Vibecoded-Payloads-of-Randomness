#!/usr/bin/env python3
"""Send "ps4 to ps5 converter (WORKING).elf" to a PS4 (GoldHEN PayLoader on 9090, or elfldr on 9021).

Usage: python3 send.py <PS4_IP> [port] [file]
"""
import socket
import sys

host = sys.argv[1] if len(sys.argv) > 1 else "192.168.1.100"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 9021
path = sys.argv[3] if len(sys.argv) > 3 else "ps4 to ps5 converter (WORKING).elf"

data = open(path, "rb").read()
print(f"[*] sending {len(data)} bytes to {host}:{port} ...")

s = socket.socket()
s.settimeout(20)
s.connect((host, port))
s.sendall(data)
try:
    s.shutdown(socket.SHUT_WR)
except OSError:
    pass
s.close()
print("[*] sent. Watch the PS4 screen.")
