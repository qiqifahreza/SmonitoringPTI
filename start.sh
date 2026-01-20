#!/bin/bash
# ESP32 System Monitoring - Start Script (Linux/Mac)
# For Windows, use PowerShell version below

echo "======================================"
echo "  ESP32 System Monitoring"
echo "  Starting application..."
echo "======================================"
echo ""

# Start Backend
echo "Starting Backend Server..."
cd backend
python -m venv venv
source venv/bin/activate
pip install -r requirements.txt
python app.py &
BACKEND_PID=$!
echo "✓ Backend started (PID: $BACKEND_PID)"
echo "  URL: http://localhost:5000"
sleep 2

# Start Frontend
echo ""
echo "Starting Frontend Server..."
cd ../frontend
python -m http.server 8000 &
FRONTEND_PID=$!
echo "✓ Frontend started (PID: $FRONTEND_PID)"
echo "  URL: http://localhost:8000"
sleep 2

echo ""
echo "======================================"
echo "  ✓ All servers running!"
echo "======================================"
echo ""
echo "📝 Open your browser:"
echo "   http://localhost:8000"
echo ""
echo "🛑 To stop servers:"
echo "   kill $BACKEND_PID"
echo "   kill $FRONTEND_PID"
echo ""
echo "📚 For documentation, see:"
echo "   - QUICK_START.md (5-minute guide)"
echo "   - README.md (full documentation)"
echo "   - INDEX.md (navigation guide)"
echo ""
