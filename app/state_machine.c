#include "state_machine.h"

void node_sm_init(node_context_t *ctx) {
    if (!ctx) return;
    ctx->state = NODE_STATE_INIT;
    ctx->fault_counter = 0;
    ctx->output_enabled = false;
    ctx->alarm_active = false;
}

node_state_t node_sm_step(node_context_t *ctx, const node_input_t *in) {
    if (!ctx || !in) return NODE_STATE_FAULT;

    switch (ctx->state) {
        case NODE_STATE_INIT:
            if (in->comm_ok) {
                ctx->state = NODE_STATE_RUN;
                ctx->output_enabled = true;
                ctx->alarm_active = false;
                ctx->fault_counter = 0;
            }
            break;

        case NODE_STATE_RUN:
            ctx->output_enabled = true;
            ctx->alarm_active = false;
            if (in->current_ma >= in->fault_threshold_ma) {
                ctx->fault_counter++;
                if (ctx->fault_counter >= in->max_fault_ticks) {
                    ctx->state = NODE_STATE_FAULT;
                    ctx->output_enabled = false;
                    ctx->alarm_active = true;
                }
            } else if (in->current_ma >= in->warn_threshold_ma) {
                ctx->state = NODE_STATE_WARNING;
                ctx->alarm_active = true;
            } else {
                ctx->fault_counter = 0;
            }
            break;

        case NODE_STATE_WARNING:
            ctx->output_enabled = true;
            ctx->alarm_active = true;
            if (in->current_ma >= in->fault_threshold_ma) {
                ctx->state = NODE_STATE_FAULT;
                ctx->output_enabled = false;
            } else if (in->current_ma < in->warn_threshold_ma) {
                ctx->state = NODE_STATE_RUN;
                ctx->alarm_active = false;
            }
            break;

        case NODE_STATE_FAULT:
            ctx->output_enabled = false;
            ctx->alarm_active = true;
            if (in->comm_ok && in->current_ma < in->warn_threshold_ma) {
                ctx->state = NODE_STATE_RECOVERY;
                ctx->fault_counter = 0;
            }
            break;

        case NODE_STATE_RECOVERY:
            ctx->output_enabled = false;
            if (in->current_ma < in->warn_threshold_ma && in->comm_ok) {
                ctx->state = NODE_STATE_RUN;
                ctx->output_enabled = true;
                ctx->alarm_active = false;
            } else {
                ctx->state = NODE_STATE_FAULT;
            }
            break;
    }

    return ctx->state;
}

const char *node_sm_state_name(node_state_t state) {
    switch (state) {
        case NODE_STATE_INIT:     return "INIT";
        case NODE_STATE_RUN:      return "RUN";
        case NODE_STATE_WARNING:  return "WARNING";
        case NODE_STATE_FAULT:    return "FAULT";
        case NODE_STATE_RECOVERY: return "RECOVERY";
        default:                  return "UNKNOWN";
    }
}
