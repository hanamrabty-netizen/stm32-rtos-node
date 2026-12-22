#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    NODE_STATE_INIT = 0,
    NODE_STATE_RUN,
    NODE_STATE_WARNING,
    NODE_STATE_FAULT,
    NODE_STATE_RECOVERY
} node_state_t;

typedef struct {
    float current_ma;
    float warn_threshold_ma;
    float fault_threshold_ma;
    uint32_t fault_ticks;
    uint32_t max_fault_ticks;
    bool comm_ok;
} node_input_t;

typedef struct {
    node_state_t state;
    uint32_t fault_counter;
    bool output_enabled;
    bool alarm_active;
} node_context_t;

void node_sm_init(node_context_t *ctx);
node_state_t node_sm_step(node_context_t *ctx, const node_input_t *in);
const char *node_sm_state_name(node_state_t state);

#endif
