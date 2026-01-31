const express = require('express');
const router = express.Router();
const nodemailer = require('nodemailer');
const twilio = require('twilio');

// Load config from env
const SMTP_HOST = process.env.SMTP_HOST;
const SMTP_PORT = process.env.SMTP_PORT;
const SMTP_USER = process.env.SMTP_USER;
const SMTP_PASS = process.env.SMTP_PASS;
const ALERT_FROM = process.env.ALERT_FROM || SMTP_USER;
const DEFAULT_RECIPIENT = process.env.ALERT_RECIPIENT || '';

const TWILIO_SID = process.env.TWILIO_SID;
const TWILIO_TOKEN = process.env.TWILIO_TOKEN;
const TWILIO_FROM = process.env.TWILIO_FROM;

let transporter = null;
if (SMTP_HOST && SMTP_USER) {
  transporter = nodemailer.createTransport({
    host: SMTP_HOST,
    port: SMTP_PORT ? parseInt(SMTP_PORT) : 587,
    secure: false,
    auth: {
      user: SMTP_USER,
      pass: SMTP_PASS
    }
  });
}

let twilioClient = null;
if (TWILIO_SID && TWILIO_TOKEN) {
  twilioClient = twilio(TWILIO_SID, TWILIO_TOKEN);
}

// POST /api/alert
// body: { patient: { name,id,caregiver,email,phone }, metrics: { temp,hum,gsr }, message }
router.post('/alert', async (req, res) => {
  try {
    const { patient, metrics, message } = req.body || {};
    const toEmail = patient?.email || DEFAULT_RECIPIENT;
    const toPhone = patient?.phone;

    if (!toEmail && !toPhone) {
      return res.status(400).json({ success: false, message: 'No alert recipients provided' });
    }

    const subject = `CIPA ALERT: Patient ${patient?.name || ''} (${patient?.id || ''})`;
    const bodyText = (message || '') + "\n\n" +
      `Patient: ${patient?.name || 'N/A'}\nID: ${patient?.id || 'N/A'}\nCaregiver: ${patient?.caregiver || 'N/A'}\n` +
      `Temp: ${metrics?.temp ?? 'N/A'} C\nHumidity: ${metrics?.hum ?? 'N/A'} %\nGSR: ${metrics?.gsr ?? 'N/A'}\n`;

    // Send email if configured
    let emailResult = null;
    if (transporter && toEmail) {
      emailResult = await transporter.sendMail({
        from: ALERT_FROM,
        to: toEmail,
        subject,
        text: bodyText
      });
    }

    // Send SMS if configured
    let smsResult = null;
    if (twilioClient && toPhone) {
      // Expect phone in E.164 format; caller should provide full number
      smsResult = await twilioClient.messages.create({
        body: `${subject}\n${message || 'ALERT'}\nTemp:${metrics?.temp ?? 'N/A'} Hum:${metrics?.hum ?? 'N/A'} GSR:${metrics?.gsr ?? 'N/A'}`,
        from: TWILIO_FROM,
        to: toPhone
      });
    }

    return res.json({ success: true, emailResult, smsResult });
  } catch (err) {
    console.error('Alert error', err);
    res.status(500).json({ success: false, error: err.message });
  }
});

module.exports = router;
