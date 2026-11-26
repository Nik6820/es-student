#include "telemetry-task/telemetry-task.h"
#include "platform/platform.h"
#include "systime/systime.h"

#include <stddef.h>

#define TELEMETRY_MIN_PERIOD_MS 10

static telemetry_task_callback_t on_record_cb;
static telemetry_state_t state;
static uint32_t period_ms;
static uint64_t last_sample_us;

void telemetry_task_init(telemetry_task_callback_t on_record)
{
    on_record_cb   = on_record;
    state          = TELEMETRY_STATE_IDLE;
    period_ms      = 0;
    last_sample_us = 0;
}

bool telemetry_task_start(uint32_t p)
{
    if (p < TELEMETRY_MIN_PERIOD_MS) {
        return false;
    }

    period_ms      = p;
    last_sample_us = 0;              /* первая запись — на ближайшей итерации */
    state          = TELEMETRY_STATE_RUN;
    return true;
}

void telemetry_task_stop(void)
{
    state = TELEMETRY_STATE_IDLE;
}

void telemetry_task_handle(void)
{
    if (state != TELEMETRY_STATE_RUN) {
        return;
    }

    if (!systime_period_elapsed(&last_sample_us, (uint64_t)period_ms * 1000)) {
        return;
    }

    telemetry_record_t record;
    record.time_us   = systime_us();
    record.voltage_v = platform_voltage_read();
    record.temp_c    = platform_temp_read();

    if (on_record_cb != NULL) {
        on_record_cb(&record);
    }
}

telemetry_state_t telemetry_task_get_state(void)
{
    return state;
}

uint32_t telemetry_task_get_period_ms(void)
{
    return period_ms;
}