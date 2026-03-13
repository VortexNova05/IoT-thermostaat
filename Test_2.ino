#define BLYNK_TEMPLATE_ID "TMPL5xddKktOj"
#define BLYNK_TEMPLATE_NAME "Thermostaat"
#define BLYNK_AUTH_TOKEN "1eL3eWKuQ0lZlL3jJK404-LW15DPuNJR"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>


#define DHTPIN 4
#define DHTTYPE DHT11
#define BTN_UP 15
#define BTN_DOWN 12
#define KETEL_LED 2

char auth[] = "1eL3eWKuQ0lZlL3jJK404-LW15DPuNJR";
char ssid[] = "embed";
char pass[] = "weareincontrol";

DHT dht(DHTPIN, DHTTYPE);
float actueleTemp = 0;
float gewensteTemp = 21.0; 
bool ketelAan = false;

BlynkTimer timer;


BLYNK_WRITE(V4) {
  gewensteTemp = param.asFloat();
}

void meetEnRegel() {
  actueleTemp = dht.readTemperature();
  
  if (isnan(actueleTemp)) return;


  if (actueleTemp < gewensteTemp) {
    ketelAan = true;
    digitalWrite(KETEL_LED, HIGH);
  } else {
    ketelAan = false;
    digitalWrite(KETEL_LED, LOW);
  }


  Blynk.virtualWrite(V0, actueleTemp);
  Blynk.virtualWrite(V2, ketelAan ? 255 : 0);
  
 
  Serial.print("Nu: "); Serial.print(actueleTemp);
  Serial.print(" | Doel: "); Serial.print(gewensteTemp);
  Serial.println(ketelAan ? " | KETEL: AAN" : " | KETEL: UIT");
}

void checkKnoppen() {
  if (digitalRead(BTN_UP) == LOW) {
    gewensteTemp += 0.5;
    if (gewensteTemp > 30) gewensteTemp = 30;
    Blynk.virtualWrite(V1, gewensteTemp);
    delay(200); // Debounce
  }
  if (digitalRead(BTN_DOWN) == LOW) {
    gewensteTemp -= 0.5;
    if (gewensteTemp < 0) gewensteTemp = 0;
    Blynk.virtualWrite(V1, gewensteTemp);
    delay(200);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(KETEL_LED, OUTPUT);
  
  dht.begin();
  Blynk.begin(auth, ssid, pass);

  timer.setInterval(1000L, meetEnRegel);
}

void loop() {
  Blynk.run();
  timer.run();
  checkKnoppen();
}
