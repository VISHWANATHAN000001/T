#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

// ---------------- PIN CONFIG ----------------
#define ONE_WIRE_BUS 2
#define DHTPIN 3
#define DHTTYPE DHT22
#define GSR_PIN A0
#define MOTOR_PIN 6
#define BUZZER_PIN 8
#define RED_LED 9
#define GREEN_LED 10

// ---------------- OBJECTS ----------------
LiquidCrystal_I2C lcd(0x27,16,2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
DHT dht(DHTPIN, DHTTYPE);

// ---------------- CONSTANTS ----------------
const int BASELINE_SAMPLES = 50;
const unsigned long SAMPLE_INTERVAL      = 200UL;
const unsigned long MOTOR_DURATION_MS    = 10000UL;
const unsigned long SHOW_GSR_MS          = 3000UL;
const unsigned long RESULT_HOLD_MS       = 10000UL;
const unsigned long MONITOR_UPDATE_MS    = 1000UL;
const unsigned long SERIAL_UPDATE_MS     = 500UL;  // Send data every 500ms
const unsigned long LED_BLINK_MS         = 300UL;

const int   GSR_INCREASE_THRESHOLD = 5;
const int   GSR_CHANGE_ABS_THRESHOLD = 5;
const float GSR_CHANGE_REL_FRAC = 0.10;

const int   GSR_SAFE_MIN = 10;
const float TEMP_DELTA   = 3.0;
const float HUM_DELTA    = 20.0;

const unsigned long ABNORMAL_DURATION_MS = 10000UL;

// ---------------- STATES ----------------
enum Mode  { IDLE_MODE, MONITOR_MODE, DIAG_MODE };
Mode currentMode = IDLE_MODE;

enum Stage { STAGE_BASELINE, STAGE_SHOW_BASELINE, STAGE_MOTOR, STAGE_SHOW_GSR, STAGE_RESULT };
Stage stage = STAGE_BASELINE;

// ---------------- RUNTIME VARS ----------------
unsigned long tNow = 0;
unsigned long tSample = 0;
unsigned long tStage  = 0;
unsigned long tLed    = 0;
unsigned long tMonitor = 0;
unsigned long tSerial = 0;  // For serial data output

long  baselineGSR = 0;
long  baselineGSR_sum = 0;
int   baselineGSR_count = 0;

float baselineTemp = 0.0;
float baselineTemp_sum = 0.0;

float baselineHum = 0.0;
float baselineHum_sum = 0.0;

int   maxGSR = 0;
bool  ledState = false;

bool currentlyAbnormal = false;
unsigned long tAbnormalStart = 0;
bool abnormalConfirmed = false;

bool resultDisplayedFlag = false;

// Current sensor readings
float currentSkinTemp = 0.0;
float currentDHTTemp = 0.0;
float currentHumidity = 0.0;
int   currentGSR = 0;

// ---------------- HELPERS ----------------
void lcdLine(byte row, String msg) {
  lcd.setCursor(0, row);
  msg = msg + "                ";
  lcd.print(msg.substring(0, 16));
}

void setLED(bool r, bool g) {
  digitalWrite(RED_LED,   r ? HIGH : LOW);
  digitalWrite(GREEN_LED, g ? HIGH : LOW);
}

void resetLEDs() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
}

void buzzForMs(unsigned int ms) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(ms);
  digitalWrite(BUZZER_PIN, LOW);
}

void startIdleScreen() {
  lcd.clear();
  lcdLine(0, "CIPA DEVICE READY");
  lcdLine(1, "Send D or M");
  Serial.println("Device Ready. Send D for Diagnosis or M for Monitor");
}

// Read all sensors
void readAllSensors() {
  ds18b20.requestTemperatures();
  currentSkinTemp = ds18b20.getTempCByIndex(0);
  currentHumidity = dht.readHumidity();
  currentDHTTemp = dht.readTemperature();
  currentGSR = analogRead(GSR_PIN);
}

// Send data in dashboard format: temperature,humidity,gsr
void sendDashboardData() {
  if (tNow - tSerial >= SERIAL_UPDATE_MS) {
    tSerial = tNow;
    
    float tempToSend = currentSkinTemp;
    if (isnan(tempToSend) || tempToSend < -50) {
      tempToSend = currentDHTTemp;
    }
    if (isnan(tempToSend)) {
      tempToSend = 0.0;
    }
    
    float humToSend = currentHumidity;
    if (isnan(humToSend)) {
      humToSend = 0.0;
    }
    
    // Format: temperature,humidity,gsr
    Serial.print(tempToSend, 1);
    Serial.print(",");
    Serial.print(humToSend, 1);
    Serial.print(",");
    Serial.println(currentGSR);
  }
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);
  delay(1000);  // Wait for serial connection
  
  lcd.init();
  lcd.backlight();
  ds18b20.begin();
  dht.begin();

  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(MOTOR_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  resetLEDs();

  startIdleScreen();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  tNow = millis();

  // Read sensors continuously
  readAllSensors();

  // ------ Serial Mode Switch ------
  if (Serial.available()) {
    char c = Serial.read();
    if (c != '\n' && c != '\r') {
      c = toupper(c);

      if (c == 'D') {
        Serial.println("Command: D -> Start DIAGNOSIS");

        baselineGSR_sum = 0;
        baselineGSR_count = 0;
        baselineGSR = 0;

        baselineTemp_sum = 0.0;
        baselineHum_sum  = 0.0;
        baselineTemp = 0.0;
        baselineHum  = 0.0;

        maxGSR = 0;

        stage = STAGE_BASELINE;
        currentMode = DIAG_MODE;

        tSample = tNow;
        tStage  = tNow;
        tLed    = tNow;

        resultDisplayedFlag = false;

        lcd.clear();
        lcdLine(0, "BASELINE...");
        lcdLine(1, "PLEASE WAIT");
      }

      else if (c == 'M') {
        if (baselineGSR == 0) {
          Serial.println("ERROR: No baseline measured. Run Diagnosis first!");
          lcd.clear();
          lcdLine(0, "No baseline");
          lcdLine(1, "Run Diagnosis D");
        } else {
          Serial.println("Command: M -> Start MONITOR");
          currentMode = MONITOR_MODE;

          currentlyAbnormal = false;
          abnormalConfirmed = false;
          tAbnormalStart = 0;

          tMonitor = tNow;
          tSerial = tNow;
          tLed     = tNow;

          lcd.clear();
          lcdLine(0, "MONITOR MODE");
          lcdLine(1, "Reading...");
          
          Serial.println("[MON] Monitoring started - sending data to dashboard");
        }
      }

      else {
        Serial.print("Ignored input: ");
        Serial.println(c);
      }
    }
  }

  // ---------------- MONITOR MODE ----------------
  if (currentMode == MONITOR_MODE) {

    // Send continuous data to dashboard
    sendDashboardData();

    if (tNow - tMonitor >= MONITOR_UPDATE_MS) {
      tMonitor = tNow;

      if(!isnan(currentSkinTemp) && !isnan(currentHumidity))
        lcdLine(0, "T:" + String(currentSkinTemp,1) + " H:" + String(currentHumidity,0));
      else if(!isnan(currentDHTTemp) && !isnan(currentHumidity))
        lcdLine(0, "T:" + String(currentDHTTemp,1) + " H:" + String(currentHumidity,0));
      else
        lcdLine(0, "T/H ERR");

      bool tempAbnormal = false;
      bool humAbnormal  = false;
      bool gsrAbnormal  = false;

      // Temperature abnormal
      if (!isnan(currentSkinTemp) && baselineTemp != 0.0)
        if (currentSkinTemp >= baselineTemp + TEMP_DELTA)
          tempAbnormal = true;

      // Humidity abnormal
      if (!isnan(currentHumidity) && baselineHum != 0.0)
        if (currentHumidity >= baselineHum + HUM_DELTA)
          humAbnormal = true;

      // GSR abnormal
      long gsrChange = abs(currentGSR - baselineGSR);

      if (baselineGSR < GSR_SAFE_MIN) {
        if (gsrChange < GSR_CHANGE_ABS_THRESHOLD)
          gsrAbnormal = true;
      } else {
        if (gsrChange < GSR_CHANGE_ABS_THRESHOLD ||
            gsrChange < (long)(baselineGSR * GSR_CHANGE_REL_FRAC))
          gsrAbnormal = true;
      }

      bool anyAbnormalNow = (tempAbnormal || humAbnormal || gsrAbnormal);

      // Abnormal timing tracking
      if (anyAbnormalNow) {
        if (!currentlyAbnormal) {
          currentlyAbnormal = true;
          tAbnormalStart = tNow;
          Serial.println("[MON] abnormal condition started");
        } 
        else {
          unsigned long elapsed = tNow - tAbnormalStart;

          if (elapsed >= ABNORMAL_DURATION_MS && !abnormalConfirmed) {
            abnormalConfirmed = true;
            Serial.println("[MON] ABNORMAL CONFIRMED (persisted)");
            buzzForMs(300);
          }
        }
      }
      else {
        if (currentlyAbnormal || abnormalConfirmed)
          Serial.println("[MON] abnormal cleared / reset");

        currentlyAbnormal = false;
        abnormalConfirmed = false;
        tAbnormalStart = 0;
      }

      // LCD + LED
      if (abnormalConfirmed) {
        lcdLine(1, "STATUS: ABNORMAL");
        if (tNow - tLed >= LED_BLINK_MS) {
          tLed = tNow;
          ledState = !ledState;
          setLED(ledState, false);
        }
      } 
      else {
        lcdLine(1, "STATUS: NORMAL");
        if (tNow - tLed >= LED_BLINK_MS) {
          tLed = tNow;
          ledState = !ledState;
          setLED(false, ledState);
        }
      }
    }
    return;
  }

  // ---------------- DIAG MODE ----------------
  if (currentMode == DIAG_MODE) {

    int gsr = currentGSR;

    // -------- BASELINE --------
    if (stage == STAGE_BASELINE) {

      if (tNow - tSample >= SAMPLE_INTERVAL) {
        tSample = tNow;

        baselineGSR_sum += gsr;
        baselineGSR_count++;

        if (!isnan(currentSkinTemp)) baselineTemp_sum += currentSkinTemp;
        if (!isnan(currentHumidity))      baselineHum_sum  += currentHumidity;

        Serial.print("[DIAG] baseline sample #");
        Serial.print(baselineGSR_count);
        Serial.print(" GSR=");
        Serial.print(gsr);
        Serial.print(" T=");
        Serial.print(currentSkinTemp);
        Serial.print(" H=");
        Serial.println(currentHumidity);
      }

      if (baselineGSR_count >= BASELINE_SAMPLES) {

        baselineGSR = baselineGSR_sum / baselineGSR_count;
        baselineTemp = baselineTemp_sum / baselineGSR_count;
        baselineHum  = baselineHum_sum  / baselineGSR_count;

        maxGSR = baselineGSR;

        Serial.print("[DIAG] Final baselineGSR=");
        Serial.println(baselineGSR);
        Serial.print("[DIAG] Final baselineTemp=");
        Serial.println(baselineTemp);
        Serial.print("[DIAG] Final baselineHum=");
        Serial.println(baselineHum);

        lcd.clear();
        lcdLine(0,"Baseline GSR:");
        lcdLine(1,String(baselineGSR));

        stage = STAGE_SHOW_BASELINE;
        tStage = tNow;
      }
      return;
    }

    // -------- SHOW BASELINE --------
    if (stage == STAGE_SHOW_BASELINE) {
      if (tNow - tStage >= 2000UL) {

        lcd.clear();
        lcdLine(0,"MOTOR RUNNING");
        lcdLine(1,"KEEP STILL");

        digitalWrite(MOTOR_PIN, HIGH);
        Serial.println("[DIAG] Motor ON (10s)");
        buzzForMs(200);

        tStage = tNow;
        tLed = tNow;

        stage = STAGE_MOTOR;
      }
      return;
    }

    // -------- MOTOR STAGE --------
    if (stage == STAGE_MOTOR) {

      if (tNow - tLed >= (LED_BLINK_MS / 2)) {
        tLed = tNow;
        ledState = !ledState;
        setLED(ledState, false);
      }

      if (gsr > maxGSR) {
        maxGSR = gsr;
        Serial.print("[DIAG] new maxGSR=");
        Serial.println(maxGSR);
      }

      if (tNow - tStage >= MOTOR_DURATION_MS) {
        digitalWrite(MOTOR_PIN, LOW);
        resetLEDs();
        Serial.println("[DIAG] Motor OFF");

        lcd.clear();
        lcdLine(0, "Max:" + String(maxGSR));
        lcdLine(1, "Base:" + String(baselineGSR));

        tStage = tNow;
        stage = STAGE_SHOW_GSR;

        buzzForMs(200);
      }
      return;
    }

    // -------- SHOW GSR --------
    if (stage == STAGE_SHOW_GSR) {

      if (tNow - tStage >= SHOW_GSR_MS) {

        bool isNormal = (maxGSR - baselineGSR) >= GSR_INCREASE_THRESHOLD;

        lcd.clear();
        if (isNormal) {
          lcdLine(0,"RESULT: NORMAL");
          lcdLine(1,"GREEN LED ON");
          setLED(false, true);
          digitalWrite(BUZZER_PIN, LOW);
          Serial.println("[DIAG] RESULT NORMAL");
        } 
        else {
          lcdLine(0,"RESULT: ABNORMAL");
          lcdLine(1,"RED LED + BUZZ");
          setLED(true, false);
          digitalWrite(BUZZER_PIN, HIGH);
          Serial.println("[DIAG] RESULT ABNORMAL - BUZZER ON");
        }

        tStage = tNow;
        resultDisplayedFlag = true;
        stage = STAGE_RESULT;
      }
      return;
    }

    // -------- RESULT HOLD --------
    if (stage == STAGE_RESULT) {

      if (tNow - tStage >= RESULT_HOLD_MS) {

        digitalWrite(BUZZER_PIN, LOW);
        resetLEDs();
        Serial.println("[DIAG] Result hold complete. Returning to IDLE.");

        baselineGSR_sum = 0;
        baselineGSR_count = 0;
        baselineTemp_sum = 0.0;
        baselineHum_sum  = 0.0;

        resultDisplayedFlag = false;
        currentMode = IDLE_MODE;
        stage = STAGE_BASELINE;

        startIdleScreen();
      }
      return;
    }
  }
}
