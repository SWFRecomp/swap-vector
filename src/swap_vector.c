#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <swap_vector.h>

#define LIKELY(exp) __builtin_expect(exp, true)
#define UNLIKELY(exp) __builtin_expect(exp, false)

#define VAL(type, x) *((type*) x)
#define UP(x) VAL(uintptr_t, x)

#define ENSURE_SIZE(ptr, new_size, capac, elem_size) \
	if (UNLIKELY(new_size >= capac)) \
	{ \
		grow_ptr((char**) &ptr, &capac, elem_size); \
	}

void grow_ptr(char** ptr, size_t* capacity_ptr, size_t elem_size)
{
	char* data = *ptr;
	size_t capacity = *capacity_ptr;
	size_t old_data_size = capacity*elem_size;
	
	char* new_data = malloc(old_data_size << 1);
	
	memmove(new_data, data, old_data_size);
	
	free(data);
	
	*ptr = new_data;
	*capacity_ptr = capacity << 1;
}

void svec_init(SwapVector* v)
{
	v->length = 0;
	v->length_bytes = 0;
	v->arena_capacity = 64*sizeof(uintptr_t);
	v->arena = malloc(v->arena_capacity*sizeof(uintptr_t));
}

void svec_push(SwapVector* v, uintptr_t value)
{
	v->length += 1;
	v->length_bytes += sizeof(uintptr_t);
	ENSURE_SIZE(v->arena, v->length_bytes, v->arena_capacity, 1);
	
	char* this = &v->arena[v->length_bytes - sizeof(uintptr_t)];
	UP(this) = value;
}

uintptr_t svec_at(SwapVector* v, size_t index)
{
	return UP(&v->data[index]);
}

void svec_remove(SwapVector* v, size_t index)
{
	v->length -= 1;
	v->length_bytes -= sizeof(uintptr_t);
	
	if (UNLIKELY(v->length_bytes == 0))
	{
		return;
	}
	
	char* this = &v->arena[v->length_bytes];
	UP(&v->data[index]) = UP(this);
}

void svec_pop(SwapVector* v)
{
	v->length -= 1;
	v->length_bytes -= sizeof(uintptr_t);
}

void print_all(SwapVector* v)
{
	for (size_t i = 0; i < v->length; ++i)
	{
		fprintf(stderr, "(%zu): %zu\n", i, v->data[i]);
	}
	
	fprintf(stderr, "\n");
}

int main()
{
	SwapVector v;
	
	svec_init(&v);
	
	svec_push(&v, 4);
	svec_push(&v, 3);
	svec_push(&v, 6);
	svec_push(&v, 8);
	svec_push(&v, 2);
	svec_push(&v, 7);
	svec_push(&v, 5);
	svec_push(&v, 1);
	
	print_all(&v);
	svec_remove(&v, 0);
	print_all(&v);
	svec_remove(&v, 1);
	print_all(&v);
	svec_remove(&v, 2);
	print_all(&v);
	svec_remove(&v, 4);
	print_all(&v);
	svec_remove(&v, 2);
	print_all(&v);
	svec_remove(&v, 1);
	print_all(&v);
	svec_remove(&v, 0);
	print_all(&v);
	svec_remove(&v, 0);
	print_all(&v);
	
	return 0;
}