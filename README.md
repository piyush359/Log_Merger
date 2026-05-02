# Log Merger & Compression — Full Stack

React frontend + Python Flask API + C++17 backend.

## Project structure

```
log_merger_full/
├── backend/
│   ├── src/              ← C++ source files
│   ├── CMakeLists.txt    ← C++ build config
│   └── server.py         ← Flask REST API (bridges React ↔ C++ binary)
├── frontend/
│   ├── src/
│   │   ├── App.jsx
│   │   └── components/
│   │       ├── FileUpload.jsx
│   │       ├── MergeReport.jsx
│   │       ├── HuffmanReport.jsx
│   │       ├── MergeTree.jsx
│   │       └── SavingsChart.jsx
│   ├── package.json
│   └── vite.config.js
├── start.sh              ← Start both servers (Linux/macOS)
├── start_backend.bat     ← Start backend (Windows)
└── start_frontend.bat    ← Start frontend (Windows)
```

## Setup & run (Windows)

### Step 1 — Build the C++ binary

Open **Developer Command Prompt for VS** (or MSYS2 MinGW):

```cmd
cd backend
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### Step 2 — Install Python deps

```cmd
cd backend
pip install flask flask-cors
```

### Step 3 — Start the backend

```cmd
start_backend.bat
```
Or: `cd backend && python server.py`

Runs on **http://localhost:8080**

### Step 4 — Install and start the frontend

Open a **second terminal**:

```cmd
cd frontend
npm install
```
Then double-click **start_frontend.bat** or:
```cmd
npm run dev
```

Runs on **http://localhost:5173**

### Step 5 — Open the app

Go to **http://localhost:5173** in your browser.
Drop in 2+ `.log` files and click Analyze.

## API endpoints

| Method | URL | Description |
|--------|-----|-------------|
| GET | /api/health | Check server + binary status |
| POST | /api/analyze | Upload files, get JSON results |

### POST /api/analyze

Send as `multipart/form-data` with key `files` (multiple files).

Returns JSON:
```json
{
  "files": [{ "name": "a.log", "size": 359 }],
  "merge": {
    "naive_cost": 2997,
    "optimal_cost": 2490,
    "saved": 507,
    "saved_pct": 16.9,
    "tree": { "label": "...", "cost": 2490, "left": {...}, "right": {...} },
    "steps": [{ "a": "a.log", "a_cost": 195, "b": "b.log", "b_cost": 343, "merged_cost": 538 }]
  },
  "huffman": {
    "original_bits": 9960,
    "huffman_bits": 6535,
    "saved_bits": 3425,
    "saved_pct": 34.4,
    "codes": [{ "symbol": 32, "display": " ", "code": "101", "bits": 3 }]
  }
}
```
