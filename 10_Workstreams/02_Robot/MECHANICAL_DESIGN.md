# Custom four-wheel, rail-free robot: mechanical design gate
**Decision 2026-12-27:** New independent chassis, not an RC car and not fixed rails. **No physical design approved or tested.**

```
 TOP VIEW (not to scale; aisles need measurement)
    P01             P02             P03
 [ PV frame ]    [ PV frame ]    [ PV frame ]
  ID-01 marker    ID-02 marker    ID-03 marker
 ========= marked floor path ===================
    O-----------------------------O
    |  battery low / ESP32 / IMU  |   Robot deck
    O-----------------------------O
    [retracted compliant microfiber cleaning head]
 ===================== route =========== [DOCK]
```
Robot wheels remain on load-bearing floor/aisle, not on PV glass. The projected pad may contact safe intact PV glass only after safe dummy-board validation. If panel is high/steep/wide, a short on-board arm cannot reach its far edge; do not claim whole-panel coverage.

## Geometric checks to complete before actuator selection
Record panel active width W and length L, tilt, height above floor, near/far edge reach, frame lips, gaps, floor aisle width and travel length for **all three panels**. Record robot track T, wheelbase D, axle clearance, mass m, COM height h, forward/side offset of tool, pad effective swept width B, and overlap. For a straight rectangular tool swept in parallel passes, longitudinal sweeps must cover the full active length and transverse reachable positions must cover all active width. With fraction overlap f, step ≤ B(1-f), and the number of parallel sweeps is 1 if W≤B, else 1+ceil((W-B)/(B(1-f))). This counts theoretical passes, not physical feasibility. For single-pass full-width tool require **effective** pad width at least W and contact across the full length and corners; frame avoidance and pressure variations remain to be tested. Reject a design that cannot reach all corners.

## Mechanical stability checks
For centered mass on level flat support and no external contact, approximate geometric tip slope: tan(theta_cross)=T/(2h), tan(theta_long)=D/(2h). **These are not certified safe limits** and degrade with shifted COM, dynamics, and an extended pad. Evaluate worst-case arm lateral moment from the pad normal/contact force × lever distance, motor torque and snag load; keep COM and resultant force inside wheel support polygon with conservative margin. Measure wheel unloading, ground clearance and pad pressure. MPU6050 cannot independently guarantee stability or localization.

## Microfiber head constraints
Lift/retract mechanically during turns, navigation, docking, estop and loss of position. Use an end-switch proving 'up' and a separate 'down' or limited-force confirmation. Choose compliant, replaceable microfiber; no rigid hard edge touching glass, no wet or abrasive cleaning. A narrow pad on a non-laterally-traversing rover will leave strips; it is not a full-panel solution.

## Evidence sheet
| Criterion | P01 | P02 | P03 |
|---|---|---|---|
| W × L active glass (mm) | UNKNOWN | UNKNOWN | UNKNOWN |
| Height/tilt and frame access | UNKNOWN | UNKNOWN | UNKNOWN |
| Reach every edge/corner | UNTESTED | UNTESTED | UNTESTED |
| Witness-grid full coverage on exact-size dummy | UNTESTED | UNTESTED | UNTESTED |
| No scratching / uniform bounded force | UNTESTED | UNTESTED | UNTESTED |
| No tipping or wheel lift under worst load | UNTESTED | UNTESTED | UNTESTED |

**First incomplete task:** geometry and aisle survey. Do not buy motors, servos, drivers or a battery before sizing.
