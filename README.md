# STM32F407 Analog Input Module

Bare-metal (no HAL) analog acquisition firmware for the STM32F407G-DISC1
board, built up in stages towards a multi-channel industrial analog input module.

## Layers

| Folder | Responsibility |
|---|---|
| `drivers/` | Register-level drivers (clock, GPIO, SysTick, DWT, ADC) |
| `board/` | Pin mapping |
| `measurement/` | Hardware-independent conversion and signal processing |
| `app/` | Application logic |
| `config/` | Project settings |
| `tests/bringup/` | Board bring-up firmware (own `main`, shares the drivers) |
| `tests/drivers/` | Driver tests, each driver alone |
| `tests/integration/` | Integration tests, drivers working together |
| `docs/` | Test reports |

## Wiring

| Potentiometer (10k) | Board |
|---|---|
| End 1 | 3V |
| Wiper | PA1 (ADC1_IN1) |
| End 2 | GND |

PA1 is not 5 V tolerant in analog mode.

## Status

- [x] Stage 0: board bring-up ([report](docs/bringup-report.md))
- [x] Stage 1: single-channel polling
- [x] Stage 2: supply compensation ekle
