const API_URL = 'http://localhost:5000/api';
let devices = {};
let refreshInterval = null;

// ======================== UTILITY FUNCTIONS ========================

function showStatus(message, type = 'success') {
    const statusElement = document.getElementById('connectionStatus');
    statusElement.textContent = message;
    statusElement.className = `connection-status ${type}`;
    
    // Auto hide setelah 5 detik
    if (type === 'success') {
        setTimeout(() => {
            statusElement.style.display = 'none';
        }, 5000);
    }
}

function formatDate(dateString) {
    if (!dateString) return 'Belum ada data';
    return new Date(dateString).toLocaleString('id-ID');
}

// ======================== CONNECTION FUNCTIONS ========================

async function connectDevice() {
    const deviceId = document.getElementById('deviceId').value;
    const deviceName = document.getElementById('deviceName').value;
    const ipAddress = document.getElementById('ipAddress').value;

    if (!deviceId || !deviceName || !ipAddress) {
        showStatus('Semua field harus diisi!', 'error');
        return;
    }

    try {
        const response = await fetch(`${API_URL}/connect`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({
                device_id: deviceId,
                device_name: deviceName,
                ip_address: ipAddress
            })
        });

        const data = await response.json();

        if (response.ok) {
            showStatus(`✓ ${data.message}`, 'success');
            devices[deviceId] = data.device;
            refreshDevices();
            
            // Clear form
            document.getElementById('deviceId').value = '';
            document.getElementById('deviceName').value = '';
            document.getElementById('ipAddress').value = '';
            
            // Start auto-refresh
            if (!refreshInterval) {
                startAutoRefresh();
            }
        } else {
            showStatus(`✗ ${data.message}`, 'error');
        }
    } catch (error) {
        showStatus(`✗ Error: ${error.message}`, 'error');
        console.error('Connection error:', error);
    }
}

async function disconnectDevice(deviceId) {
    if (!confirm('Apakah Anda yakin ingin memutuskan koneksi perangkat ini?')) {
        return;
    }

    try {
        const response = await fetch(`${API_URL}/disconnect/${deviceId}`, {
            method: 'POST'
        });

        const data = await response.json();

        if (response.ok) {
            showStatus(`✓ ${data.message}`, 'success');
            delete devices[deviceId];
            refreshDevices();
        } else {
            showStatus(`✗ ${data.message}`, 'error');
        }
    } catch (error) {
        showStatus(`✗ Error: ${error.message}`, 'error');
        console.error('Disconnect error:', error);
    }
}

// ======================== DISPLAY FUNCTIONS ========================

async function refreshDevices() {
    try {
        const response = await fetch(`${API_URL}/devices`);
        const data = await response.json();

        if (response.ok) {
            devices = {};
            data.devices.forEach(device => {
                devices[device.device_id] = device;
            });
            renderDevices();
        }
    } catch (error) {
        console.error('Refresh error:', error);
    }
}

function renderDevices() {
    const container = document.getElementById('devicesContainer');
    const deviceList = Object.values(devices);

    if (deviceList.length === 0) {
        container.innerHTML = `
            <div class="empty-state">
                <p>Belum ada perangkat yang terhubung</p>
                <p class="small-text">Hubungkan ESP32 Anda menggunakan form di atas</p>
            </div>
        `;
        return;
    }

    container.innerHTML = deviceList.map(device => {
        const batteryColor = device.battery_percentage >= 75 ? '#4CAF50' :
                           device.battery_percentage >= 50 ? '#FFC107' :
                           device.battery_percentage >= 25 ? '#FF9800' : '#F44336';

        return `
            <div class="device-card">
                <div class="device-header">
                    <div class="device-title">
                        <h3>${device.device_name}</h3>
                        <div class="device-id">ID: ${device.device_id}</div>
                    </div>
                    <span class="status-badge ${device.is_connected ? 'connected' : 'disconnected'}">
                        ${device.is_connected ? '🟢 Terhubung' : '🔴 Terputus'}
                    </span>
                </div>

                <div class="device-stats">
                    <div class="stat-item">
                        <span class="stat-label">⚡ Status Baterai</span>
                        <span class="stat-value">${device.battery_percentage}%</span>
                    </div>
                    <div class="progress-bar">
                        <div class="progress-fill" style="width: ${device.battery_percentage}%; background-color: ${batteryColor};"></div>
                    </div>

                    <div class="stat-item">
                        <span class="stat-label">🔌 Rata-rata Penghasilan Listrik</span>
                        <span class="stat-value">${device.average_power} W</span>
                    </div>

                    <div class="stat-item">
                        <span class="stat-label">📦 Versi ESP32</span>
                        <span class="stat-value" style="font-size: 0.95em;">${device.esp32_version}</span>
                    </div>

                    <div class="stat-item">
                        <span class="stat-label">🌐 Alamat IP</span>
                        <span class="stat-value" style="font-size: 0.95em;">${device.ip_address || 'N/A'}</span>
                    </div>

                    <div class="stat-item">
                        <span class="stat-label">⏱️ Update Terakhir</span>
                        <span class="stat-value" style="font-size: 0.85em;">${formatDate(device.last_update)}</span>
                    </div>
                </div>

                <div class="device-actions">
                    <button class="btn btn-secondary btn-small" onclick="showDeviceDetail('${device.device_id}')">
                        📋 Detail
                    </button>
                    <button class="btn btn-danger btn-small" onclick="disconnectDevice('${device.device_id}')">
                        ✕ Putus
                    </button>
                </div>
            </div>
        `;
    }).join('');
}

function showDeviceDetail(deviceId) {
    const device = devices[deviceId];
    if (!device) return;

    const modalBody = document.getElementById('modalBody');
    const modalDeviceName = document.getElementById('modalDeviceName');

    modalDeviceName.textContent = device.device_name;
    
    modalBody.innerHTML = `
        <div class="detail-row">
            <span class="detail-label">Device ID</span>
            <span class="detail-value">${device.device_id}</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Nama Device</span>
            <span class="detail-value">${device.device_name}</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Status Koneksi</span>
            <span class="detail-value">${device.is_connected ? '🟢 Terhubung' : '🔴 Terputus'}</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Alamat IP</span>
            <span class="detail-value">${device.ip_address || 'N/A'}</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Status Baterai</span>
            <span class="detail-value">${device.battery_percentage}%</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Rata-rata Penghasilan Listrik</span>
            <span class="detail-value">${device.average_power} W</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Versi ESP32</span>
            <span class="detail-value">${device.esp32_version}</span>
        </div>
        <div class="detail-row">
            <span class="detail-label">Update Terakhir</span>
            <span class="detail-value">${formatDate(device.last_update)}</span>
        </div>
    `;

    const modal = document.getElementById('deviceModal');
    modal.classList.add('show');
}

function closeModal() {
    const modal = document.getElementById('deviceModal');
    modal.classList.remove('show');
}

// ======================== AUTO-REFRESH FUNCTIONS ========================

function startAutoRefresh() {
    refreshDevices();
    refreshInterval = setInterval(() => {
        refreshDevices();
    }, 5000); // Refresh setiap 5 detik
}

function stopAutoRefresh() {
    if (refreshInterval) {
        clearInterval(refreshInterval);
        refreshInterval = null;
    }
}

// ======================== INITIALIZATION ========================

document.addEventListener('DOMContentLoaded', () => {
    console.log('System Monitoring Dashboard loaded');
    refreshDevices();
    
    // Close modal when clicking outside
    window.onclick = function(event) {
        const modal = document.getElementById('deviceModal');
        if (event.target === modal) {
            closeModal();
        }
    }
});

// Stop refresh when leaving the page
window.addEventListener('beforeunload', () => {
    stopAutoRefresh();
});
