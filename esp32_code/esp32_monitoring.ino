#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>

// ======================== KONFIGURASI WiFi ========================
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// ======================== KONFIGURASI SERVER ========================
const char* serverUrl = "http://192.168.1.X:5000/api"; // Ganti dengan IP PC Anda
String deviceId = "esp32_001";
String deviceName = "Rumah Saya";

// ======================== KONFIGURASI PIN SENSOR ========================
const int ADC_BATTERY = 35;  // Pin untuk membaca baterai (ADC1_CH7)
const int ADC_POWER = 34;    // Pin untuk membaca power (ADC1_CH6)

// ======================== VARIABEL GLOBAL ========================
Preferences preferences;
float batteryPercentage = 85.0;
float averagePower = 2.5;
String esp32Version = "IDF v4.4.3";
unsigned long lastUpdateTime = 0;
const unsigned long UPDATE_INTERVAL = 30000; // Update setiap 30 detik

// ======================== SETUP ========================
void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n=== ESP32 System Monitoring ===");
    Serial.println("Initializing...");
    
    // Inisialisasi Preferences (storage internal)
    preferences.begin("monitoring", false);
    
    // Baca configuration dari storage jika ada
    String savedDeviceId = preferences.getString("deviceId", deviceId);
    String savedDeviceName = preferences.getString("deviceName", deviceName);
    
    if (savedDeviceId.length() > 0) {
        deviceId = savedDeviceId;
    }
    if (savedDeviceName.length() > 0) {
        deviceName = savedDeviceName;
    }
    
    // Setup ADC
    analogSetAttenuation(ADC_11db_ATTENUATION);
    analogReadResolution(12);
    
    // Connect WiFi
    connectToWiFi();
}

// ======================== MAIN LOOP ========================
void loop() {
    // Check WiFi connection
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi disconnected, reconnecting...");
        connectToWiFi();
    }
    
    // Update data ke server
    if (millis() - lastUpdateTime >= UPDATE_INTERVAL) {
        lastUpdateTime = millis();
        readSensors();
        updateServerData();
    }
    
    // Handle serial commands
    handleSerialCommands();
    
    delay(1000);
}

// ======================== WiFi CONNECTION ========================
void connectToWiFi() {
    Serial.println("\nConnecting to WiFi: " + String(ssid));
    WiFi.begin(ssid, password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi Connected!");
        Serial.println("IP address: " + WiFi.localIP().toString());
    } else {
        Serial.println("\n✗ Failed to connect to WiFi");
    }
}

// ======================== SENSOR READING ========================
void readSensors() {
    // Baca ADC untuk baterai
    // Formula: Vbatt = (ADC_value / 4095) * 3.3 * (R1+R2)/R2
    // Untuk voltage divider dengan R1=100k, R2=100k: multiplier = 2
    float rawBattery = analogRead(ADC_BATTERY);
    float voltageBattery = (rawBattery / 4095.0) * 3.3 * 2.0;
    
    // Asumsi baterai 3.3V = 100%, 2.6V = 0%
    batteryPercentage = ((voltageBattery - 2.6) / (3.3 - 2.6)) * 100.0;
    batteryPercentage = constrain(batteryPercentage, 0, 100);
    
    // Baca ADC untuk power
    float rawPower = analogRead(ADC_POWER);
    float voltagePower = (rawPower / 4095.0) * 3.3;
    
    // Kalkulasi power (dalam Watt)
    // Asumsi: Voltage sensor memetakan 0-3.3V ke 0-5W
    averagePower = (voltagePower / 3.3) * 5.0;
    
    Serial.println("\n--- Sensor Data ---");
    Serial.println("Battery: " + String(batteryPercentage, 1) + "%");
    Serial.println("Power: " + String(averagePower, 2) + "W");
    Serial.println("Voltage Battery: " + String(voltageBattery, 2) + "V");
}

// ======================== CONNECT TO SERVER ========================
bool connectToServer() {
    HTTPClient http;
    String url = String(serverUrl) + "/connect";
    
    Serial.println("\nConnecting to server: " + url);
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    
    // Buat JSON payload
    StaticJsonDocument<256> doc;
    doc["device_id"] = deviceId;
    doc["device_name"] = deviceName;
    doc["ip_address"] = WiFi.localIP().toString();
    
    String payload;
    serializeJson(doc, payload);
    
    Serial.println("Payload: " + payload);
    
    int httpResponseCode = http.POST(payload);
    
    if (httpResponseCode == 200) {
        Serial.println("✓ Successfully connected to server");
        String response = http.getString();
        http.end();
        return true;
    } else {
        Serial.println("✗ Failed to connect to server. Response code: " + String(httpResponseCode));
        http.end();
        return false;
    }
}

// ======================== UPDATE SERVER DATA ========================
bool updateServerData() {
    HTTPClient http;
    String url = String(serverUrl) + "/device/" + deviceId + "/update";
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    
    // Buat JSON payload
    StaticJsonDocument<256> doc;
    doc["battery_percentage"] = batteryPercentage;
    doc["average_power"] = averagePower;
    doc["esp32_version"] = esp32Version;
    
    String payload;
    serializeJson(doc, payload);
    
    Serial.println("\nUpdating server with data:");
    Serial.println("URL: " + url);
    Serial.println("Payload: " + payload);
    
    int httpResponseCode = http.POST(payload);
    
    if (httpResponseCode == 200) {
        Serial.println("✓ Data updated successfully");
        http.end();
        return true;
    } else {
        Serial.println("✗ Failed to update data. Response code: " + String(httpResponseCode));
        String errorResponse = http.getString();
        Serial.println("Error response: " + errorResponse);
        http.end();
        return false;
    }
}

// ======================== DISCONNECT FROM SERVER ========================
bool disconnectFromServer() {
    HTTPClient http;
    String url = String(serverUrl) + "/disconnect/" + deviceId;
    
    Serial.println("\nDisconnecting from server: " + url);
    
    http.begin(url);
    
    int httpResponseCode = http.POST("");
    
    if (httpResponseCode == 200) {
        Serial.println("✓ Successfully disconnected from server");
        http.end();
        return true;
    } else {
        Serial.println("✗ Failed to disconnect from server");
        http.end();
        return false;
    }
}

// ======================== HELPER FUNCTIONS ========================

// Format float dengan presisi
String formatFloat(float value, int precision) {
    String result = String(value, precision);
    return result;
}

// Dapatkan informasi chip ESP32
void printChipInfo() {
    Serial.println("\n=== ESP32 Chip Information ===");
    Serial.print("Chip Model: ");
    Serial.println(ESP.getChipModel());
    Serial.print("Chip Revision: ");
    Serial.println(ESP.getChipRevision());
    Serial.print("Free Heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");
    Serial.print("Sketch Size: ");
    Serial.print(ESP.getSketchSize());
    Serial.println(" bytes");
    Serial.print("Free Heap Available: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");
}

// ======================== BONUS: SERIAL COMMAND HANDLER ========================
void handleSerialCommands() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        
        if (command == "connect") {
            connectToServer();
        } else if (command == "disconnect") {
            disconnectFromServer();
        } else if (command == "status") {
            Serial.println("\n--- Device Status ---");
            Serial.println("Device ID: " + deviceId);
            Serial.println("Device Name: " + deviceName);
            Serial.println("WiFi Status: " + String(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected"));
            Serial.println("IP Address: " + WiFi.localIP().toString());
            Serial.println("Battery: " + String(batteryPercentage, 1) + "%");
            Serial.println("Power: " + String(averagePower, 2) + "W");
        } else if (command.startsWith("setname:")) {
            String newName = command.substring(8);
            deviceName = newName;
            preferences.putString("deviceName", deviceName);
            Serial.println("Device name changed to: " + deviceName);
        } else if (command == "info") {
            printChipInfo();
        } else if (command == "help") {
            Serial.println("\n=== Available Commands ===");
            Serial.println("connect       - Connect to server");
            Serial.println("disconnect    - Disconnect from server");
            Serial.println("status        - Show device status");
            Serial.println("setname:NAME  - Set device name");
            Serial.println("info          - Show chip information");
            Serial.println("help          - Show this help message");
        }
    }
}
