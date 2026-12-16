# Testing the STM32 fan controller

**Igor Subbotin**

## What I built

I wanted to see whether I could use the voltage divider from my earlier project to control a fan. I replaced the lower resistor with a thermistor so the divider voltage would change with temperature.

[Top view](../photos/wiring.jpg) · [Component close-up](../photos/components.jpg) · [Circuit diagram](circuit.png)

The STM32 reads PA0 with a 12-bit ADC. I used a separate 12 V supply for the fan and connected its return to the board ground. PA5 drives the MOSFET gate through a resistor. The pull-down holds the gate low when the pin is undriven. The diode sits across the fan with its striped end toward +12 V.

## From ADC counts to temperature

I used a 10 kΩ fixed resistor and a thermistor rated at 10 kΩ at 25 °C. With the divider and ADC using the same voltage reference, I calculated thermistor resistance from the ADC count.

```text
R = 10000 × ADC / (4095 − ADC)
T (°C) = 1 / (1 / 298.15 + ln(R / 10000) / 3977) − 273.15
```

For example, an ADC reading of 2087 gives about 10.39 kΩ and 24.1 °C. During a room-temperature check, the thermometer showed 24.0 °C and the terminal displayed 24.1 to 24.3 °C. The [24.9 °C photograph](../photos/thermometer.jpg) comes from a separate check.

## How I tested the switch

I used PuTTY to monitor the ADC count, calculated voltage, temperature and fan command. As the sensor cooled, the command stayed ON through reading 19. At reading 20 it changed to OFF. The display rounded temperatures to one decimal place, so the video alone cannot establish the exact programmed thresholds.

| Check | Reading |
| --- | ---: |
| Supply without the fan | 12.31 V |
| Supply with the fan running | 12.30 V |
| Running current | 42 mA |
| [Low control reading](../photos/low.jpg) | 2.4 mV |
| [High control reading](../photos/high.jpg) | 3.258 V |

The supply dropped by 0.01 V under load. I calculated the fan's electrical input power as 12.30 V × 0.042 A = 0.5166 W. The two control readings describe the voltage between the meter probes. The photos do not establish both probe connections well enough to identify them as gate-to-source measurements.

## What I learned

The same temperature can give two different fan commands. On the way up, the fan waits for the upper threshold. On the way down, it keeps running until it reaches the lower one. This is why my program saves the previous fan state between readings.

In a separate test I saw abrupt temperature jumps. I did not establish the cause. For a repeat test I would log timestamps and raw ADC counts alongside a second thermometer reading to help distinguish temperature changes from electrical noise.

[Back to project](../README.md)
