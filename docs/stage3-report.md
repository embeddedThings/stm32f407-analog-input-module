# Stage 3 - Timer-Triggered Sampling

| ID | Test type | Condition | Acceptance limit | Measured | Result |
|---|---|---|---|---|---|
| TRG-01 | Integration | Normal load | 1000 +/- 1 received/s | 1000 | PASS |
| TRG-02 | Integration | Normal load | 0 missed/s | 0 | PASS |
| TRG-03 | Stress | Main loop blocked ~17 ms | received + missed = 1000 +/- 1 | 60 + 940/941 | PASS |

Known limitation: results are lost when the main loop is slower than the
sampling period. To be solved with DMA buffering in Stage 4.