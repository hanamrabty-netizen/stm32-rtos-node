# Architecture — stm32-rtos-node

## Layers
- `app/`: Deterministic C11 state machine and control logic (no RTOS or HAL calls).
- `drivers/`: Hardware abstraction and peripheral drivers (STM32 HAL/LL, CAN/UART).
- `tests/`: Host-side simulation and unit tests compiled with `gcc`/`clang`.

## State Transitions
`INIT` -> `RUN` <-> `WARNING` -> `FAULT` -> `RECOVERY` -> `RUN`
