#include <Wire.h>
#include <LiquidCrystal_AIP31068_I2C.h>
#include <PID_v1.h>

// === Pin assignments ===
const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int TMP36_PIN = A1;
const int MOTOR_PWM_PIN = 10;     // Motor control PWM (distance-based)
const int PID_OUTPUT_PIN = 9;      // PID-controlled output PWM
const int BUTTON_PIN = 2;
const int GREEN_LED = 4;
const int YELLOW_LED = 5;
const int RED_LED = 8;
const int FEEDBACK_PIN = A0;       // PID feedback input

// === LCD ===
LiquidCrystal_AIP31068_I2C lcd(0x3E, 16, 2);

// === PID ===
double setpoint = 0.0;        // 0-3V setpoint
double input = 0.0;           // Feedback voltage
double output = 0.0;          // PID output
double Kp = 2.7195, Ki = 1151.8065, Kd = 0.0016052;
PID myPID(&input, &output, &setpoint, Kp, Ki, Kd, DIRECT);

// === Menu ===
int menu = 1;
int lastMenu = 0;
bool lastButtonState = HIGH;
unsigned long lastPress = 0;
const unsigned long DEBOUNCE = 250;

// === Temperature ===
float tempC = 0, tempF = 0;
unsigned long lastBlink = 0;
bool redState = false;

// === Distance & Motor ===
float distanceCM = 0.0;
float lastValidDistance = 15.0;
int motorDutyPct = 0;

// === CSV Logging ===
unsigned long startTime = 0;
unsigned long lastLogTime = 0;
const unsigned long LOG_INTERVAL = 1000; // 1 second

// === Timing ===
unsigned long lastPIDUpdate = 0;
const unsigned long PID_INTERVAL = 100; // 100ms for PID

// ---------- FUNCTIONS ----------

// Distance (HC-SR04)
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return lastValidDistance;
  
  float distance = duration * 0.0343 / 2.0;
  
  // Validate range 0-30 cm
  if (distance < 0 || distance > 30) return lastValidDistance;
  
  lastValidDistance = distance;
  return distance;
}

// Temperature (TMP36)
void readTemp() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(TMP36_PIN);
    delay(2);
  }
  int adc = sum / 10;
  
  float voltage = (adc / 1024.0) * 5.0;
  tempC = (voltage - 0.5) * 100.0;
  tempF = (tempC * 9.0 / 5.0) + 32.0;
}

// LED Control based on temperature
void updateLEDs() {
  unsigned long now = millis();
  
  if (tempC < 28) {
    // Normal: Green ON
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
  } else if (tempC < 32) {
    // Warning: Yellow ON
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  } else if (tempC < 35) {
    // Danger: Red steady ON
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  } else {
    // Critical: Red blinking at ~5Hz (100ms on/off)
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    if (now - lastBlink >= 100) {
      lastBlink = now;
      redState = !redState;
      digitalWrite(RED_LED, redState);
    }
  }
}

// Map distance to setpoint voltage (0-30cm → 0-3V)
float mapDistanceToSetpoint(float dist) {
  dist = constrain(dist, 0, 30);
  return (dist / 30.0) * 3.0; // Linear mapping
}

// Map distance to motor duty cycle (0-30cm → 0-100%)
int mapDistanceToMotorDuty(float dist) {
  dist = constrain(dist, 0, 30);
  return (int)((dist / 30.0) * 100.0); // 0-100%
}

// LCD Display Handler
void showMenu(int m) {
  if (m != lastMenu) { 
    lcd.clear(); 
    lastMenu = m; 
  }
  
  lcd.setCursor(0, 0);
  switch (m) {
    case 1: // Distance & Setpoint
      lcd.print("DISTANCE CTRL   ");
      lcd.setCursor(0, 1);
      lcd.print("D:");
      lcd.print(distanceCM, 1);
      lcd.print("cm S:");
      lcd.print(setpoint, 2);
      lcd.print("V ");
      break;
      
    case 2: // Temperature
      lcd.print("TEMPERATURE     ");
      lcd.setCursor(0, 1);
      lcd.print(tempC, 1);
      lcd.print("C ");
      lcd.print(tempF, 1);
      lcd.print("F  ");
      break;
      
    case 3: // PID Gains Kp, Ki
      lcd.print("PID GAINS       ");
      lcd.setCursor(0, 1);
      lcd.print("Kp:");
      lcd.print(Kp, 2);
      lcd.print(" Ki:");
      lcd.print(Ki, 2);
      lcd.print(" ");
      break;
      
    case 4: // Derivative Gain Kd
      lcd.print("DERIVATIVE GAIN ");
      lcd.setCursor(0, 1);
      lcd.print("Kd:");
      lcd.print(Kd, 2);
      lcd.print("            ");
      break;
      
    case 5: // Motor Control
      lcd.print("MOTOR CONTROL   ");
      lcd.setCursor(0, 1);
      lcd.print("PWM: ");
      lcd.print(motorDutyPct);
      lcd.print("%       ");
      break;
  }
}

// CSV Logging
void logCSV() {
  unsigned long now = millis();
  unsigned long elapsed = now - startTime;
  
  // Format uptime as HH:MM:SS
  int hours = elapsed / 3600000;
  int minutes = (elapsed % 3600000) / 60000;
  int seconds = (elapsed % 60000) / 1000;
  
  // CSV Format: Timestamp_ms,Uptime_HHMMSS,Distance_cm,Temperature_C,MotorDuty_pct,PID_Setpoint_V,PID_Output_V
  Serial.print(now);
  Serial.print(",");
  
  if (hours < 10) Serial.print("0");
  Serial.print(hours);
  Serial.print(":");
  if (minutes < 10) Serial.print("0");
  Serial.print(minutes);
  Serial.print(":");
  if (seconds < 10) Serial.print("0");
  Serial.print(seconds);
  Serial.print(",");
  
  Serial.print(distanceCM, 2);
  Serial.print(",");
  Serial.print(tempC, 2);
  Serial.print(",");
  Serial.print(motorDutyPct);
  Serial.print(",");
  Serial.print(setpoint, 2);
  Serial.print(",");
  Serial.println(input, 2);
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  
  // Pin setup
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PWM_PIN, OUTPUT);
  pinMode(PID_OUTPUT_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  
  // Stabilize ADC
  analogReference(DEFAULT);
  for (int i = 0; i < 5; i++) {
    analogRead(TMP36_PIN);
    analogRead(FEEDBACK_PIN);
    delay(10);
  }
  
  // LCD splash screen
  lcd.init();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PID CONTROL");
  lcd.setCursor(0, 1);
  lcd.print("TEMP+MOTOR");
  
  // Initial LED state (assume room temp)
  digitalWrite(GREEN_LED, HIGH);
  
  delay(1000);
  lcd.clear();
  
  // PID setup
  myPID.SetMode(AUTOMATIC);
  myPID.SetOutputLimits(0, 255);
  myPID.SetSampleTime(PID_INTERVAL);
  
  // CSV Header
  Serial.println("Timestamp_ms,Uptime_HHMMSS,Distance_cm,Temperature_C,MotorDuty_pct,PID_Setpoint_V,PID_Output_V");
  
  startTime = millis();
}

// ---------- LOOP ----------
void loop() {
  unsigned long now = millis();
  
  // === Button Navigation ===
  bool currentButtonState = digitalRead(BUTTON_PIN);
  if (currentButtonState == LOW && lastButtonState == HIGH && (now - lastPress > DEBOUNCE)) {
    lastPress = now;
    menu++;
    if (menu > 5) menu = 1;
  }
  lastButtonState = currentButtonState;
  
  // === PID Update (every 100ms) ===
  if (now - lastPIDUpdate >= PID_INTERVAL) {
    lastPIDUpdate = now;
    
    // Read sensors
    readTemp();
    distanceCM = getDistance();
    
    // Map distance to setpoint (0-30cm → 0-3V)
    setpoint = mapDistanceToSetpoint(distanceCM);
    
    // Map distance to motor duty (0-30cm → 0-100%)
    motorDutyPct = mapDistanceToMotorDuty(distanceCM);
    int motorPWM = map(motorDutyPct, 0, 100, 0, 255);
    analogWrite(MOTOR_PWM_PIN, motorPWM);
    
    // Debug: Print motor PWM value
    if (now % 1000 < PID_INTERVAL) { // Print roughly every second
      Serial.print("DEBUG - Motor PWM: ");
      Serial.print(motorPWM);
      Serial.print(" Distance: ");
      Serial.println(distanceCM);
    }
    
    // Read feedback for PID
    int feedbackADC = analogRead(FEEDBACK_PIN);
    input = (feedbackADC / 1024.0) * 5.0; // Convert to voltage
    
    // PID Compute
    myPID.Compute();
    
    // Apply PID output
    int pidPWM = constrain((int)output, 0, 255);
    analogWrite(PID_OUTPUT_PIN, pidPWM);
    
    // Update LEDs
    updateLEDs();
    
    // Update LCD
    showMenu(menu);
  }
  
  // === CSV Logging (every 1 second) ===
  if (now - lastLogTime >= LOG_INTERVAL) {
    lastLogTime = now;
    logCSV();
  }
  
  delay(10); // Small delay for stability
}