from flask import Flask, jsonify, request
from flask_cors import CORS
import json
from datetime import datetime

app = Flask(__name__)
CORS(app)

# Penyimpanan data ESP32 yang terhubung
connected_devices = {}

class ESP32Device:
    def __init__(self, device_id, device_name):
        self.device_id = device_id
        self.device_name = device_name
        self.battery_percentage = 85
        self.average_power = 2.5
        self.esp32_version = "IDF v4.4.3"
        self.is_connected = False
        self.last_update = None
        self.ip_address = None
    
    def to_dict(self):
        return {
            'device_id': self.device_id,
            'device_name': self.device_name,
            'battery_percentage': self.battery_percentage,
            'average_power': self.average_power,
            'esp32_version': self.esp32_version,
            'is_connected': self.is_connected,
            'last_update': self.last_update,
            'ip_address': self.ip_address
        }

# ======================== API ENDPOINTS ========================

@app.route('/api/connect', methods=['POST'])
def connect_device():
    """Menghubungkan ESP32 ke website"""
    data = request.json
    device_id = data.get('device_id')
    device_name = data.get('device_name', 'ESP32 Device')
    ip_address = data.get('ip_address')
    
    if not device_id:
        return jsonify({'status': 'error', 'message': 'Device ID diperlukan'}), 400
    
    # Buat atau perbarui device
    device = ESP32Device(device_id, device_name)
    device.is_connected = True
    device.ip_address = ip_address
    device.last_update = datetime.now().isoformat()
    
    connected_devices[device_id] = device
    
    return jsonify({
        'status': 'success',
        'message': f'Device {device_name} berhasil terhubung',
        'device': device.to_dict()
    }), 200

@app.route('/api/disconnect/<device_id>', methods=['POST'])
def disconnect_device(device_id):
    """Memutuskan koneksi ESP32"""
    if device_id in connected_devices:
        connected_devices[device_id].is_connected = False
        return jsonify({
            'status': 'success',
            'message': f'Device {device_id} berhasil diputuskan'
        }), 200
    
    return jsonify({'status': 'error', 'message': 'Device tidak ditemukan'}), 404

@app.route('/api/devices', methods=['GET'])
def get_devices():
    """Mendapatkan semua device yang terhubung"""
    devices = [device.to_dict() for device in connected_devices.values()]
    return jsonify({
        'status': 'success',
        'count': len(devices),
        'devices': devices
    }), 200

@app.route('/api/device/<device_id>', methods=['GET'])
def get_device(device_id):
    """Mendapatkan informasi device spesifik"""
    if device_id in connected_devices:
        device = connected_devices[device_id]
        return jsonify({
            'status': 'success',
            'device': device.to_dict()
        }), 200
    
    return jsonify({'status': 'error', 'message': 'Device tidak ditemukan'}), 404

@app.route('/api/device/<device_id>/update', methods=['POST'])
def update_device_data(device_id):
    """Update data dari ESP32"""
    if device_id not in connected_devices:
        return jsonify({'status': 'error', 'message': 'Device tidak ditemukan'}), 404
    
    data = request.json
    device = connected_devices[device_id]
    
    if 'battery_percentage' in data:
        device.battery_percentage = data['battery_percentage']
    if 'average_power' in data:
        device.average_power = data['average_power']
    if 'esp32_version' in data:
        device.esp32_version = data['esp32_version']
    
    device.last_update = datetime.now().isoformat()
    
    return jsonify({
        'status': 'success',
        'device': device.to_dict()
    }), 200

@app.route('/api/health', methods=['GET'])
def health_check():
    """Health check endpoint"""
    return jsonify({
        'status': 'success',
        'message': 'Server berjalan dengan baik',
        'timestamp': datetime.now().isoformat()
    }), 200

@app.route('/')
def index():
    """Home endpoint"""
    return jsonify({
        'status': 'success',
        'message': 'ESP32 System Monitoring Server',
        'version': '1.0.0',
        'endpoints': {
            '/api/connect': 'POST - Menghubungkan ESP32',
            '/api/disconnect/<device_id>': 'POST - Memutuskan koneksi',
            '/api/devices': 'GET - Mendapatkan semua device',
            '/api/device/<device_id>': 'GET - Mendapatkan device spesifik',
            '/api/device/<device_id>/update': 'POST - Update data device',
            '/api/health': 'GET - Health check'
        }
    }), 200

if __name__ == '__main__':
    app.run(debug=True, host='0.0.0.0', port=5000)
