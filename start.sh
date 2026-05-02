#!/bin/bash
cd "$(dirname "$0")"

echo "Starting backend (port 8080)..."
cd backend && python3 server.py &
BACKEND_PID=$!
cd ..

echo "Starting frontend (port 5173)..."
cd frontend && npm run dev &
FRONTEND_PID=$!
cd ..

echo ""
echo "  Backend  → http://localhost:8080/api/health"
echo "  Frontend → http://localhost:5173"
echo ""
echo "Press Ctrl+C to stop both"
trap "kill $BACKEND_PID $FRONTEND_PID 2>/dev/null" EXIT
wait
