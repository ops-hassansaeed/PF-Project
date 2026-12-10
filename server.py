# Bridge only (not part of marks): saves input.txt, runs the C++ program, returns output.txt
import os, subprocess
from http.server import BaseHTTPRequestHandler, HTTPServer

os.chdir(os.path.dirname(os.path.abspath(__file__)))
PROGRAM = os.path.abspath("restaurant.exe" if os.name == "nt" else "restaurant")

class Handler(BaseHTTPRequestHandler):
    def reply(self, data, kind="text/plain", code=200):
        self.send_response(code)
        self.send_header("Content-Type", kind)
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        files = {"/": ("index.html", "text/html; charset=utf-8"), "/menu.txt": ("menu.txt", "text/plain")}
        for pic in ("bakery.jpg", "noodles.jpg", "flames.jpg"):
            files["/img/" + pic] = ("img/" + pic, "image/jpeg")
        if self.path not in files:
            return self.reply(b"Not found", code=404)
        name, kind = files[self.path]
        with open(name, "rb") as f:
            self.reply(f.read(), kind)

    def do_POST(self):
        body = self.rfile.read(int(self.headers["Content-Length"])).decode()
        with open("input.txt", "w") as f:
            f.write(body)
        subprocess.run([PROGRAM], check=True, timeout=5)
        with open("output.txt", "rb") as f:
            self.reply(f.read())

print("Open http://localhost:8000")
HTTPServer(("127.0.0.1", 8000), Handler).serve_forever()
