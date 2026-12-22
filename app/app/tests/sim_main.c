#include <assert.h>
#include <stdio.h>
#include "../app/state_machine.h"

int main(void) {
    node_context_t ctx;
    node_sm_init(&ctx);
    assert(ctx.state == NODE_STATE_INIT);
    assert(ctx.output_enabled == false);

    node_input_t in = {
        .current_ma = 120.0f,
        .warn_threshold_ma = 500.0f,
        .fault_threshold_ma = 1000.0f,
        .fault_ticks = 0,
        .max_fault_ticks = 3,
        .comm_ok = true
    };

    assert(node_sm_step(&ctx, &in) == NODE_STATE_RUN);
    assert(ctx.output_enabled == true);
    assert(ctx.alarm_active == false);

    in.current_ma = 600.0f;
    assert(node_sm_step(&ctx, &in) == NODE_STATE_WARNING);
    assert(ctx.alarm_active == true);

    in.current_ma = 1200.0f;
    assert(node_sm_step(&ctx, &in) == NODE_STATE_RUN);
    assert(node_sm_step(&ctx, &in) == NODE_STATE_RUN);
    assert(node_sm_step(&ctx, &in) == NODE_STATE_FAULT);
    assert(ctx.output_enabled == false);

    in.current_ma = 100.0f;
    assert(node_sm_step(&ctx, &in) == NODE_STATE_RECOVERY);
    assert(node_sm_step(&ctx, &in) == NODE_STATE_RUN);

    printf("All host simulation checks passed.\n");
    return 0;
}
