# 🔧 Troubleshooting Guide - ESP32 System Monitoring

## Quick Reference

| Symptom | Likely Cause | Solution |
|---------|-------------|----------|
| Port 5000 already in use | Another app using port | Kill process or change port |
| "Cannot connect to server" | Backend not running | Start Flask server |
| "CORS error" | Flask-CORS not installed | `pip install flask-cors` |
| "Device doesn't appear" | API connection issue | Check browser console (F12) |
| "ESP32 won't connect WiFi" | Wrong credentials | Verify SSID/password in code |
| "Sensor not working" | Pin configuration wrong | Check wiring & pin numbers |

---

## 🔴 Backend Issues

### Problem 1: Port 5000 Already in Use

**Error Message:**
```
OSError: [Errno 10048] Only one usage of each socket address
```

**Diagnosis:**
```powershell
netstat -ano | findstr :5000
```

**Solutions:**

**Option A: Kill the process**
```powershell
# Find PID (say it's 1234)
taskkill /PID 1234 /F
```

**Option B: Change port**
```python
# In backend/app.py, last line:
app.run(debug=True, host='0.0.0.0', port=5001)  # Changed from 5000

# Then update frontend/script.js:
const API_URL = 'http://localhost:5001/api';
```

**Option C: Restart computer**
```powershell
shutdown /r /t 0
```

---

### Problem 2: ModuleNotFoundError: No module named 'flask'

**Error:**
```
ModuleNotFoundError: No module named 'flask'
```

**Cause:** Dependencies not installed

**Solution:**
```powershell
cd backend
pip install -r requirements.txt

# Or install manually:
pip install flask==2.3.3
pip install flask-cors==4.0.0
```

**Verify:**
```powershell
pip list | grep flask
```

---

### Problem 3: CORS Error in Browser

**Error in Console:**
```
Access to XMLHttpRequest at 'http://localhost:5000/api/...' 
from origin 'http://localhost:8000' has been blocked by CORS policy
```

**Cause:** Flask-CORS not working

**Solutions:**

**Check if installed:**
```powershell
pip list | grep cors
```

**Reinstall:**
```powershell
pip uninstall flask-cors
pip install flask-cors==4.0.0
```

**Restart server:**
```powershell
# Stop server (Ctrl+C) then restart
python app.py
```

---

### Problem 4: Server Crashes on Startup

**Error:**
```
FileNotFoundError: [Errno 2] No such file or directory: 'app.py'
```

**Cause:** Wrong directory

**Solution:**
```powershell
# Make sure you're in backend folder
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\backend

# Check file exists:
ls  # or dir

# Run server:
python app.py
```

---

### Problem 5: API Returns 404 Error

**Error:**
```
404 Not Found - The requested URL /api/devices was not found on this server
```

**Cause:** Wrong API URL in frontend

**Solution:**
1. Check backend is running: `http://localhost:5000`
2. Check endpoint exists: `http://localhost:5000/api/health`
3. Update frontend/script.js:
   ```javascript
   const API_URL = 'http://localhost:5000/api';  // Make sure this is correct
   ```
4. Hard refresh browser: `Ctrl+Shift+R`

---

## 🌐 Frontend Issues

### Problem 1: Page Shows Blank or Errors

**Check Browser Console (F12):**

1. Open browser → F12 → Console tab
2. Look for red error messages
3. Check Network tab for failed requests

**Common JS Errors:**

**Error: "Cannot read property of undefined"**
```javascript
// In script.js, add debug:
console.log('devices:', devices);
console.log('API_URL:', API_URL);
```

**Fix: Check if refreshDevices() is being called**
```javascript
// In DOMContentLoaded event:
document.addEventListener('DOMContentLoaded', () => {
    console.log('Page loaded');  // Add this debug
    refreshDevices();
});
```

---

### Problem 2: Device Form Not Working

**Issue:** Clicking "Hubungkan" button does nothing

**Debug Steps:**
1. Open browser console (F12)
2. Click the button
3. Check for errors in console
4. Verify API_URL is correct

**Common Causes:**

**Cause 1: API_URL wrong**
```javascript
// Check in script.js line 1:
const API_URL = 'http://localhost:5000/api';  // Should match backend
```

**Cause 2: Backend not running**
```javascript
// Test in console:
fetch('http://localhost:5000/api/health')
    .then(r => r.json())
    .then(d => console.log(d))
    .catch(e => console.error(e))
```

**Cause 3: Form validation failing**
```javascript
// Check browser console when clicking button
// Should see: "Semua field harus diisi!" if fields are empty
```

---

### Problem 3: Device Card Not Appearing

**Issue:** After connecting device, card doesn't show

**Debug:**
```javascript
// In browser console:
fetch('http://localhost:5000/api/devices')
    .then(r => r.json())
    .then(d => console.log(d))
```

**If no devices returned:**
- Backend crashed?
- Database reset?
- Connection failed?

**Checklist:**
- [ ] Backend is running
- [ ] Device ID is not empty
- [ ] Check browser console for fetch errors
- [ ] Check Network tab (F12 → Network) for API response

---

### Problem 4: Auto-Refresh Not Working

**Issue:** Data not updating every 5 seconds

**Check if refresh is enabled:**
```javascript
// In console:
console.log('refreshInterval:', refreshInterval);

// Should not be null if auto-refresh is active
```

**Fix:**
```javascript
// Make sure startAutoRefresh() is called in DOMContentLoaded
document.addEventListener('DOMContentLoaded', () => {
    console.log('System Monitoring Dashboard loaded');
    refreshDevices();
    startAutoRefresh();  // Make sure this is here!
    
    // ... rest of code
});
```

---

### Problem 5: CSS Not Loading (Unstyled Page)

**Issue:** Page looks plain without colors

**Cause:** CSS file not found

**Solution:**
1. Check file exists: `frontend/style.css`
2. Check filename in `index.html`:
   ```html
   <link rel="stylesheet" href="style.css">  <!-- Make sure this line exists -->
   ```
3. Hard refresh: `Ctrl+Shift+R`
4. Check Network tab (F12) for 404 on style.css

---

## 🔌 ESP32 Issues

### Problem 1: Cannot Upload Code to ESP32

**Error:**
```
Failed uploading: uploading error: exit status 2
```

**Solutions:**

**Solution 1: Check USB Driver**
1. Device Manager → Ports (COM & LPT)
2. Look for "USB-SERIAL CH340 (COMx)"
3. If missing, install: https://github.com/nodemcu/CH340
4. Restart Arduino IDE

**Solution 2: Check COM Port**
```
Arduino IDE → Tools → Port → Select correct COM port
```

**Solution 3: Reset ESP32 During Upload**
1. Click Upload
2. When it says "Connecting...", press ESP32 BOOT button
3. Hold until upload starts

**Solution 4: Change Upload Speed**
```
Tools → Upload Speed → 115200 (slower speed)
```

---

### Problem 2: ESP32 Won't Connect to WiFi

**Serial Monitor Output:**
```
Connecting to WiFi: MyWiFi
......................
✗ Failed to connect to WiFi
```

**Debugging:**
1. Check serial monitor output
2. Verify credentials in code

**Checklist:**
- [ ] SSID is correct (case-sensitive)
- [ ] Password is correct (case-sensitive)
- [ ] WiFi router is powered on
- [ ] ESP32 is within WiFi range
- [ ] No special characters in SSID/password

**Fix:**
```cpp
// In esp32_monitoring.ino, update:
const char* ssid = "MY_WIFI_SSID";      // Check spelling
const char* password = "MY_PASSWORD";    // Check spelling

// Re-upload code
```

---

### Problem 3: Cannot Connect to Server

**Serial Monitor:**
```
Connecting to server: http://192.168.1.X:5000/api/connect
✗ Failed to connect to server. Response code: 0
```

**Check Connectivity:**
```powershell
# From Windows, ping ESP32:
ping 192.168.1.56  (check IP from serial monitor)

# If ping fails:
# - ESP32 WiFi not connected
# - Different WiFi network
# - Firewall blocking
```

**Check Server:**
```powershell
# From Windows, test backend:
curl http://192.168.1.100:5000/api/health

# Should return JSON response
```

**Solutions:**

**Solution 1: Verify IP Address**
```cpp
// In serial monitor, type: status
// Check "IP Address" and "Server URL"

// Make sure they're on same network:
// ESP32 IP: 192.168.1.56
// PC IP: 192.168.1.100
// Same subnet (192.168.1.x) ✓
```

**Solution 2: Check Firewall**
```powershell
# Allow Flask through Windows Firewall
# Windows Security → Firewall → Allow app through firewall
# Add Python.exe
```

**Solution 3: Disable Firewall (Development Only)**
```powershell
# Run as Administrator:
netsh advfirewall set allprofiles state off

# Re-enable:
netsh advfirewall set allprofiles state on
```

---

### Problem 4: ADC Sensor Reading Wrong

**Issue:** Battery percentage always wrong

**Debug:**
```cpp
// Add to setup() or loop():
void serialDebugADC() {
    int rawBattery = analogRead(ADC_BATTERY);
    float volt = (rawBattery / 4095.0) * 3.3 * 2.0;
    
    Serial.print("RAW: ");
    Serial.print(rawBattery);
    Serial.print(" → VOLT: ");
    Serial.println(volt);
}

// Call this in loop:
serialDebugADC();
```

**Calibration:**
```cpp
// If readings off, adjust in readSensors():
// Line 146-149: Change multiplier
// From: (rawBattery / 4095.0) * 3.3 * 2.0
// Try: (rawBattery / 4095.0) * 3.3 * 2.1 or 1.9

// Or adjust offset:
batteryPercentage = ((voltageBattery - 2.6) / (3.3 - 2.6)) * 100.0 + offset;
```

---

### Problem 5: Memory Issues / Crashes

**Symptoms:**
- ESP32 restarts frequently
- Serial monitor shows garbled text
- Cannot upload code

**Solutions:**

**Solution 1: Check Memory**
```cpp
// In setup(), add:
Serial.print("Free heap: ");
Serial.println(ESP.getFreeHeap());

// Should be > 100000 bytes (100KB)
```

**Solution 2: Optimize Code**
```cpp
// Use PROGMEM for strings:
const char* text = "Hello";  // Uses RAM
const char* text PROGMEM = "Hello";  // Uses Flash

// Reduce buffer sizes:
StaticJsonDocument<256> doc;  // Adjust size
```

**Solution 3: Check for Memory Leaks**
```cpp
// Avoid malloc without free
// Use StaticJsonDocument instead of DynamicJsonDocument

// Check for infinite loops or large arrays
```

---

## 🔗 Network & Connectivity

### Problem 1: Different Networks

**Issue:** ESP32 can ping but API calls fail

**Diagnosis:**
```powershell
# ESP32 network:
ipconfig /all  # On PC

# ESP32:
Serial Monitor → type "status"
```

**Fix:** Connect to same WiFi

---

### Problem 2: Firewall Blocking

**Check Windows Firewall:**
```powershell
# Open Windows Defender Firewall
# Click "Allow an app through firewall"
# Find Python, allow it

# Or disable for testing:
netsh advfirewall set allprofiles state off
```

---

### Problem 3: Network IP Changed

**Issue:** Working yesterday, not working today

**Cause:** Router assigned different IP

**Fix:**
1. Check new IP: `ipconfig` on Windows
2. Check ESP32 IP: Serial monitor → "status"
3. Update code if needed
4. Use static IP (optional)

---

## 📊 Diagnostic Commands

### Windows PowerShell:

```powershell
# Check Python installation
python --version

# List active ports
netstat -ano

# Find specific port
netstat -ano | findstr :5000

# Kill process by PID
taskkill /PID 1234 /F

# Get local IP
ipconfig

# Test network connection
ping 192.168.1.100

# Test port connectivity
Test-NetConnection localhost -Port 5000
```

### Browser Console (F12):

```javascript
// Test backend health
fetch('http://localhost:5000/api/health')
  .then(r => r.json())
  .then(d => console.log(d))
  .catch(e => console.error(e))

// Check API URL
console.log('API_URL:', API_URL)

// List devices
console.log('Devices:', devices)

// Test specific device
fetch(`http://localhost:5000/api/device/esp32_001`)
  .then(r => r.json())
  .then(d => console.log(d))
```

### Arduino Serial Commands:

```
help            → Show commands
status          → Show device status
info            → Show chip info
connect         → Connect to server
disconnect      → Disconnect
setname:NewName → Change device name
```

---

## ✅ Verification Checklist

Before considering "working":

- [ ] Backend running: `http://localhost:5000/api/health` returns JSON
- [ ] Frontend loading: `http://localhost:8000` shows styled page
- [ ] Device form accepting input
- [ ] Device appears on page after connecting
- [ ] Device shows correct data (battery, power, etc)
- [ ] Auto-refresh working (data updates every 5 seconds)
- [ ] Can disconnect device
- [ ] ESP32 serial monitor shows no errors
- [ ] Network connectivity between PC and ESP32

---

## 🆘 Still Having Issues?

### Step-by-step Debugging:

1. **Isolate the problem:**
   - Backend only? Frontend only? ESP32 only?
   - Network issue? Code issue? Hardware issue?

2. **Check logs:**
   - Backend: Terminal output
   - Frontend: Browser console (F12)
   - ESP32: Serial monitor

3. **Simplify:**
   - Test backend alone (without frontend)
   - Test with hardcoded values
   - Test with different device IDs

4. **Search online:**
   - Error message on Google
   - GitHub issues
   - Arduino forums

5. **Ask for help:**
   - Include error message
   - Include code snippet
   - Include serial output
   - Include network info

---

**Last Updated:** January 17, 2026
**Created for:** ESP32 System Monitoring v1.0.0
