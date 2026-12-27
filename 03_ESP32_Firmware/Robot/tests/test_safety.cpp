#include "../SafetyCore.h"
#include <cassert>
using namespace sg_robot;
Gate good() {
  Gate g;
  g.e_stop_released=g.bumper_clear=g.tilt_safe=g.position_valid=
    g.link_fresh=g.reserve_ok=g.charger_disconnected=g.tool_retracted=true;
  return g;
}
int main() {
  Core c; auto g=good();
  assert(accept(c,Panel::NONE,1,true,g)==Decision::INVALID);
  assert(accept(c,Panel::P01,0,true,g)==Decision::UNAUTHORIZED);
  assert(accept(c,Panel::P01,1,false,g)==Decision::UNAUTHORIZED);
  g=good();g.reserve_ok=false;
  assert(accept(c,Panel::P01,1,true,g)==Decision::UNSAFE);
  g=good();g.tool_retracted=false;
  assert(accept(c,Panel::P01,1,true,g)==Decision::UNSAFE);
  assert(accept(c,Panel::P02,17,true,good())==Decision::OK);
  assert(accept(c,Panel::P02,17,true,good())==Decision::DUPLICATE);
  assert(accept(c,Panel::P01,18,true,good())==Decision::BUSY);
  assert(!beginCleaning(c,Panel::P03,true,good()));
  assert(beginCleaning(c,Panel::P02,true,good()));
  assert(!dock(c,true,true));
  g=good();g.link_fresh=false;safetyUpdate(c,g);
  assert(c.state==State::STOP && c.fault_latched);
  assert(accept(c,Panel::P01,19,true,good())==Decision::UNSAFE);
  assert(!reset(c,false));
  assert(reset(c,true));
  assert(accept(c,Panel::P03,20,true,good())==Decision::OK);
  assert(!finishCleaning(c,true));
  assert(beginCleaning(c,Panel::P03,true,good()));
  assert(!finishCleaning(c,false));
  assert(c.state==State::STOP);
  return 0;
}
