# Bring-up Report

| | |
|---|---|
| Board | STM32F407G-DISC1 |
| Board ID (MCU UID) | _to be filled from `g_bringup.identity.uid`_ |
| Date | 2026-12-28 |
| Equipment | Multimeter, on-board ST-LINK, STM32CubeIDE |

## Results

| ID | Test | Acceptance limit | Measured | Result |
|---|---|---|---|---|
| BU-01 | Visual inspection | No visible defect | No defect found | PASS |
| BU-02 | Short check, unpowered | Not close to 0 ohm (3V-GND and 5V-GND) | 4.6 kohm / 82 kohm | PASS |
| BU-03a | 3V rail | 2.90 - 3.10 V | 2.93 V | PASS |
| BU-03b | 5V rail | 4.50 - 5.25 V | 4.73 V | PASS |
| BU-04 | MCU device ID | 0x413 | 0x413 | PASS |
| BU-05 | Flash size | 0x0400 (1024 KB) | 0x0400 | PASS |
| BU-06 | Clock tree | 168 / 42 / 84 MHz | As expected | PASS |
| BU-07 | Time base vs. stopwatch | 60 +/- 1 s | - | NOT RUN |

## Notes

- BU-04: repeat as a 32-bit read; automated in the bring-up firmware.
- BU-07: skipped by decision. The HSE frequency is therefore not verified
  against an external reference. Revisit before sampling-rate accuracy is
  specified (Stage 3).

## Gate decision

Conditional pass. Carried-over item: BU-07 (time base).
