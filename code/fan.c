// Standalone reconstruction of the control logic, built for a computer.
// Compile with gcc -std=c11 fan.c -lm -o fan
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

static double celsius(int adc) {
    double resistance = 10000.0 * adc / (4095.0 - adc);
    return 1.0 / (1.0 / 298.15 + log(resistance / 10000.0) / 3977.0) - 273.15;
}

static int update_fan(double temp, int on) {
    // Example thresholds from the earlier main.c screenshot.
    if (temp >= 30.0) return 1;
    if (temp <= 28.0) return 0;
    return on;
}

int main(int argc, char **argv) {
    int example[] = {2048, 1870, 1800, 1870, 2048};
    int count = argc > 1 ? argc - 1 : 5;
    int on = 0;
    for (int i = 0; i < count; ++i) {
        long adc;
        if (argc > 1) {
            char *end;
            adc = strtol(argv[i+1], &end, 10);
            if (*end || adc < 1 || adc > 4094) {
                fprintf(stderr, "Expected ADC counts from 1 to 4094.\n");
                return 1;
            }
        } else adc = example[i];
        double temp = celsius((int)adc);
        on = update_fan(temp, on);
        printf("ADC: %ld | Voltage: %ld mV | Temp: %.1f C | Fan: %s\n",
               adc, adc * 3300 / 4095, temp, on ? "ON" : "OFF");
    }
    return 0;
}
