#pragma once

#include <stdint.h>

typedef struct
{
	union
	{
		char* restrict arena;
		uintptr_t* data;
	};
	size_t length;
	size_t length_bytes;
	size_t arena_capacity;
} SwapVector;

void svec_init(SwapVector* m);
void svec_push(SwapVector* m, uintptr_t value);
uintptr_t svec_at(SwapVector* m, size_t index);
void svec_remove(SwapVector* m, size_t index);
void svec_pop(SwapVector* m);