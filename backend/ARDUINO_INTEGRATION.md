# Arduino CIPA Sensor Integration

## Overview
Updated Arduino sketch for CIPA monitoring device that communicates with the web dashboard.

## Key Updates Made

### 1. **Dashboard Data Format**
The Arduino now sends continuous sensor data in the format the dashboard expects:
```
temperature,humidity,gsr
```

Example output:
```
36.5,55.2,320
37.1,48.9,315
36.8,52.1,325
```

### 2. **New Functions Added**

#### `readAllSensors()`
- Reads temperature (DS18B20 + DHT22), humidity, and GSR continuously
- Stores values in global variables for easy access
- Called every loop iteration

#### `sendDashboardData()`
- Sends data every 500ms (configurable via `SERIAL_UPDATE_MS`)
- Formats data as: `temperature,humidity,gsr`
- Handles missing sensor data gracefully
- Sends to Serial at 9600 baud

### 3. **Continuous Data Streaming**
- During **MONITOR MODE**: Sends sensor data continuously to dashboard
- Data updates every 500ms to dashboard (adjustable)
- Temperature from DS18B20 (preferred), falls back to DHT22 if unavailable
- Humidity from DHT22

### 4. **Sensor Priority**
- **Temperature**: DS18B20 (skin temperature) preferred
- **Fallback**: DHT22 if DS18B20 fails
- **Humidity**: DHT22
- **GSR**: Analog Pin A0

## Configuration Constants

```cpp
const unsigned long MONITOR_UPDATE_MS    = 1000UL;  // LCD update interval
const unsigned long SERIAL_UPDATE_MS     = 500UL;   // Dashboard data send interval
const unsigned long MOTOR_DURATION_MS    = 10000UL; // Vibration motor duration
const unsigned long ABNORMAL_DURATION_MS = 10000UL; // Time to confirm abnormal state
```

## Operation Modes

### 1. **IDLE MODE** (Default)
- Device ready state
- Waiting for commands
- LCD: "CIPA DEVICE READY - Send D or M"

### 2. **DIAGNOSIS MODE (D)**
- Collects 50 baseline samples
- Activates motor for 10 seconds
- Compares response to baseline
- Shows NORMAL or ABNORMAL result with LED/buzzer
- Must run DIAGNOSIS before MONITOR

### 3. **MONITOR MODE (M)**
- Continuous monitoring using established baseline
- Sends temperature, humidity, GSR to dashboard every 500ms
- Tracks abnormal conditions (> 10 seconds)
- LED feedback: Green (normal), Red (abnormal)
- Buzzer alerts on abnormal detection

## Serial Communication

### Baudrate
```cpp
Serial.begin(9600);
```

### Commands
Send via Serial Monitor (9600 baud):
- **D** → Start Diagnosis Mode
- **M** → Start Monitor Mode

### Data Output Examples

**Diagnosis Mode:**
```
[DIAG] baseline sample #1 GSR=345 T=36.5 H=52.1
[DIAG] baseline sample #2 GSR=342 T=36.4 H=52.3
...
[DIAG] Final baselineGSR=340
[DIAG] Final baselineTemp=36.5
[DIAG] Final baselineHum=52.1
```

**Monitor Mode:**
```
36.5,52.1,340
36.6,52.0,342
36.7,51.9,345
[MON] abnormal condition started
[MON] ABNORMAL CONFIRMED (persisted)
```

## Pin Configuration

| Component | Pin | Type |
|-----------|-----|------|
| One-Wire (DS18B20) | 2 | Digital |
| DHT22 | 3 | Digital |
| GSR Sensor | A0 | Analog |
| Vibration Motor | 6 | PWM Digital |
| Buzzer | 8 | Digital |
| Red LED | 9 | Digital |
| Green LED | 10 | Digital |
| LCD (I2C) | SDA/SCL | I2C |

## Abnormality Detection

An abnormality is confirmed when ANY of these persist for 10+ seconds:

1. **Temperature**: Skin temp ≥ baseline + 3°C
2. **Humidity**: Humidity ≥ baseline + 20%
3. **GSR**: GSR change too small (indicates no response to stimuli)

## Dashboard Connection Steps

1. **Upload sketch** to Arduino
2. **Start Diagnosis**: Open Serial Monitor, send `D`
   - Wait for baseline measurement
   - Motor will vibrate for 10 seconds
   - Result shown on LCD
3. **Start Monitoring**: Send `M` to Serial Monitor
4. **Connect Dashboard**: Click "📡 Connect Device" button
   - Select Arduino COM port
   - Dashboard receives real-time data
5. **Or Test**: Click "🧪 Test Data" for simulation

## Troubleshooting

| Issue | Solution |
|-------|----------|
| No data on dashboard | Check baud rate (9600), USB connection, COM port |
| Sensor read errors | Verify sensor connections, check pin numbers |
| Baseline not measuring | Wait for 50 samples (~10 seconds) |
| Motor not running | Check pin 6, ensure power supply adequate |
| LCD not updating | Check I2C address (0x27), verify SDA/SCL connections |

## Data Format Validation

Dashboard expects:
- **Format**: `temperature,humidity,gsr` (CSV)
- **Temperature**: Float (°C), 1 decimal place
- **Humidity**: Float (%), 1 decimal place
- **GSR**: Integer (Ω)
- **Line ending**: Newline character `\n`

## Future Enhancements

- [ ] SD card logging for long-term monitoring
- [ ] WiFi/Bluetooth connectivity for wireless dashboard
- [ ] Temperature/humidity calibration routines
- [ ] Data encryption for privacy
- [ ] Cloud integration for remote monitoring
