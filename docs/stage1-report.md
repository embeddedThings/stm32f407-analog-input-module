# Stage 1A - Single Channel Polling

| ID | Test | Acceptance limit | Measured | Result |
|---|---|---|---|---|
| ADC-01 | Input at GND | raw < 20 | 0 - 8 | PASS |
| ADC-02 | Mid-scale accuracy vs. multimeter | +/- 30 mV | 1465 mV vs. 1460 mV (+5 mV) | PASS |

VDDA used for conversion: 2930 mV (measured with multimeter).

## Stage 1B - Sampling time vs. source impedance

Before each reading the sampling capacitor was discharged by converting a
grounded channel (PA2). Input voltage was constant.

| Source | 480 cycles | 84 cycles | 3 cycles |
|---|---|---|---|
| 50 kohm | 1460 mV | 1438 mV (-1.5 %) | 997 mV (-32 %) |
| Potentiometer only | reference | - | small drop, value not recorded |
| 50 kohm + 10 nF at the pin | reference | - | no drop visible within noise |

Conclusion: too short a sampling time causes a wrong reading without any error
flag. Decision: use 480 cycles, and place a capacitor at the pin for
high-impedance sensors.