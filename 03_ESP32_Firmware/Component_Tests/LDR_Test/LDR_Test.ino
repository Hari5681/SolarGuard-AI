// Proposed classic ESP32 GPIO34 ADC1 only. Confirm exact board and ensure
// a measured safe 0-3.3V divider output before connecting. No PV voltage!
constexpr int LDR_PIN=34;
void setup(){Serial.begin(115200); pinMode(LDR_PIN, INPUT);}
void loop(){ Serial.print("raw_adc="); Serial.println(analogRead(LDR_PIN)); delay(500); }
