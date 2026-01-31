const socketIO = require('socket.io');
const arduinoReader = require('./arduinoSerialReader');

let io = null;

function initializeWebSocket(server) {
  io = socketIO(server, { cors: { origin: "*", methods: ["GET", "POST"] } });

  io.on('connection', (socket) => {
    console.log(`🔗 Client: ${socket.id}`);
    const status = arduinoReader.getConnectionStatus();
    socket.emit('connection_status', { connected: status.isConnected, patientId: status.currentPatientId });

    socket.on('set_patient', (pid) => {
      arduinoReader.setPatientId(pid);
      socket.emit('patient_set', { patientId: pid });
    });

    socket.on('get_status', () => {
      const s = arduinoReader.getConnectionStatus();
      socket.emit('system_status', { arduino: s.isConnected, patientId: s.currentPatientId });
    });

    arduinoReader.setClientSocket(socket);
    socket.on('disconnect', () => arduinoReader.removeClientSocket());
  });

  return io;
}

module.exports = { initializeWebSocket };
