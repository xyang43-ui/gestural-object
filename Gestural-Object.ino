/*
  Gestural Object: Real-Time Ambient Light Responsive Servo
  
  Hardware:
  - Arduino Nano ESP32
  - LM393 Light Sensor: Analog Output (AO) -> A0
  - Servo Motor: Signal (Yellow) -> D3
  - Power: 7.2V Battery (Common Ground with Arduino)
*/

const int sensorPin = A0; // Analog input for light intensity
const int servoPin = D3;  // Digital output for manual PWM

void setup() {
  Serial.begin(115200);
  pinMode(sensorPin, INPUT);
  pinMode(servoPin, OUTPUT);
  Serial.println("Gestural Object: System Initialized.");
  Serial.println("High-Frequency Real-Time Tracking Mode Active.");
}

void loop() {
  // 1. Read Ambient Light (0 - 4095 for ESP32)
  int lightValue = analogRead(sensorPin);

  // 2. Map Light Intensity to Servo Angle (90 to 180 degrees)
  // Note: Most sensors output LOWER values in BRIGHTER light.
  // We flip the mapping: Bright light (e.g., 500) -> 180°, Dim light (e.g., 3500) -> 90°
  int angle = map(lightValue, 500, 3500, 180, 90);

  // 3. Constrain the angle for mechanical safety
  angle = constrain(angle, 90, 180);

  // 4. Calculate Pulse Width for Manual PWM (Microseconds)
  // Mapping 0-180 degrees to standard 500-2400us pulses
  int pulseWidth = map(angle, 0, 180, 500, 2400);

  // 5. Generate Single Manual PWM Pulse (High Frequency Cycle)
  digitalWrite(servoPin, HIGH);
  delayMicroseconds(pulseWidth);
  digitalWrite(servoPin, LOW);

  // 6. Maintain 50Hz Cycle Frequency (~20ms period)
  // Subtracting pulseWidth ensures the frequency remains stable.
  delayMicroseconds(20000 - pulseWidth); 

  // --- Diagnostic Serial Output (Every ~1 second) ---
  static int debugCounter = 0;
  if (debugCounter++ > 50) { 
    Serial.print("Intensity: "); Serial.print(lightValue);
    Serial.print(" | Target Angle: "); Serial.println(angle);
    debugCounter = 0;
  }
}
