// Active buzzer via verified active-high driver ONLY. Do not attach an
// unidentified buzzer directly. Confirm classic ESP32 variant and ratings.
constexpr int DRIVER_PIN=25;
void setup(){pinMode(DRIVER_PIN,OUTPUT); digitalWrite(DRIVER_PIN,LOW);}
void loop(){digitalWrite(DRIVER_PIN,HIGH);delay(150);digitalWrite(DRIVER_PIN,LOW);delay(1850);}
