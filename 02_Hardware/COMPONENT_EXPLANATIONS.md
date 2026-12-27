# Components from scratch
| Component | What it does | Why here |
|---|---|---|
| PV module | Converts incident sunlight to DC electricity | Device under test |
| ESP32 | Microcontroller reads inputs, processes data, controls outputs; Wi-Fi on suitable variant | Local diagnosis and logging |
| OLED SPI | Small monochrome local display; clock, data, reset, data/command | Show status without phone or internet |
| LDR | Resistance changes with illumination; divider converts to analog voltage | Relative light reference, not calibrated irradiance |
| Current/voltage interface | Measures electrical output via rated sensing circuit | Calculate watts = volts × amps |
| Surface temperature probe | Measures temperature at attachment point | Account for thermal effects; cannot image hotspots |
| Known resistor/load | Draws controlled current from module | Repeatable comparison of healthy and fault conditions |
| Buzzer | Audible warning (active self-oscillating or passive requiring waveform) | Local alert with verified driver |
| Amplifier/speaker | Amplifier drives speaker current from dedicated supply | Future voice alert, only after electrical compatibility |
| USB supply | Powers controller independently | Prevent controller brownout when PV output falls |
| Dashboard | Visualizes time series and fault events | Remote or offline review |
