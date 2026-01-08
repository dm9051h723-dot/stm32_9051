#!/usr/bin/env python3
"""
DSP Amplifier Mock Server
模擬 STM32H7 HTTP API，讓前端可以獨立測試

啟動方式：
    python mock_server.py

然後在瀏覽器開啟：
    http://localhost:8080/dashboard.html
"""

from http.server import HTTPServer, SimpleHTTPRequestHandler
import json
import os
from urllib.parse import urlparse, parse_qs

# 預設狀態
state = {
    "power": False,
    "inputs": [
        {"mode": 2, "trim": 0.0, "enabled": True} for _ in range(16)
    ],
    "zones": [
        {
            "mode": 2,
            "volume": 50,
            "enabled": True,
            "inputSels": 0x0003,
            "outputSels": 0x0003,
            "minVolume": 0,
            "maxVolume": 100,
            "initialVolume": 50,
            "fixedVolume": False
        } for _ in range(8)
    ],
    "outputs": [
        {
            "mode": 2,
            "trim": 0.0,
            "delay": 0,
            "polarity": 0,
            "pinkNoise": False,
            "limiter": {"enabled": False, "threshold": 0.0},
            "highPass": {"enabled": False, "freq": 80.0, "order": 2, "shape": 0},
            "lowPass": {"enabled": False, "freq": 12000.0, "order": 2, "shape": 0},
            "eq": [
                {"enabled": False, "type": 0, "freq": 100.0, "gain": 0.0, "q": 1.0},
                {"enabled": False, "type": 0, "freq": 300.0, "gain": 0.0, "q": 1.0},
                {"enabled": False, "type": 0, "freq": 1000.0, "gain": 0.0, "q": 1.0},
                {"enabled": False, "type": 0, "freq": 3000.0, "gain": 0.0, "q": 1.0},
                {"enabled": False, "type": 0, "freq": 10000.0, "gain": 0.0, "q": 1.0},
            ]
        } for _ in range(10)
    ]
}

class DSPMockHandler(SimpleHTTPRequestHandler):
    """處理 DSP API 請求的 Handler"""

    def __init__(self, *args, **kwargs):
        # 設定 html 目錄為根目錄
        self.html_dir = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(__file__))), 'html')
        super().__init__(*args, directory=self.html_dir, **kwargs)

    def log_message(self, format, *args):
        """自訂 log 格式"""
        print(f"[Mock Server] {args[0]}")

    def send_json_response(self, data, status=200):
        """發送 JSON 回應"""
        self.send_response(status)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Access-Control-Allow-Origin', '*')
        self.end_headers()
        self.wfile.write(json.dumps(data).encode())

    def do_OPTIONS(self):
        """處理 CORS preflight"""
        self.send_response(200)
        self.send_header('Access-Control-Allow-Origin', '*')
        self.send_header('Access-Control-Allow-Methods', 'GET, POST, OPTIONS')
        self.send_header('Access-Control-Allow-Headers', 'Content-Type')
        self.end_headers()

    def do_GET(self):
        """處理 GET 請求"""
        parsed = urlparse(self.path)
        path = parsed.path

        # API 路由
        if path == '/DSP/Power':
            self.send_json_response({"status": "ok", "power": state["power"]})
        elif path == '/DSP/Input':
            self.send_json_response({"status": "ok", "inputs": state["inputs"]})
        elif path.startswith('/DSP/Input/'):
            try:
                ch = int(path.split('/')[-1])
                if 0 <= ch < 16:
                    self.send_json_response({"status": "ok", "channel": ch, **state["inputs"][ch]})
                else:
                    self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)
            except ValueError:
                self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)
        elif path == '/DSP/Zone':
            self.send_json_response({"status": "ok", "zones": state["zones"]})
        elif path.startswith('/DSP/Zone/'):
            try:
                z = int(path.split('/')[-1])
                if 0 <= z < 8:
                    self.send_json_response({"status": "ok", "zone": z, **state["zones"][z]})
                else:
                    self.send_json_response({"status": "error", "message": "Invalid zone"}, 400)
            except ValueError:
                self.send_json_response({"status": "error", "message": "Invalid zone"}, 400)
        elif path == '/DSP/Output':
            self.send_json_response({"status": "ok", "outputs": state["outputs"]})
        elif path.startswith('/DSP/Output/'):
            parts = path.split('/')
            try:
                ch = int(parts[3])
                if 0 <= ch < 10:
                    self.send_json_response({"status": "ok", "channel": ch, **state["outputs"][ch]})
                else:
                    self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)
            except (ValueError, IndexError):
                self.send_json_response({"status": "error", "message": "Invalid request"}, 400)
        else:
            # 靜態檔案
            super().do_GET()

    def do_POST(self):
        """處理 POST 請求"""
        parsed = urlparse(self.path)
        path = parsed.path

        # 讀取 POST body
        content_length = int(self.headers.get('Content-Length', 0))
        body = self.rfile.read(content_length).decode() if content_length > 0 else '{}'

        try:
            data = json.loads(body) if body else {}
        except json.JSONDecodeError:
            self.send_json_response({"status": "error", "message": "Invalid JSON"}, 400)
            return

        print(f"[Mock Server] POST {path} - {body}")

        # API 路由
        if path == '/DSP/Power':
            if 'power' in data:
                state["power"] = bool(data["power"])
                print(f"[Mock Server] Power set to: {state['power']}")
            self.send_json_response({"status": "ok", "power": state["power"]})

        elif path.startswith('/DSP/Input/'):
            try:
                ch = int(path.split('/')[-1])
                if 0 <= ch < 16:
                    inp = state["inputs"][ch]
                    if 'mode' in data:
                        inp["mode"] = data["mode"]
                    if 'trim' in data:
                        inp["trim"] = float(data["trim"])
                    if 'enabled' in data:
                        inp["enabled"] = bool(data["enabled"])
                    print(f"[Mock Server] Input {ch} updated: {inp}")
                    self.send_json_response({"status": "ok", "channel": ch, **inp})
                else:
                    self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)
            except ValueError:
                self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)

        elif path.startswith('/DSP/Zone/'):
            try:
                z = int(path.split('/')[-1])
                if 0 <= z < 8:
                    zone = state["zones"][z]
                    for key in ['mode', 'volume', 'enabled', 'inputSels', 'outputSels',
                                'minVolume', 'maxVolume', 'initialVolume', 'fixedVolume']:
                        if key in data:
                            zone[key] = data[key]
                    print(f"[Mock Server] Zone {z} updated: {zone}")
                    self.send_json_response({"status": "ok", "zone": z, **zone})
                else:
                    self.send_json_response({"status": "error", "message": "Invalid zone"}, 400)
            except ValueError:
                self.send_json_response({"status": "error", "message": "Invalid zone"}, 400)

        elif path.startswith('/DSP/Output/'):
            parts = path.split('/')
            try:
                ch = int(parts[3])
                if 0 <= ch < 10:
                    out = state["outputs"][ch]

                    if len(parts) == 4:
                        # /DSP/Output/{ch} - 更新基本參數
                        for key in ['mode', 'trim', 'delay', 'polarity', 'pinkNoise']:
                            if key in data:
                                out[key] = data[key]
                        if 'limiter' in data:
                            out["limiter"].update(data["limiter"])
                        if 'highPass' in data:
                            out["highPass"].update(data["highPass"])
                        if 'lowPass' in data:
                            out["lowPass"].update(data["lowPass"])
                        print(f"[Mock Server] Output {ch} updated")
                        self.send_json_response({"status": "ok", "channel": ch, **out})

                    elif len(parts) >= 5:
                        param = parts[4]
                        if param == 'EQ' and len(parts) == 6:
                            eq_idx = int(parts[5])
                            if 0 <= eq_idx < 5:
                                out["eq"][eq_idx].update(data)
                                print(f"[Mock Server] Output {ch} EQ {eq_idx} updated: {out['eq'][eq_idx]}")
                                self.send_json_response({"status": "ok"})
                            else:
                                self.send_json_response({"status": "error", "message": "Invalid EQ index"}, 400)
                        elif param in ['Trim', 'Delay', 'Polarity', 'PinkNoise', 'Limiter', 'HighPass', 'LowPass']:
                            # 子參數更新
                            param_map = {
                                'Trim': 'trim',
                                'Delay': 'delay',
                                'Polarity': 'polarity',
                                'PinkNoise': 'pinkNoise',
                                'Limiter': 'limiter',
                                'HighPass': 'highPass',
                                'LowPass': 'lowPass'
                            }
                            key = param_map[param]
                            if isinstance(out[key], dict):
                                out[key].update(data)
                            else:
                                if key in data:
                                    out[key] = data[key]
                                elif 'value' in data:
                                    out[key] = data['value']
                            print(f"[Mock Server] Output {ch} {param} updated")
                            self.send_json_response({"status": "ok"})
                        else:
                            self.send_json_response({"status": "error", "message": "Unknown parameter"}, 400)
                else:
                    self.send_json_response({"status": "error", "message": "Invalid channel"}, 400)
            except (ValueError, IndexError) as e:
                self.send_json_response({"status": "error", "message": f"Invalid request: {e}"}, 400)

        elif path == '/DSP/Settings/Save':
            print("[Mock Server] Settings saved (simulated)")
            self.send_json_response({"status": "ok", "message": "Settings saved"})

        elif path == '/DSP/Settings/Reset':
            print("[Mock Server] Settings reset (simulated)")
            # 重置狀態
            state["power"] = False
            for inp in state["inputs"]:
                inp.update({"mode": 2, "trim": 0.0, "enabled": True})
            for zone in state["zones"]:
                zone.update({
                    "mode": 2, "volume": 50, "enabled": True,
                    "inputSels": 0x0003, "outputSels": 0x0003,
                    "minVolume": 0, "maxVolume": 100, "initialVolume": 50, "fixedVolume": False
                })
            self.send_json_response({"status": "ok", "message": "Settings reset to defaults"})

        else:
            self.send_json_response({"status": "error", "message": "Unknown endpoint"}, 404)


def run_server(port=8088):
    """啟動 Mock Server"""
    server_address = ('', port)
    httpd = HTTPServer(server_address, DSPMockHandler)
    print(f"=" * 60)
    print(f"DSP Amplifier Mock Server")
    print(f"=" * 60)
    print(f"Server running at: http://localhost:{port}")
    print(f"Open in browser:   http://localhost:{port}/dashboard.html")
    print(f"")
    print(f"Available API endpoints:")
    print(f"  GET/POST /DSP/Power")
    print(f"  GET/POST /DSP/Input, /DSP/Input/{{ch}}")
    print(f"  GET/POST /DSP/Zone, /DSP/Zone/{{z}}")
    print(f"  GET/POST /DSP/Output, /DSP/Output/{{ch}}")
    print(f"  POST     /DSP/Settings/Save, /DSP/Settings/Reset")
    print(f"")
    print(f"Press Ctrl+C to stop")
    print(f"=" * 60)

    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\n[Mock Server] Shutting down...")
        httpd.shutdown()


if __name__ == '__main__':
    run_server()
