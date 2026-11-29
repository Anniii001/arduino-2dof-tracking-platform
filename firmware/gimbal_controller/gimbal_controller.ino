#define VRX_PIN A0  // Joystick X-axis (Pan)
#define VRY_PIN A1  // Joystick Y-axis (Tilt)
#define SW_PIN  6   // Joystick push-button (Servo trigger)
#define SERVO_PIN 7

// L298N Motor Driver Control Pins
const int TILT_UP_PIN    = 8;
const int TILT_DOWN_PIN  = 9;
const int PAN_LEFT_PIN   = 10;
const int PAN_RIGHT_PIN  = 11;

int xAxis = 0;
int yAxis = 0;

void setup() {
  pinMode(TILT_UP_PIN, OUTPUT);
  pinMode(TILT_DOWN_PIN, OUTPUT);
  pinMode(PAN_LEFT_PIN, OUTPUT);
  pinwriteServoAngle(int pin, int angle) {
  angle = constrain(angle, 0, 180);
  int pulseWidth = map(angle, 0, 180, 500, 2500);

  pinMode(pin, OUTPUT);
  for (int i = 0; i < 5; i++) {
    digitalWrite(pin, HIGH);
  pinMode(SERVO_PIN, OUTPUT);
  writeServoAngle(SERVO_PIN, LOW);
    delay(20);
  }
}

void Mode(PAN_RIGHT_PIN, OUTPUT);

  pinMode(SW_PIN, INPUT_PULLUP);
  actuatorServo.attach(SERVO_PIN);
  actuatorServo.write(0);

  Serial.begin(9600);
}

void loop() {
  int buttonState = digitalRead(SW_PIN);
  xAxis = analogRead(VRX_PIN);
  yAxis = analogRead(VRY_PIN);

  // Pan Left / Right
  if (xAxis <= 20 && yAxis >= 150 && yAxis <= 730) {
    digitalWrite(PAN_LEFT_PIN, HIGH);
    digitalWrite(PAN_RIGHT_PIN, LOW);
    Serial.println("Pan Left");
  } else if (xAxis >= 1000 && yAxis >= 150 && yAxis <= 750) {
    digitalWrite(PAN_LEFT_PIN, LOW);
    digitalWrite(PAN_RIGHT_PIN, HIGH);
    Serial.println("Pan Right");
  }
  // Tilt Up / Down
  else if (xAxis >= 250 && xAxis <= 800 && yAxis <= 20) {
    digitalWrite(TILT_UP_PIN, HIGH);
    digitalWrite(TILT_DOWN_PIN, LOW);
    Serial.println("Tilt Up");
  } else if (xAxis >= 250 && xAxis <= 800 && yAxis >= 1000) {
    digitalWrite(TILT_UP_PIN, LOW);
    digitalWrite(TILT_DOWN_PIN, HIGH);
    Serial.println("Tilt Down");
  }
  // Stop all axes when joystick is centered
  elwriteServoAngle(SERVO_PIN, 90);
  } else {
    writeServoAngle(SERVO_PIN, T_PIN, LOW);
    digitalWrite(PAN_RIGHT_PIN, LOW);
  }

  // Servo actuation on joystick button press (active LOW)
  if (buttonState == LOW) {
    actuatorServo.write(90);
    delay(300);
  } else {
    actuatorServo.write(0);
  }

  delay(50);
}