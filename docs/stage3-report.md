# Stage 3 - Timer-Triggered Sampling

| ID | Test type | Condition | Acceptance limit | Measured | Result |
|---|---|---|---|---|---|
| TRG-01 | Integration | Normal load | 1000 +/- 1 received/s | 1000 | PASS |
| TRG-02 | Integration | Normal load | 0 missed/s | 0 | PASS |
| TRG-03 | Stress | Main loop blocked ~17 ms | received + missed = 1000 +/- 1 | 60 + 940/941 | PASS |

Known limitation: results are lost when the main loop is slower than the
sampling period. To be solved with DMA buffering in Stage 4.


## Automated driver tests

| ID | Level | Case | Acceptance limit | Measured | Result |
|---|---|---|---|---|---|
| TIM-01 | Driver | 1000 Hz requested | 1000 +/- 2 | 999 | PASS |
| TIM-02 | Driver | 500 Hz requested | 500 +/- 2 | 499 | PASS |
| TIM-03 | Driver | Boundaries 15/16/10000/10001 Hz | Reject/accept/accept/reject | As expected | PASS |
| DADC-01 | Driver | 16 conversions | 0 errors | 0 | PASS |
| DADC-02 | Driver | VDDA from VREFINT | 2850 - 3150 mV | 2921 mV | PASS |
| DADC-03 | Driver | Invalid parameters | ERR_PARAM | As expected | PASS |
| DADC-04 | Driver | Manual read in triggered mode | ERR_BUSY | As expected | PASS |

TRG-01..03 are now automated in `tests/integration/test_trigger.c`.

## Fault injection

| Injected fault | Detected by | Not detected by |
|---|---|---|
| Timer prescaler off by one | TIM-01, TIM-02 | TIM-03 |
| ADC clock disabled | DADC-01, DADC-02, DADC-04 | DADC-03 |
| ADC interrupt disabled | TRG-01, TRG-03 | All driver tests |

Not covered: sampling jitter, ADC noise.