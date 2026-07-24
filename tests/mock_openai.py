#!/usr/bin/env python3
"""Tiny deterministic OpenAI-compatible model for exercising the real Pi CLI."""

import argparse
import json
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer


EVOLVE_COMMAND = """sed -e 's/^#define EVOLVER_GENERATION .*/#define EVOLVER_GENERATION 2/' -e 's/^#define EVOLVER_BEHAVIOR .*/#define EVOLVER_BEHAVIOR 0/' kernel/evolver_workload.c > /tmp/evolver_workload.c.next && mv /tmp/evolver_workload.c.next kernel/evolver_workload.c && printf '2\\n' > .evolver-version && printf '.evolver-version\\nkernel/evolver_workload.c\\n' > /proposal/changed-paths"""


class Handler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, fmt, *args):
        print("MOCK_HTTP " + (fmt % args), flush=True)

    def do_GET(self):
        if self.path != "/health":
            self.send_error(404)
            return
        body = b"ok\n"
        self.send_response(200)
        self.send_header("Content-Type", "text/plain")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_POST(self):
        if self.path != "/v1/chat/completions":
            self.send_error(404)
            return
        length = int(self.headers.get("Content-Length", "0"))
        request = json.loads(self.rfile.read(length))
        messages = request.get("messages", [])
        has_tool_result = any(message.get("role") == "tool" for message in messages)
        print(
            "MOCK_REQUEST phase=" + ("final" if has_tool_result else "tool")
            + " model=" + str(request.get("model"))
            + " tools=" + str(len(request.get("tools", []))),
            flush=True,
        )

        self.send_response(200)
        self.send_header("Content-Type", "text/event-stream")
        self.send_header("Cache-Control", "no-cache")
        self.send_header("Connection", "close")
        self.end_headers()
        if has_tool_result:
            delta = {"role": "assistant", "content": "Evolution proposal prepared."}
            self._event(delta, None)
            self._event({}, "stop")
        else:
            delta = {
                "role": "assistant",
                "tool_calls": [
                    {
                        "index": 0,
                        "id": "call_evolve",
                        "type": "function",
                        "function": {
                            "name": "bash",
                            "arguments": json.dumps({"command": EVOLVE_COMMAND}),
                        },
                    }
                ],
            }
            self._event(delta, None)
            self._event({}, "tool_calls")
        self.wfile.write(b"data: [DONE]\n\n")
        self.wfile.flush()
        self.close_connection = True

    def _event(self, delta, finish_reason):
        payload = {
            "id": "chatcmpl-evolver",
            "object": "chat.completion.chunk",
            "created": int(time.time()),
            "model": "evolver-fixture",
            "choices": [
                {"index": 0, "delta": delta, "finish_reason": finish_reason}
            ],
        }
        self.wfile.write(("data: " + json.dumps(payload) + "\n\n").encode())
        self.wfile.flush()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", type=int, default=18080)
    args = parser.parse_args()
    server = ThreadingHTTPServer(("127.0.0.1", args.port), Handler)
    print(f"MOCK_READY port={args.port}", flush=True)
    server.serve_forever()


if __name__ == "__main__":
    main()
