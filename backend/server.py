#!/usr/bin/env python3
"""
Flask REST API — bridges the React frontend to the C++ log_merger binary.
Accepts multipart file uploads, runs the binary, returns JSON results.
"""
import os
import json
import subprocess
import tempfile
import shutil
from pathlib import Path
from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app)  # Allow React dev server (port 5173) to call us

# Path to the compiled C++ binary (relative to this script)
BINARY = Path(__file__).parent / "build" / "log_merger"
if not BINARY.exists():
    # Windows fallback
    BINARY = Path(__file__).parent / "build" / "Release" / "log_merger.exe"


@app.route("/api/health", methods=["GET"])
def health():
    return jsonify({
        "status": "ok",
        "binary_found": BINARY.exists(),
        "binary_path": str(BINARY)
    })


@app.route("/api/analyze", methods=["POST"])
def analyze():
    # ── Validate ──────────────────────────────────────────────────────────────
    if "files" not in request.files:
        return jsonify({"error": "No files uploaded"}), 400

    uploaded = request.files.getlist("files")
    if len(uploaded) < 2:
        return jsonify({"error": "Need at least 2 log files"}), 400

    if not BINARY.exists():
        return jsonify({
            "error": f"C++ binary not found at {BINARY}. Build it first."
        }), 500

    # ── Save uploads to a temp dir ────────────────────────────────────────────
    tmp = tempfile.mkdtemp(prefix="log_merger_")
    try:
        saved_paths = []
        for f in uploaded:
            safe_name = Path(f.filename).name or f"file_{len(saved_paths)}.log"
            dest = os.path.join(tmp, safe_name)
            f.save(dest)
            saved_paths.append(dest)

        merged_out = os.path.join(tmp, "merged.log")

        # ── Run C++ binary ─────────────────────────────────────────────────
        cmd = [str(BINARY)] + saved_paths + ["-o", merged_out, "--json"]
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=30
        )

        if result.returncode != 0:
            return jsonify({
                "error": result.stderr or "Binary exited with error"
            }), 500

        # ── Parse and return JSON ──────────────────────────────────────────
        data = json.loads(result.stdout)
        return jsonify(data)

    except subprocess.TimeoutExpired:
        return jsonify({"error": "Processing timed out (>30s)"}), 500
    except json.JSONDecodeError as e:
        return jsonify({"error": f"Invalid JSON from binary: {e}"}), 500
    except Exception as e:
        return jsonify({"error": str(e)}), 500
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    print("  Log Merger API server")
    print(f"  Binary: {BINARY} ({'found' if BINARY.exists() else 'NOT FOUND'})")
    print("  Listening on http://localhost:8080\n")
    app.run(host="0.0.0.0", port=8080, debug=True)
