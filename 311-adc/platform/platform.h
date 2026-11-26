#pragma once

#include <stdbool.h>
#include <stdint.h>


typedef enum {
    PLATFORM_BUTTON_LED,
    PLATFORM_BUTTON_PERIOD,
    PLATFORM_BUTTON_COUNT
} platform_button_t;

void platform_init(void);
void platform_led_set(bool on);
bool platform_button_read(void);
uint64_t platform_time_us(void);

float platform_voltage_read(void);

/* Температура кристалла по встроенному датчику, градусы Цельсия */
float platform_temp_read(void);

/* 3,3 В на GP22 (on = true) или ноль — управление зарядом RC-цепи */
void platform_charge_set(bool on);