#include <stddef.h>
#include <stdlib.h>

#ifndef STG_DS_VECTOR_H
#define STG_DS_VECTOR_H

typedef struct {
	size_t capacity;
	size_t start_index;
	size_t end_index;
} VecHeader;

#define __stg_vecsize(vec)					\
	((vec)->header.end_index - (vec)->header.start_index)

#define __stg_vecrelocate(vec)													\
	(memmove((vec)->items, (vec)->items + (vec)->header.start_index, sizeof(*(vec)->items) * __stg_vecsize((vec))), 1)

#define __stg_vecgrow(vec) (																\
	(vec)->items = realloc((vec)->items, (vec)->header.capacity > 0 ? sizeof(*(vec)->items) * (vec)->header.capacity * 2 : sizeof(*(vec)->items)),	\
			(vec)->header.end_index = __stg_vecsize((vec)),											\
			(vec)->header.start_index = 0,													\
			(vec)->header.capacity = 0 != (vec)->header.capacity ? (vec)->header.capacity * 2 : 1,						\
			1																\
)

#define __stg_vecputend(vec, item)				\
	((vec)->items[(vec)->header.end_index++] = (item), 1)

#define stg_vecdef(item_type, type_name)	\
	typedef struct {			\
		VecHeader header;		\
		item_type *items;		\
	} type_name

#define stg_vecget(vec, index, dest)				\
	(!((vec) && ((index) <= __stg_vecsize(vec)))		\
		? 0						\
		: (*(dest) = ((vec)->items[(index)]), 1))

#define stg_vecalloc(vec, initial_capacity)											\
	((vec)->items = malloc((initial_capacity) * sizeof(*((vec)->items))),							\
		((vec)->header.start_index = 0), ((vec)->header.end_index = 0), ((vec)->header.capacity = initial_capacity), 1)

#define stg_vecpush(vec, item)										\
	(((vec)->header.capacity <= (vec)->header.end_index)						\
		? (__stg_vecrelocate((vec)), __stg_vecgrow((vec)), __stg_vecputend((vec), (item)), 1)	\
		: (__stg_vecputend((vec), (item))), 1)

#define stg_vecfree(vec)					\
	(vec)							\
		? (free((vec)->items), (vec)->items = NULL, 1)	\
		: 0

#define __stg_vechalve(vec)												\
	((vec) && (((vec)->items = realloc((vec)->items, sizeof(*(vec)->items) * (vec)->header.capacity / 2), 1)))

#define stg_vecremlast(vec, dest) (													\
	((vec) && __stg_vecsize((vec)) > 0) ? (*(dest) = (vec)->items[--(vec)->header.end_index], 1) : 0,					\
	((vec) && __stg_vecsize((vec)) < (vec)->header.capacity / 2 ? (__stg_vechalve((vec)), (vec)->header.capacity /= 2, 1) : 0)	\
)

#define stg_vecgetcap(vec)			\
	((vec) ? (vec)->header.capacity : -1)	

#define stg_vecpop(vec, dest) (											\
	((vec) && __stg_vecsize((vec)) > 0 ? (*(dest) = (vec)->items[(vec)->header.start_index++], 1) : 0),	\
	((vec) && __stg_vecsize((vec)) < (vec)->header.capacity / 2						\
		? (__stg_vecrelocate((vec)), __stg_vechalve((vec)), (vec)->header.capacity /= 2, 1)		\
		: 0)												\
)

#define stg_vecremat(vec, index, dest) (												\
	((vec) && __stg_vecsize((vec)) > index ? (*(dest) = (vec)->items[(vec)->header.start_index + index], 1) : 0),			\
	((vec) && memmove(														\
		(vec)->items + (vec)->header.start_index + index,									\
		(vec)->items + (vec)->header.start_index + index + 1,									\
		__stg_vecsize((vec)) - index + 1), 1),											\
	((vec) && (vec)->header.end_index--, 1),												\
	((vec) && __stg_vecsize((vec)) < (vec)->header.capacity / 2 ? (__stg_vechalve((vec)), (vec)->header.capacity /= 2, 1) : 1)	\
)

#ifdef STG_DS_IMPL

#endif

#endif
