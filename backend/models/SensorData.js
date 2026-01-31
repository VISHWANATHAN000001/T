const mongoose = require('mongoose');

const sensorDataSchema = new mongoose.Schema({
  patientId: { type: String, required: true, index: true },
  temperature: { type: Number, required: true },
  humidity: { type: Number, required: true },
  gsr: { type: Number, required: true },
  timestamp: { type: Date, default: Date.now, index: true }
});

sensorDataSchema.index({ timestamp: 1 }, { expireAfterSeconds: 604800 });
module.exports = mongoose.model('SensorData', sensorDataSchema);
