# Code index
- OLED_Test: user-reported mapping reproduced; Arduino build/upload not independently tested.
- Component_Tests/LDR_Test: provisional GPIO34; requires confirmed board and safe signal.
- Component_Tests/Buzzer_Test: provisional GPIO25 active-high driver; verify type first.
- Component_Tests/Speaker_Test_Notes: waiting on amplifier identification.
- Diagnostic_Demo: synthetic state machine, C++ portable rule core, no physical sensors.
- Project_Firmware: future live code, gated on hardware specs/calibration.
Desktop testing from this folder: `g++ -std=c++11 -Wall -Wextra -pedantic host_tests/test_diagnosis.cpp -o test_diagnosis && ./test_diagnosis`. Windows use installed C++ compiler or WSL. Arduino IDE: open each sketch in its matching folder; select exact board/port; install OLED libraries as needed. No Arduino CLI or actual board accessed in repository creation.

## Host verification
From the repository root (Linux, macOS, or WSL with a C++ compiler):
```bash
g++ -std=c++11 -Wall -Wextra -Werror -pedantic 03_ESP32_Firmware/host_tests/test_diagnosis.cpp -o /tmp/solarguard-test
/tmp/solarguard-test
python -m unittest discover -s 04_AI_Machine_Learning/tests -v
```
The portable state engine tests persistence, recovery, hysteresis, low-light
gating, thermal flags, invalid inputs, missing calibration and numeric overflow.
They are not ESP32 compilation or measurements. Python baseline tests need NumPy.
