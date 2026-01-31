const SerialPort = require('serialport');
const SensorData = require('../models/SensorData');

let port = null;
let isConnected = false;
let currentPatientId = process.env.CURRENT_PATIENT_ID || null;
let clientSocket = null;
let reconnectTimer = null;

const BAUD_RATE = 9600;
const RECONNECT_DELAY = 5000;

async function findArduinoPort() {
  try {
    const ports = await SerialPort.list();
    console.log('Available serial ports:', ports.map(p => p.path));
    for (const p of ports) {
      if (p.manufacturer && (p.manufacturer.includes('Arduino') || p.manufacturer.includes('CH340') || p.manufacturer.includes('FTDI'))) {
        console.log(`Found Arduino at: ${p.path}`);
        return p.path;
      }
    }
    return null;
  } catch (err) {
    console.error('Error finding Arduino port:', err && err.message ? err.message : err);
    return null;
  }
}

async function connectArduino(portPath = null, retryCount = 0) {
  try {
    if (!portPath) {
      portPath = await findArduinoPort();
    }

    if (!portPath) {
      console.warn('Arduino port not found. Retrying in', RECONNECT_DELAY / 1000, 'seconds...');
      if (retryCount < 3) {
        reconnectTimer = setTimeout(() => connectArduino(null, retryCount + 1), RECONNECT_DELAY);
      }
      return false;
    }

    console.log(`Attempting connection to ${portPath}...`);

    // Create the SerialPort instance
    port = new SerialPort(portPath, { baudRate: BAUD_RATE, autoOpen: true });

    // Use the Readline parser exposed on SerialPort.parsers
    const Readline = SerialPort.parsers.Readline;
    const parser = port.pipe(new Readline({ delimiter: '\n' }));

    port.on('open', () => {
      console.log(`Arduino connected on ${portPath}`);
      isConnected = true;
      // Ask device to enter monitor mode if needed
      try { port.write('M\n'); } catch (e) { /* ignore */ }
    });

    port.on('error', (err) => {
      console.error('Serial port error:', err && err.message ? err.message : err);
      isConnected = false;
      if (retryCount < 5) {
        setTimeout(() => connectArduino(portPath, retryCount + 1), RECONNECT_DELAY);
      }
    });

    port.on('close', () => {
      console.log('Arduino port closed');
      isConnected = false;
    });

    parser.on('data', async (line) => {
      try {
        await processSensorData(line.trim());
      } catch (e) {
        console.error('Parser data handling error:', e && e.message ? e.message : e);
      }
    });

    parser.on('error', (err) => {
      console.error('Parser error:', err && err.message ? err.message : err);
    });

    return true;

  } catch (err) {
    console.error('Arduino connection error:', err && err.message ? err.message : err);
    isConnected = false;
    if (retryCount < 5) {
      setTimeout(() => connectArduino(portPath, retryCount + 1), RECONNECT_DELAY);
    }
    return false;
  }
}

async function processSensorData(line) {
  try {
    if (!line || line.includes('Command:') || line.includes('ERROR:') || line.includes('[MON]') || line.includes('[DIAG]')) {
      return;
    }

    const parts = line.split(',');
    if (parts.length < 3) return;

    const temperature = parseFloat(parts[0]);
    const humidity = parseFloat(parts[1]);
    const gsr = parseFloat(parts[2]);

    if (isNaN(temperature) || isNaN(humidity) || isNaN(gsr)) return;

    const patientId = currentPatientId || 'sensor-monitor';

    const sensorData = new SensorData({
      patientId,
      temperature,
      humidity,
      gsr
    });

    await sensorData.save();

    console.log(`Saved reading: T=${temperature.toFixed(1)} H=${humidity.toFixed(1)} GSR=${Math.round(gsr)} (patient=${patientId})`);

    if (clientSocket) {
      clientSocket.emit('sensor_data', {
        temperature: parseFloat(temperature.toFixed(1)),
        humidity: parseFloat(humidity.toFixed(1)),
        gsr: Math.round(gsr),
        timestamp: new Date().toISOString(),
        patientId
      });
    }
  } catch (err) {
    console.error('Sensor data processing error:', err && err.message ? err.message : err);
  }
}

function setClientSocket(socket) {
  clientSocket = socket;
  console.log('WebSocket client connected for sensor broadcasts');
}

function removeClientSocket() {
  clientSocket = null;
  console.log('WebSocket client disconnected');
}

function setPatientId(patientId) {
  currentPatientId = patientId;
  console.log('Patient ID set to:', patientId);
}

function getConnectionStatus() {
  return {
    isConnected,
    currentPatientId,
    hasClient: !!clientSocket
  };
}

function disconnect() {
  if (reconnectTimer) clearTimeout(reconnectTimer);
  if (port && port.isOpen) port.close();
  port = null;
  isConnected = false;
}

module.exports = {
  connectArduino,
  setClientSocket,
  removeClientSocket,
  setPatientId,
  getConnectionStatus,
  disconnect
};