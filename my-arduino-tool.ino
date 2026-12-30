int sensorValue;

void setup() {
  Serial.begin(9600);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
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
