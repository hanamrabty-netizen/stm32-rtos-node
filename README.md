# stm32-rtos-node

Structured C11 embedded node architecture with a deterministic state machine, clear `app/` vs `drivers/` separation, and host-side simulation.

## Host Simulation (Linux / WSL2)
```bash
cmake -S . -B build
cmake --build build
./build/sim_node
