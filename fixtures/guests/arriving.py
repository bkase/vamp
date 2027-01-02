"""A server on this machine for `arriving.m`, and whoever talks to it.

    python3 -I fixtures/guests/arriving.py COMMAND...

runs the command with VAMP_HOST_LOOPBACK=1, and with the server's address in the app's environment as PEER.
"""
import os, socket, subprocess, sys, threading, time


def serve(c):
    try:
        with c:
            f = c.makefile("rb")
            line = f.readline().decode().split()
            if len(line) < 2: return
            method, path = line[0], line[1]
            heads = {}
            while (h := f.readline().decode().strip()): heads[h.split(":")[0].lower()] = h.split(":", 1)[1].strip()
            body = f.read(int(heads.get("content-length", 0)))
            say = lambda s: c.sendall(s if isinstance(s, bytes) else s.encode())
            whole = lambda s, status="200 OK", more="": say(f"HTTP/1.1 {status}\r\nContent-Length: {len(s)}\r\n{more}\r\n" + ("" if method == "HEAD" else s))
            if path == "/plain": whole("hello", more="X-Peer: yes\r\nContent-Type: text/plain\r\n")
            elif path == "/echo": whole(f"{method} {heads.get('x-mine')} {heads.get('authorization')} {len(body)} {body[:20].decode()}")
            elif path == "/pieces":
                say("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n4\r\none \r\n"); time.sleep(0.02); say("3\r"); time.sleep(0.02); say("\ntwo\r\n0\r\n\r\n")
            elif path == "/open": say("HTTP/1.0 200 OK\r\n\r\nuntil it closes")
            elif path == "/moved": whole("", "302 Found", "Location: /plain\r\n")
            elif path == "/away": whole("", "302 Found", "Location: http://192.0.2.1/\r\n")
            elif path == "/round": whole("", "302 Found", "Location: /round\r\n")
            elif path == "/nothing": say("HTTP/1.1 204 No Content\r\n\r\n")
            elif path == "/missing": whole("none", "404 Not Found")
            elif path == "/broken": say("HTTP/1.1 200 OK\r\nContent-Length: 50\r\n\r\nhalf")
            elif path == "/slow": time.sleep(0.3); whole("at last")
            elif path == "/never": f.read()
            elif path == "/large": whole("x" * 3_000_000)
            # Modified to delay the first event only for the clock check.
            elif path in ("/events", "/timed-events"):
                say("HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\nConnection: close\r\n\r\n")
                # The delegate holds the response for 100 ms. Without
                # this head start, two of the five 50 ms intervals can
                # pass before the first delivery, right at the 150 ms
                # lower bound. Keep the other streams immediate.
                if path == "/timed-events": time.sleep(0.1)
                for i in range(100): say(f"data: {i}\n\n"); time.sleep(0.05)
    except OSError: pass


s = socket.create_server(("127.0.0.1", 0))
def go():
    while True: threading.Thread(target=serve, args=(s.accept()[0],), daemon=True).start()
threading.Thread(target=go, daemon=True).start()
env = dict(os.environ, VAMP_HOST_LOOPBACK="1", VAMP_ENV=f"PEER=http://localhost:{s.getsockname()[1]}\nTWO=two words\nEMPTY=\n")
sys.stdout.flush()
os._exit(subprocess.run(sys.argv[1:], env=env).returncode)
