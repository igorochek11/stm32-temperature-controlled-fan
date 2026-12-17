# STM32 Temperature-Controlled Fan

**Igor Subbotin**

I built a circuit that turns a 12 V fan on when a thermistor warms up and turns it off as the sensor cools. I wrote the control logic in C and used PuTTY to watch the temperature and fan command change together. The fan drew 42 mA at 12.30 V.

![STM32 board, breadboard and 12 V fan](photos/overview.jpg)

## Parts

- STM32 NUCLEO-F446RE board
- Vishay NTCLE100E3103JB0, 10 kΩ NTC thermistor, B = 3977 K
- 10 kΩ fixed resistor
- Microchip TN0702N3-G N-channel MOSFET
- 100 Ω gate resistor and 100 kΩ gate pulldown resistor
- 1N5819 protection diode
- Sunon MF40101V2-1000U-A99 fan, 12 V, 40 mA
- 12 V power adapter
- Breadboard and jumper wires
- Klein MM420 multimeter
- ThermoWorks ThermoPop 2 reference thermometer

## Circuit diagram

![Thermistor divider on PA0 and low-side fan switch on PA5](docs/circuit.png)

The thermistor and the 10 kΩ resistor form a voltage divider. As the thermistor warms up, its resistance drops and the voltage at PA0 falls. PA5 controls the MOSFET, which switches the fan's connection to ground.

## Files

- [Report](docs/report.md) — how I built and tested the circuit
- [Firmware](code/main.c) — STM32CubeIDE code: ADC reading, temperature calculation, fan control and UART output
- [STM32CubeMX configuration](code/STM32_Blink.ioc) — pin assignments and peripheral settings
- [Measurements](data/measurements.csv) — voltage, current and calculated power
- [UART readings](data/cooling.csv) — 23 readings from the cooling test
- [Photos](photos/) — wiring, thermometer and meter readings
- [Demo video](demo.mp4) — fan startup and shutdown

## Results

The fan turns on at 28 °C and off at 26 °C. In the demo video it switched on between 27.7 °C and 28.6 °C as the sensor warmed. In the cooling test it stayed on down to 26.1 °C and turned off at 26.0 °C.

The supply measured 12.31 V with no load and 12.30 V with the fan running. The fan drew 42 mA, so its input power was about 0.52 W.

## Notes

- I used separate on and off temperatures to keep small fluctuations from repeatedly switching the fan.
- The UART output shows the command sent to the switch.
- The STM32 temperature reading was compared with a reference thermometer at room temperature.

## Graph

![Displayed temperature fell from 29.8 to 25.9 degrees Celsius. The first OFF command was reading 20.](docs/cooling.png)

I copied these readings from the terminal in the video. The horizontal axis shows their order because the terminal did not record timestamps.

## Demonstration

[Watch the full 55-second demo with audio or download the MP4](demo.mp4)

The fan starts with the green indicator on the board. Near the end, PuTTY shows the command change to OFF and the camera returns to the stopped fan.
