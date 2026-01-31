const express = require('express');
const router = express.Router();
const SensorData = require('../models/SensorData');

router.post('/sensor', async (req, res) => {
  try {
    const { patientId, temperature, humidity, gsr } = req.body;
    if (!patientId || temperature === undefined || humidity === undefined || gsr === undefined) {
      return res.status(400).json({ success: false, message: 'Missing fields' });
    }
    const data = new SensorData({ patientId, temperature, humidity, gsr });
    await data.save();
    res.json({ success: true, data });
  } catch (err) {
    res.status(500).json({ success: false, error: err.message });
  }
});

router.get('/sensor/:patientId', async (req, res) => {
  try {
    const data = await SensorData.find({ patientId: req.params.patientId })
      .sort({ timestamp: -1 }).limit(parseInt(req.query.limit) || 100);
    res.json({ success: true, data: data.reverse() });
  } catch (err) {
    res.status(500).json({ success: false, error: err.message });
  }
});

router.get('/sensor/latest/:patientId', async (req, res) => {
  try {
    const data = await SensorData.findOne({ patientId: req.params.patientId })
      .sort({ timestamp: -1 });
    res.json({ success: true, data });
  } catch (err) {
    res.status(500).json({ success: false, error: err.message });
  }
});

module.exports = router;
