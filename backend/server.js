const express = require('express');
const mongoose = require('mongoose');
const cors = require('cors');
const http = require('http');
require('dotenv').config();

const authRoutes = require('./routes/auth');
const alertRoutes = require('./routes/alert');
const sensorRoutes = require('./routes/sensor');
const { initializeWebSocket } = require('./services/websocketServer');
const { connectArduino } = require('./services/arduinoSerialReader');

const app = express();
const server = http.createServer(app);

app.use(express.json());
app.use(cors());

mongoose.connect(process.env.MONGODB_URI, { useNewUrlParser: true, useUnifiedTopology: true })
  .then(() => console.log('✅ MongoDB'))
  .catch(err => console.log('❌ MongoDB:', err));

app.use('/api/auth', authRoutes);
app.use('/api', alertRoutes);
app.use('/api', sensorRoutes);

app.get('/', (req, res) => res.json({ message: 'Backend running', ws: true }));

initializeWebSocket(server);

const PORT = process.env.PORT || 5000;
server.listen(PORT, () => {
  console.log(`\n🚀 http://localhost:${PORT}`);
  console.log(`📡 ws://localhost:${PORT}\n`);
  connectArduino(process.env.ARDUINO_PORT);
});
