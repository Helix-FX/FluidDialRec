#pragma once

#include <cstdint>

int16_t  get_encoder();
void     init_encoder(int a_pin, int b_pin);
// Second quadrature input (e.g. hand wheel) that adds to the same count.
void     init_encoder2(int a_pin, int b_pin);

uint32_t encoder_event_us();
