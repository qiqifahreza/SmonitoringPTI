@echo off
REM ESP32 System Monitoring - Start Script (Windows)

echo ======================================
echo   ESP32 System Monitoring
echo   Starting application...
echo ======================================
echo.

REM Start Backend
echo Starting Backend Server...
cd backend
if not exist venv (
    python -m venv venv
)
call venv\Scripts\activate.bat
pip install -r requirements.txt >nul 2>&1
start "Flask Backend Server" python app.py
echo.
echo [✓] Backend started
echo     URL: http://localhost:5000
timeout /t 2 /nobreak

REM Start Frontend
cd ..
cd frontend
echo.
echo Starting Frontend Server...
start "Python Frontend Server" python -m http.server 8000
echo [✓] Frontend started
echo     URL: http://localhost:8000
timeout /t 2 /nobreak

echo.
echo ======================================
echo   [✓] All servers running!
echo ======================================
echo.
echo [📝] Open your browser:
echo      http://localhost:8000
echo.
echo [📚] For documentation, see:
echo      - QUICK_START.md (5-minute guide)
echo      - README.md (full documentation)
echo      - INDEX.md (navigation guide)
echo.
echo [🛑] To stop:
echo      Close the command windows or press Ctrl+C
echo.
pause
