# ✅ Setup Checklist - ESP32 System Monitoring

## 🎯 Pre-Setup Requirements

- [ ] Python 3.8+ installed (`python --version`)
- [ ] USB cable untuk ESP32 (Micro-USB atau USB-C)
- [ ] WiFi access point tersedia
- [ ] Windows/Mac/Linux computer
- [ ] Text editor atau IDE (VS Code recommended)
- [ ] Arduino IDE installed (untuk ESP32 upload)

---

## 📋 Step 1: Backend Setup (5 minutes)

### 1.1 Navigate to backend folder
```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\backend
```
- [ ] Folder exists
- [ ] `app.py` file present
- [ ] `requirements.txt` file present

### 1.2 Create virtual environment
```powershell
python -m venv venv
```
- [ ] `venv` folder created
- [ ] No errors during creation

### 1.3 Activate virtual environment
```powershell
.\venv\Scripts\Activate
```
- [ ] Prompt shows `(venv)` prefix
- [ ] Example: `(venv) C:\path\to\backend>`

### 1.4 Install dependencies
```powershell
pip install -r requirements.txt
```
- [ ] Flask installed successfully
- [ ] Flask-CORS installed successfully
- [ ] No error messages

### 1.5 Run backend server
```powershell
python app.py
```
- [ ] Output shows: `Running on http://0.0.0.0:5000`
- [ ] No error messages
- [ ] Server is running without crashes

### 1.6 Test backend health
Open browser and visit: `http://localhost:5000/api/health`
- [ ] Returns JSON response
- [ ] Shows status: "success"
- [ ] Shows timestamp

**Status: ✓ Backend Ready**

---

## 📋 Step 2: Frontend Setup (3 minutes)

### 2.1 Open new terminal/PowerShell window

**Keep backend running in Terminal 1**

### 2.2 Navigate to frontend folder
```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\frontend
```
- [ ] Folder exists
- [ ] `index.html` file present
- [ ] `style.css` file present
- [ ] `script.js` file present

### 2.3 Start HTTP server
```powershell
python -m http.server 8000
```
- [ ] Output shows: `Serving HTTP on 0.0.0.0 port 8000`
- [ ] No error messages
- [ ] Server is running

### 2.4 Test frontend connection
Open browser and visit: `http://localhost:8000`
- [ ] Page loads successfully
- [ ] Title shows "ESP32 System Monitoring"
- [ ] Page is styled (has colors, not plain HTML)
- [ ] Form inputs visible
- [ ] No JavaScript errors in console

**Status: ✓ Frontend Ready**

---

## 📋 Step 3: Basic Testing (5 minutes)

### 3.1 Test form submission
1. Input form with:
   - Device ID: `test_device_001`
   - Nama Device: `Test Device`
   - Alamat IP: `192.168.1.1`
2. Click "Hubungkan" button
- [ ] Button is clickable
- [ ] No error message appears
- [ ] "Success" message appears
- [ ] Form clears after submission

### 3.2 Test device appears
- [ ] Device card appears on page
- [ ] Shows "Test Device" as title
- [ ] Shows status badge (🟢 Terhubung)
- [ ] Shows battery percentage (85%)
- [ ] Shows power (2.5W)
- [ ] Shows ESP32 version

### 3.3 Test detail modal
1. Click "Detail" button on device card
- [ ] Modal pops up
- [ ] Shows device name in header
- [ ] Shows all device information
- [ ] Modal can be closed

### 3.4 Test disconnect
1. Click "Putus" button
2. Confirm dialog appears
- [ ] Confirm button works
- [ ] Device is removed from page
- [ ] Returns to empty state

**Status: ✓ Website Working**

---

## 📋 Step 4: ESP32 Preparation (30 minutes)

### 4.1 Arduino IDE Setup
- [ ] Arduino IDE installed
- [ ] ESP32 board support installed (Tools → Board Manager)
- [ ] ArduinoJson library installed (Sketch → Include Library)

### 4.2 Verify Arduino settings
Go to Arduino IDE → Tools and check:
- [ ] Board: ESP32 Dev Module
- [ ] Upload Speed: 921600
- [ ] CPU Frequency: 240 MHz
- [ ] Flash Size: 4MB (32Mb)

### 4.3 Prepare code
Open: `esp32_code/esp32_monitoring.ino`
- [ ] File opens without errors
- [ ] Code is visible and readable

### 4.4 Update ESP32 Code
Edit these lines in the code:

**Line 7-8: WiFi Credentials**
```cpp
const char* ssid = "YOUR_WIFI_NAME";      // ← UPDATE THIS
const char* password = "YOUR_PASSWORD";    // ← UPDATE THIS
```
- [ ] SSID updated
- [ ] Password updated
- [ ] No typos

**Line 11: Server URL**
```cpp
const char* serverUrl = "http://192.168.1.100:5000/api";  // ← UPDATE IP
```
- [ ] IP address is your computer's IP
- [ ] Port is 5000
- [ ] No typos

**To find your PC IP:**
```powershell
ipconfig
# Look for "IPv4 Address" (usually 192.168.x.x)
```
- [ ] Found your local IP address

**Line 12-13: Device Identity**
```cpp
String deviceId = "esp32_001";      // Can keep or change
String deviceName = "Rumah Saya";   // Can keep or change
```
- [ ] Device ID is unique
- [ ] Device name is descriptive (optional)

### 4.5 Connect ESP32 to Computer
- [ ] ESP32 connected via USB cable
- [ ] Computer recognizes device
- [ ] Check Device Manager for COM port
- [ ] COM port available in Arduino IDE (Tools → Port)

### 4.6 Upload Code
1. Select correct COM port: Tools → Port
2. Click Upload button (→ icon)
3. Wait for completion
- [ ] Compilation successful
- [ ] Upload starts (shows "Connecting...")
- [ ] Upload completes (shows "Upload Complete")
- [ ] No error messages

### 4.7 Verify Upload Success
1. Open Serial Monitor: Tools → Serial Monitor
2. Set baud rate to 115200
3. Reset ESP32 (press RST button)
- [ ] Serial Monitor shows output
- [ ] Sees "=== ESP32 System Monitoring ===" header
- [ ] Sees "Initializing..." message

**Status: ✓ ESP32 Code Uploaded**

---

## 📋 Step 5: ESP32 WiFi Connection (5 minutes)

### 5.1 Check WiFi Connection
In Serial Monitor, you should see:
```
Connecting to WiFi: MyWiFi
....
✓ WiFi Connected!
IP address: 192.168.1.56
```
- [ ] WiFi connected message appears
- [ ] IP address displayed
- [ ] IP is on same network as PC (192.168.x.x)

### 5.2 Troubleshoot WiFi (if needed)
If WiFi doesn't connect:
- [ ] Check SSID spelling in code
- [ ] Check password spelling in code
- [ ] Check WiFi router is on
- [ ] Try different location (signal strength)
- [ ] Check for special characters in password

**Status: ✓ ESP32 Connected to WiFi**

---

## 📋 Step 6: Connect ESP32 to Website (5 minutes)

### 6.1 Prepare device info
From Serial Monitor output:
- [ ] Note the IP address (e.g., 192.168.1.56)
- [ ] Have device ID ready (e.g., esp32_001)
- [ ] Have device name ready (e.g., Rumah Saya)

### 6.2 Fill website form
In browser, fill the connection form:
- Device ID: Use the same ID from code
- Nama Device: Use the same name from code
- Alamat IP ESP32: Enter the IP from serial monitor

### 6.3 Connect
- [ ] Click "Hubungkan" button
- [ ] Success message appears
- [ ] Device card appears on website
- [ ] Device shows "🟢 Terhubung" status

### 6.4 Verify connection
In Serial Monitor, you should see:
```
Connecting to server: http://192.168.1.100:5000/api/connect
✓ Successfully connected to server
```
- [ ] Connection message appears
- [ ] No error messages
- [ ] Device data updating

**Status: ✓ ESP32 Connected to Website**

---

## 📋 Step 7: Verify Real-time Monitoring (5 minutes)

### 7.1 Check device card
- [ ] Battery percentage displayed
- [ ] Progress bar shows battery level
- [ ] Power value displayed (e.g., 2.5W)
- [ ] ESP32 version shown
- [ ] IP address shown
- [ ] Last update timestamp shown

### 7.2 Test auto-refresh
Wait 5 seconds:
- [ ] Timestamp updates automatically
- [ ] No manual refresh needed
- [ ] Data looks current

### 7.3 Check serial monitor
In Serial Monitor, every 30 seconds you should see:
```
Updating server with data:
✓ Data updated successfully
```
- [ ] Update messages appear regularly
- [ ] No errors in serial output
- [ ] Device data persists

### 7.4 Check browser console
Press F12 in browser, go to Console:
- [ ] No red error messages
- [ ] No CORS errors
- [ ] Network requests are successful (Network tab)

**Status: ✓ Real-time Monitoring Working**

---

## 🎉 FINAL CHECKLIST

### All Systems Go?
- [ ] Backend running (http://localhost:5000/api/health works)
- [ ] Frontend running (http://localhost:8000 loads correctly)
- [ ] Website displays properly (styled, no errors)
- [ ] Can add device through form
- [ ] Device appears on website
- [ ] ESP32 connected to WiFi
- [ ] ESP32 connected to website
- [ ] Real-time data updating (every 5 seconds)
- [ ] No JavaScript errors
- [ ] No Serial Monitor errors

### Additional Features Tested?
- [ ] Device detail modal opens (click Detail)
- [ ] Device detail modal closes properly
- [ ] Can disconnect device (click Putus)
- [ ] Multiple devices can be added
- [ ] Each device shows independent data

### Documentation Available?
- [ ] README.md present and readable
- [ ] QUICK_START.md available
- [ ] TROUBLESHOOTING.md available for reference
- [ ] API documentation available
- [ ] Configuration guide available

---

## ✨ SUCCESS!

### You Have Completed:
✅ Backend API setup
✅ Frontend website setup
✅ ESP32 firmware upload
✅ WiFi configuration
✅ Server integration
✅ Real-time monitoring

### Your System Includes:
✅ Working website interface
✅ REST API backend
✅ ESP32 sensor reading
✅ Multiple device support
✅ Auto-refresh dashboard
✅ Complete documentation

---

## 📚 Next Steps

### Continue Learning:
1. Read [README.md](README.md) for detailed explanations
2. Read [PROJECT_STRUCTURE.md](PROJECT_STRUCTURE.md) for architecture
3. Read [TROUBLESHOOTING.md](TROUBLESHOOTING.md) for common issues
4. Explore code in `backend/app.py`, `frontend/script.js`

### Enhancements:
- [ ] Add more sensors
- [ ] Customize website theme
- [ ] Add database for historical data
- [ ] Implement authentication
- [ ] Deploy to cloud (Heroku, AWS)

### Troubleshooting:
- [ ] Check [TROUBLESHOOTING.md](TROUBLESHOOTING.md) if any issues
- [ ] Review [CONFIGURATION.md](CONFIGURATION.md) for config options
- [ ] Check [esp32_code/README_ESP32.md](esp32_code/README_ESP32.md) for hardware help

---

## 🎓 Learning Resources

Inside project folder:
- `README.md` - Complete documentation
- `QUICK_START.md` - 5-minute guide
- `CONFIGURATION.md` - Config reference
- `PROJECT_STRUCTURE.md` - Architecture guide
- `TROUBLESHOOTING.md` - Problem solving
- `INDEX.md` - Navigation guide
- `esp32_code/README_ESP32.md` - Hardware guide

---

**Checklist Version:** 1.0
**Last Updated:** January 17, 2026
**Status:** ✅ Ready to Use

---

## 💡 Remember:

1. **Keep backend running** in one terminal
2. **Keep frontend running** in another terminal
3. **Keep ESP32 plugged in** while testing
4. **Check browser console (F12)** for errors
5. **Check Serial Monitor** for ESP32 debug output

---

**Congratulations! 🎉 You're all set!**

Visit: **http://localhost:8000** to start monitoring your ESP32!
