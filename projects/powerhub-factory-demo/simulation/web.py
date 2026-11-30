"""Exercise the original PowerHub page with loopback-only mock firmware HTTP APIs."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
from threading import Thread

from playwright.sync_api import expect, sync_playwright


def simulate(data_dir, image_dir, chromium):
    page_bytes = (data_dir / "index.html.gz").read_bytes()
    defaults = json.loads((data_dir / "config.json").read_text())
    settings = defaults.copy()

    class Firmware(BaseHTTPRequestHandler):
        def send_body(self, body, content_type, encoding=None):
            self.send_response(200)
            self.send_header("Content-Type", content_type)
            self.send_header("Content-Length", str(len(body)))
            if encoding:
                self.send_header("Content-Encoding", encoding)
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, payload):
            self.send_body(json.dumps(payload).encode(), "application/json")

        def do_GET(self):
            if self.path == "/":
                self.send_body(page_bytes, "text/html", "gzip")
            elif self.path == "/api/v1/get_config":
                self.send_json(dict(settings, wifiPass=""))
            elif self.path == "/api/v1/get_wifi_list":
                self.send_json({"wifiList": ["PowerHub Lab", "Workshop"] + [""] * 18})
            elif self.path == "/api/v1/get_token":
                self.send_json({"msg": "pending", "token": ""})
            elif self.path == "/api/v1/start_poster":
                settings["startPoster"] = "yes"
                self.send_json({"msg": "ok"})
            elif self.path == "/api/v1/reset_config":
                settings.update(defaults)
                self.send_json({"msg": "ok"})
            else:
                self.send_error(404)

        def do_POST(self):
            if self.path != "/api/v1/set_config":
                self.send_error(404)
                return
            settings.update(json.loads(self.rfile.read(int(self.headers["Content-Length"]))))
            self.send_json({"msg": "ok"})

    image_dir.mkdir(parents=True, exist_ok=True)
    with ThreadingHTTPServer(("127.0.0.1", 0), Firmware) as server:
        worker = Thread(target=server.serve_forever, daemon=True)
        worker.start()
        try:
            base_url = f"http://127.0.0.1:{server.server_port}"
            with sync_playwright() as playwright:
                browser = playwright.chromium.launch(executable_path=chromium)
                page = browser.new_page(viewport={"width": 960, "height": 920})
                page.route("**/*", lambda route: route.continue_()
                           if route.request.url.startswith(f"{base_url}/") else route.abort())
                page_errors = []
                page.on("pageerror", lambda error: page_errors.append(str(error)))
                page.goto(base_url)
                expect(page.get_by_label("Nickname", exact=True)).to_have_value("PowerHub")

                page.get_by_role("button", name="Scan WiFi").click()
                page.get_by_text("PowerHub Lab", exact=True).click()
                expect(page.get_by_label("SSID", exact=True)).to_have_value("PowerHub Lab")
                page.screenshot(path=image_dir / "cover.png", animations="disabled")

                page.get_by_label("Password", exact=True).fill("simulation-only")
                page.get_by_role("button", name="Start", exact=True).click()
                expect(page.get_by_role("dialog")).to_contain_text("PowerHub Lab")
                with page.expect_response("**/api/v1/start_poster") as poster:
                    page.get_by_role("button", name="Yes", exact=True).click()
                assert poster.value.ok
                expect(page.get_by_text("Waiting to get token...")).to_be_visible()
                assert settings["startPoster"] == "yes"
                assert settings["wifiSsid"] == "PowerHub Lab"
                assert settings["wifiPass"] == "simulation-only"
                page.screenshot(path=image_dir / "setup-status.png", animations="disabled")
                assert not page_errors, page_errors
                print("PASS: original gzip page, Wi-Fi scan, setup save, poster start, pending token state.")
                browser.close()
        finally:
            server.shutdown()
            worker.join()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data_dir", type=Path, help="Pinned upstream powerhub/data directory")
    parser.add_argument("image_dir", type=Path, help="Destination for screenshots")
    parser.add_argument("--chromium", default=None, help="Use a system Chromium executable")
    args = parser.parse_args()
    simulate(args.data_dir, args.image_dir, args.chromium)
