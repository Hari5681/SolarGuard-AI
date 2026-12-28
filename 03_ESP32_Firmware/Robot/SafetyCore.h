#pragma once
#include <stdint.h>
namespace sg_robot {
enum class State : uint8_t { IDLE, TRAVEL, CLEAN, RETURNING, DOCKED, STOP };
enum class Panel : uint8_t { NONE, P01, P02, P03 };
enum class Decision : uint8_t { OK, INVALID, UNAUTHORIZED, DUPLICATE, BUSY, UNSAFE };
struct Gate {
  bool e_stop_released=false, bumper_clear=false, tilt_safe=false;
  bool position_valid=false, link_fresh=false, reserve_ok=false;
  bool charger_disconnected=false, tool_retracted=false;
};
struct Core {
  State state=State::IDLE;
  Panel target=Panel::NONE;
  uint32_t latest_job_id=0;  // DEMO ONLY, production needs persistent idempotency and auth
  bool fault_latched=false;
};
inline bool safeTravel(const Gate &g) {
  return g.e_stop_released && g.bumper_clear && g.tilt_safe &&
         g.position_valid && g.link_fresh && g.reserve_ok &&
         g.charger_disconnected && g.tool_retracted;
}
inline Decision accept(Core &c, Panel p, uint32_t id, bool authorized_and_fresh, const Gate &g) {
  if (p==Panel::NONE) return Decision::INVALID;
  if (!authorized_and_fresh || id==0) return Decision::UNAUTHORIZED;
  if (c.latest_job_id==id) return Decision::DUPLICATE;
  if (c.fault_latched) return Decision::UNSAFE;
  if (c.state!=State::IDLE && c.state!=State::DOCKED) return Decision::BUSY;
  if (!safeTravel(g)) return Decision::UNSAFE;
  c.latest_job_id=id; c.target=p; c.state=State::TRAVEL;
  return Decision::OK;
}
inline void safetyUpdate(Core &c, const Gate &g) {
  if(c.state==State::TRAVEL || c.state==State::CLEAN || c.state==State::RETURNING) {
    if(!g.e_stop_released || !g.bumper_clear || !g.tilt_safe || !g.position_valid ||
       !g.link_fresh || !g.reserve_ok || !g.charger_disconnected) {
      c.fault_latched=true; c.state=State::STOP;
    }
  }
}
inline bool beginCleaning(Core &c, Panel physically_verified, bool head_lowered,
                          const Gate &g) {
  if(c.state!=State::TRAVEL || c.target!=physically_verified ||
     physically_verified==Panel::NONE || !head_lowered || !g.e_stop_released ||
     !g.bumper_clear || !g.tilt_safe || !g.position_valid ||
     !g.link_fresh || !g.reserve_ok || !g.charger_disconnected) return false;
  c.state=State::CLEAN; return true;
}
inline bool finishCleaning(Core &c, bool retracted) {
  if(c.state!=State::CLEAN) return false;
  if(!retracted) {c.state=State::STOP; c.fault_latched=true;return false;}
  c.state=State::RETURNING;return true;
}
inline bool dock(Core &c, bool dock_verified, bool drive_cutoff) {
  if(c.state!=State::RETURNING || !dock_verified || !drive_cutoff) return false;
  c.state=State::DOCKED; c.target=Panel::NONE; return true;
}
inline bool reset(Core &c, bool physical_reset_confirmed) {
  if(!physical_reset_confirmed) return false;
  c.state=State::IDLE;c.target=Panel::NONE;c.fault_latched=false;
  return true;
}
} // sg_robot
