#include "transmute.h"


uint32_t transmute_f32_to_u32(float x) {
	return *((uint32_t*)(&x));
}


float transmute_u32_to_f32(uint32_t x) {
	return *((float*)(&x));
}

