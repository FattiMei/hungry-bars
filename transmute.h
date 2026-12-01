#ifndef __TRANSMUTE_H__
#define __TRANSMUTE_H__


#include <cstdint>


// this file is meant to be included from the main application
// the implementations must be provided in a separate translation
// unit than the main application such that the optimization is not applied
uint32_t transmute_f32_to_u32(float x);
float transmute_u32_to_f32(uint32_t x);


#endif // __TRANSMUTE_H__

