# STM32 Temperature-Controlled Fan

**Igor Subbotin**

I built a circuit that turns a 12 V fan on when a thermistor warms up and turns it off as the sensor cools. I wrote the control logic in C and used PuTTY to watch the temperature and fan command change together. The fan drew 42 mA at 12.30 V.

![STM32 board, breadboard and 12 V fan](photos/overview.jpg)

## Parts

STM32 NUCLEO-F446RE board, 10 kΩ NTC thermistor, 10 kΩ resistor, N-channel MOSFET, 100 Ω gate resistor, 100 kΩ pull-down resistor, 1N5819 diode, 12 V fan, 12 V adapter, breadboard and jumper wires.

I used a Klein MM420 multimeter and a digital thermometer for the checks.

## Circuit diagram

![Thermistor divider on PA0 and low-side fan switch on PA5](docs/circuit.png)

The thermistor and the 10 kΩ resistor form a voltage divider. As the thermistor warms up, its resistance drops and the voltage at PA0 falls. PA5 controls the MOSFET, which switches the fan's connection to ground.

## Files

- [Report](docs/report.md) — how I built and tested the circuit
- [C example](code/fan.c) — temperature calculation and fan control for a computer
- [Measurements](data/measurements.csv) — voltage, current and calculated power
- [UART readings](data/cooling.csv) — 23 readings from the cooling test
- [Photos](photos/) — wiring, thermometer and meter readings
- [Demo video](demo.mp4) — fan startup and shutdown

## Run

To try the control logic on a computer with GCC, open a terminal in the project folder and run the following commands in Windows PowerShell.

```powershell
gcc -std=c11 code/fan.c -o fan.exe -lm
.\fan.exe
```

To try your own 12-bit ADC readings, pass them in order.

```powershell
.\fan.exe 2048 1870 1800 1870 2048
```

The example starts with the fan off. It uses the 30 °C on and 28 °C off settings from an earlier version. This is a reconstruction of the calculation and switching logic. The original STM32CubeIDE project is not included.

## Results

The supply measured 12.31 V with no load and 12.30 V with the fan running. Using the running current of 42 mA, I calculated an input power of about **0.52 W**.

In the video, the fan was still running as the sensor cooled through 28 °C. The first OFF reading appeared at **26.0 °C**. I changed the thresholds between tests, so the example above switches off earlier during cooling.

## Notes

- I used separate on and off temperatures to keep small fluctuations from repeatedly switching the fan.
- The UART output shows the command sent to the switch. I did not measure fan speed.
- The thermometer check was a room-temperature comparison. It does not establish accuracy across the full range.

## Graph

![Displayed temperature fell from 29.8 to 25.9 degrees Celsius. The first OFF command was reading 20.](docs/cooling.png)

I copied these readings from the terminal in the video. The horizontal axis shows their order because the terminal did not record timestamps.

## Demonstration

[Watch the full 55-second demo with audio or download the MP4](demo.mp4)

The fan starts with the green indicator on the board. Near the end, PuTTY shows the command change to OFF and the camera returns to the stopped fan.
