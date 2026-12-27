#include "diagnosis.h"
// SYNTHETIC ONLY: no GPIO / live measurement or protection. Example thresholds
// are for demonstration and must never be copied as calibrated real values.
Diagnosis engine({true,0.2f,0.1f,0.30f,0.15f,65.0f,3});
Sample demo[]={{5,.4,30,.8,2,true,true},{2,.1,28,.1,.2,true,true},
{4,.2,35,.8,2,true,true},{4,.2,35,.8,2,true,true},{4,.2,35,.8,2,true,true},
{4,.2,70,.8,2,true,true},{5,.4,30,.8,2,false,true},{5,.4,30,.8,2,true,false}};
void setup(){Serial.begin(115200);Serial.println("SYNTHETIC REPLAY; no actual measurements");}
void loop(){ static unsigned i=0; auto r=engine.step(demo[i]); Serial.print(name(r.state));
  Serial.print(",thermal=");Serial.print(r.thermal);Serial.print(",P=");Serial.print(r.actual);
  Serial.print(",residual=");Serial.println(r.residual); i=(i+1)%(sizeof(demo)/sizeof(demo[0])); delay(1000); }
