#define BLYNK_TEMPLATE_ID "TMPL38Y38KN4Z"
#define BLYNK_TEMPLATE_NAME "smart water tank"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "RealmeC53";
char pass[] = "kuku4321";

#define TRIG_PIN 5
#define ECHO_PIN 18
#define BUZZER_PIN 23
#define RELAY_PIN 19

// Blynk Button V1 se Motor Control
BLYNK_WRITE(V1)
{
  int value = param.asInt();

  if (value == 1)
  {
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Motor ON");
  }
  else
  {
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Motor OFF");
  }
}

void setup() {
  Serial.begin(115200);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
}

void loop() {
  Blynk.run();

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);

  float distance = duration * 0.034 / 2;

  Blynk.virtualWrite(V0, distance);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Tank Full Alert (20 cm se kam)
  if (distance > 0 && distance < 20) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("Tank Full Alert");
  }
  else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500);
}
