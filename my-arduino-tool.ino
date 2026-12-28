const int greenLedPin = 9;
const int yellowLedPin = 10;
const int redLedPin = 11;
int sensorValue;

void setup() {
  Serial.begin(9600);
  pinMode(greenLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
}

void loop() {
  // Send sensor value
  sensorValue = analogRead(0);
  Serial.println(sensorValue);

  if (Serial.available() > 0) {
    // Get command from PC
    String command = Serial.readStringUntil('\n');
    command.trim();

    int sepIndex = command.indexOf('_');
    if (sepIndex != -1) {
      int pin = command.substring(0, sepIndex).toInt();
      String state = command.substring(sepIndex + 1);

      if (state == "On") {
        digitalWrite(pin, HIGH);
      } else if (state == "Off") {
        digitalWrite(pin, LOW);
      }
    }
  }
}
