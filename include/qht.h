#ifndef QHT_H
#define QHT_H

#include <libft.h>

#define QHT_MAX_JUMPS 32

#define QHT_ABORT(MES) ((void)ft_dprintf(2, "\nabort: qht: %s: %s: file \"%s\", line %d\n", MES, __func__, __FILE__, __LINE__), abort())

#define DEFINE_QHT(T, KTYPE, VTYPE)                                                            \
typedef struct s_##T {                                                                         \
	VTYPE *varr;                                                                               \
	KTYPE *karr;                                                                               \
	uint8_t *barr;                                                                             \
	uint64_t size;                                                                             \
} T;                                                                                           \
static inline uint64_t T##_hash(KTYPE key)                                                     \
{                                                                                              \
	const uint8_t *p = (uint8_t *)&key;                                                        \
	size_t len = sizeof(key);                                                                  \
    uint64_t hash = 14695981039346656037ULL;                                                   \
    while (len--) {                                                                            \
        hash ^= *p++;                                                                          \
        hash *= 1099511628211ULL;                                                              \
    }                                                                                          \
    return (hash);                                                                             \
}                                                                                              \
static inline bool T##_eq(KTYPE a, KTYPE b)                                                    \
{                                                                                              \
	return (a == b);                                                                           \
}                                                                                              \
static T *T##_create(uint64_t size)                                                            \
{                                                                                              \
	T *htbl = NULL;                                                                            \
	LIBFT_ALLOC(htbl, sizeof(T));                                                              \
	*htbl = (T){0};                                                                            \
	htbl->size = size;                                                                         \
	LIBFT_ALLOC(htbl->varr, htbl->size * sizeof(VTYPE));                                       \
	LIBFT_ALLOC(htbl->karr, htbl->size * sizeof(KTYPE));                                       \
	LIBFT_ALLOCZ(htbl->barr, htbl->size);                                                      \
	return (htbl);                                                                             \
}                                                                                              \
static void T##_init(T *htbl, uint64_t size)                                                   \
{                                                                                              \
	assert(NULL != htbl);                                                                      \
	*htbl = (T){0};                                                                            \
	htbl->size = size;                                                                         \
	LIBFT_ALLOC(htbl->varr, htbl->size * sizeof(VTYPE));                                       \
	LIBFT_ALLOC(htbl->karr, htbl->size * sizeof(KTYPE));                                       \
	LIBFT_ALLOCZ(htbl->barr, htbl->size);                                                      \
}                                                                                              \
static bool T##_has(const T *htbl, KTYPE key)                                                  \
{                                                                                              \
	if (htbl->varr == NULL) return false;                                                      \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) return false;                                                    \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                     \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) return false;                                                \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                 \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get(const T *htbl, KTYPE key)                                                 \
{                                                                                              \
	assert(htbl->size > 0);                                                                    \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                        \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);        \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                    \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);    \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get_or_default(const T *htbl, KTYPE key, VTYPE deflt)                         \
{                                                                                              \
	if (htbl->varr == NULL) return (deflt);                                                    \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) return (deflt);                                                  \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);        \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) return (deflt);                                              \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);    \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_set(const T *htbl, KTYPE key, VTYPE value)                                     \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] != 1) {                                                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	if (T##_eq(htbl->karr[idx], key)) return false;                                            \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] != 1) {                                                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
		if (T##_eq(htbl->karr[idx], key)) return false;                                        \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_reset(const T *htbl, KTYPE key, VTYPE value)                                   \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] != 1 || T##_eq(htbl->karr[idx], key)) {                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] != 1 || T##_eq(htbl->karr[idx], key)) {                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_unset(const T *htbl, KTYPE key)                                                \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (!htbl->barr[idx]) return false;                                                        \
	if (T##_eq(htbl->karr[idx], key)) {                                                        \
		htbl->barr[idx] = 2;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (!htbl->barr[idx]) return false;                                                    \
		if (T##_eq(htbl->karr[idx], key)) {                                                    \
			htbl->barr[idx] = 2;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	return false;                                                                              \
}                                                                                              \
static void	T##_clear(T *htbl)                                                                 \
{                                                                                              \
	LIBFT_FREE(htbl->varr);                                                                    \
	LIBFT_FREE(htbl->karr);                                                                    \
	LIBFT_FREE(htbl->barr);                                                                    \
	*htbl = (T){0};                                                                            \
}                                                                                              \
static void	T##_del(T *htbl)                                                                   \
{                                                                                              \
	LIBFT_FREE(htbl->varr);                                                                    \
	LIBFT_FREE(htbl->karr);                                                                    \
	LIBFT_FREE(htbl->barr);                                                                    \
	LIBFT_FREE(htbl);                                                                          \
}                                                                                              \
static T *T##_clone(T *htbl)                                                                   \
{                                                                                              \
	T *clone = NULL;                                                                           \
	LIBFT_ALLOC(clone, sizeof(T));                                                             \
	*clone = *htbl;                                                                            \
	clone->varr = ft_memdup(htbl->varr, htbl->size * sizeof(VTYPE));                           \
	clone->karr = ft_memdup(htbl->karr, htbl->size * sizeof(KTYPE));                           \
	clone->barr = ft_memdup(htbl->barr, htbl->size);                                           \
	return (clone);                                                                            \
}

/**************************************************************************/
/**************************************************************************/
/**************************************************************************/

#define DEFINE_QHT_H(T, KTYPE, VTYPE, HASH_FUNC, HASH_EQ)                                      \
typedef struct s_##T {                                                                         \
	VTYPE *varr;                                                                               \
	KTYPE *karr;                                                                               \
	uint8_t *barr;                                                                             \
	uint64_t size;                                                                             \
} T;                                                                                           \
static T *T##_create(uint64_t size)                                                            \
{                                                                                              \
	T *htbl = NULL;                                                                            \
	LIBFT_ALLOC(htbl, sizeof(T));                                                              \
	*htbl = (T){0};                                                                            \
	htbl->size = size;                                                                         \
	LIBFT_ALLOC(htbl->varr, htbl->size * sizeof(VTYPE));                                       \
	LIBFT_ALLOC(htbl->karr, htbl->size * sizeof(KTYPE));                                       \
	LIBFT_ALLOCZ(htbl->barr, htbl->size);                                                      \
	return (htbl);                                                                             \
}                                                                                              \
static void T##_init(T *htbl, uint64_t size)                                                   \
{                                                                                              \
	assert(NULL != htbl);                                                                      \
	*htbl = (T){0};                                                                            \
	htbl->size = size;                                                                         \
	LIBFT_ALLOC(htbl->varr, htbl->size * sizeof(VTYPE));                                       \
	LIBFT_ALLOC(htbl->karr, htbl->size * sizeof(KTYPE));                                       \
	LIBFT_ALLOCZ(htbl->barr, htbl->size);                                                      \
}                                                                                              \
static bool T##_has(const T *htbl, KTYPE key)                                                  \
{                                                                                              \
	if (htbl->varr == NULL) return false;                                                      \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) return false;                                                    \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                     \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) return false;                                                \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                 \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get(const T *htbl, KTYPE key)                                                 \
{                                                                                              \
	assert(htbl->size > 0);                                                                    \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                        \
	if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);       \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                    \
		if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);   \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get_or_default(const T *htbl, KTYPE key, VTYPE deflt)                         \
{                                                                                              \
	if (htbl->varr == NULL) return (deflt);                                                    \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] == 0) return (deflt);                                                  \
	if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);       \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] == 0) return (deflt);                                              \
		if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);   \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_set(const T *htbl, KTYPE key, VTYPE value)                                     \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] != 1) {                                                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	if (HASH_EQ(htbl->karr[idx], key)) return false;                                           \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] != 1) {                                                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
		if (HASH_EQ(htbl->karr[idx], key)) return false;                                       \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_reset(const T *htbl, KTYPE key, VTYPE value)                                   \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % htbl->size;                                                          \
	if (htbl->barr[idx] != 1 || HASH_EQ(htbl->karr[idx], key)) {                               \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (htbl->barr[idx] != 1 || HASH_EQ(htbl->karr[idx], key)) {                           \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_unset(const T *htbl, KTYPE key)                                                \
{                                                                                              \
    assert(htbl->size > 0);                                                                    \
    uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % htbl->size;                                                          \
	if (!htbl->barr[idx]) return false;                                                        \
	if (HASH_EQ(htbl->karr[idx], key)) {                                                       \
		htbl->barr[idx] = 2;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % htbl->size;                                                          \
		if (!htbl->barr[idx]) return false;                                                    \
		if (HASH_EQ(htbl->karr[idx], key)) {                                                   \
			htbl->barr[idx] = 2;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	return false;                                                                              \
}                                                                                              \
static void	T##_clear(T *htbl)                                                                 \
{                                                                                              \
	LIBFT_FREE(htbl->varr);                                                                    \
	LIBFT_FREE(htbl->karr);                                                                    \
	LIBFT_FREE(htbl->barr);                                                                    \
	*htbl = (T){0};                                                                            \
}                                                                                              \
static void	T##_del(T *htbl)                                                                   \
{                                                                                              \
	LIBFT_FREE(htbl->varr);                                                                    \
	LIBFT_FREE(htbl->karr);                                                                    \
	LIBFT_FREE(htbl->barr);                                                                    \
	LIBFT_FREE(htbl);                                                                          \
}                                                                                              \
static T *T##_clone(T *htbl)                                                                   \
{                                                                                              \
	T *clone = NULL;                                                                           \
	LIBFT_ALLOC(clone, sizeof(T));                                                             \
	*clone = *htbl;                                                                            \
	clone->varr = ft_memdup(htbl->varr, htbl->size * sizeof(VTYPE));                           \
	clone->karr = ft_memdup(htbl->karr, htbl->size * sizeof(KTYPE));                           \
	clone->barr = ft_memdup(htbl->barr, htbl->size);                                           \
	return (clone);                                                                            \
}

/**************************************************************************/
/**************************************************************************/
/**************************************************************************/

#define DEFINE_QHT_FS(T, KTYPE, VTYPE, SIZE)                                                   \
typedef struct s_##T {                                                                         \
	VTYPE varr[SIZE];                                                                          \
	KTYPE karr[SIZE];                                                                          \
	uint8_t barr[SIZE];                                                                        \
} T;                                                                                           \
static inline uint64_t T##_hash(KTYPE key)                                                     \
{                                                                                              \
	const uint8_t *p = (uint8_t *)&key;                                                        \
	size_t len = sizeof(key);                                                                  \
    uint64_t hash = 14695981039346656037ULL;                                                   \
    while (len--) {                                                                            \
        hash ^= *p++;                                                                          \
        hash *= 1099511628211ULL;                                                              \
    }                                                                                          \
    return (hash);                                                                             \
}                                                                                              \
static inline bool T##_eq(KTYPE a, KTYPE b)                                                    \
{                                                                                              \
	return (a == b);                                                                           \
}                                                                                              \
static void T##_init(T *htbl)                                                                  \
{                                                                                              \
	assert(NULL != htbl);                                                                      \
	ft_memset(htbl->barr, 0, SIZE);                                                            \
}                                                                                              \
static bool T##_has(const T *htbl, KTYPE key)                                                  \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) return false;                                                    \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                     \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) return false;                                                \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return true;                 \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get(const T *htbl, KTYPE key)                                                 \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                        \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);        \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                    \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);    \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get_or_default(const T *htbl, KTYPE key, VTYPE deflt)                         \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) return (deflt);                                                  \
	if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);        \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) return (deflt);                                              \
		if (htbl->barr[idx] == 1 && T##_eq(htbl->karr[idx], key)) return (htbl->varr[idx]);    \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_set(T *htbl, KTYPE key, VTYPE value)                                           \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] != 1) {                                                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	if (T##_eq(htbl->karr[idx], key)) return false;                                            \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] != 1) {                                                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
		if (T##_eq(htbl->karr[idx], key)) return false;                                        \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_reset(T *htbl, KTYPE key, VTYPE value)                                         \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] != 1 || T##_eq(htbl->karr[idx], key)) {                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] != 1 || T##_eq(htbl->karr[idx], key)) {                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_unset(T *htbl, KTYPE key)                                                      \
{                                                                                              \
	uint64_t hash = T##_hash(key);                                                             \
	uint64_t idx = hash % SIZE;                                                                \
	if (!htbl->barr[idx]) return false;                                                        \
	if (T##_eq(htbl->karr[idx], key)) {                                                        \
		htbl->barr[idx] = 2;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (!htbl->barr[idx]) return false;                                                    \
		if (T##_eq(htbl->karr[idx], key)) {                                                    \
			htbl->barr[idx] = 2;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	return false;                                                                              \
}                                                                                              \
static void	T##_clear(T *htbl)                                                                 \
{                                                                                              \
	ft_memset(htbl->barr, 0, SIZE);                                                            \
}                                                                                              \
static void	T##_del(T *htbl)                                                                   \
{                                                                                              \
	LIBFT_FREE(htbl);                                                                          \
}

/**************************************************************************/
/**************************************************************************/
/**************************************************************************/

#define DEFINE_QHT_HFS(T, KTYPE, VTYPE, SIZE, HASH_FUNC, HASH_EQ)                              \
typedef struct s_##T {                                                                         \
	VTYPE varr[SIZE];                                                                          \
	KTYPE karr[SIZE];                                                                          \
	uint8_t barr[SIZE];                                                                        \
} T;                                                                                           \
static void T##_init(T *htbl)                                                                  \
{                                                                                              \
	assert(NULL != htbl);                                                                      \
	ft_memset(htbl->barr, 0, SIZE);                                                            \
}                                                                                              \
static bool T##_has(const T *htbl, KTYPE key)                                                  \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) return false;                                                    \
	if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return true;                    \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) return false;                                                \
		if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return true;                \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get(const T *htbl, KTYPE key)                                                 \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                        \
	if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);       \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) QHT_ABORT("no such key");                                    \
		if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);   \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static VTYPE T##_get_or_default(const T *htbl, KTYPE key, VTYPE deflt)                         \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] == 0) return (deflt);                                                  \
	if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);       \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] == 0) return (deflt);                                              \
		if (htbl->barr[idx] == 1 && HASH_EQ(htbl->karr[idx], key)) return (htbl->varr[idx]);   \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_set(T *htbl, KTYPE key, VTYPE value)                                           \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] != 1) {                                                                \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	if (HASH_EQ(htbl->karr[idx], key)) return false;                                           \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] != 1) {                                                            \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
		if (HASH_EQ(htbl->karr[idx], key)) return false;                                       \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_reset(T *htbl, KTYPE key, VTYPE value)                                         \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (htbl->barr[idx] != 1 || HASH_EQ(htbl->karr[idx], key)) {                               \
		htbl->varr[idx] = value;                                                               \
		htbl->karr[idx] = key;                                                                 \
		htbl->barr[idx] = 1;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (htbl->barr[idx] != 1 || HASH_EQ(htbl->karr[idx], key)) {                           \
			htbl->varr[idx] = value;                                                           \
			htbl->karr[idx] = key;                                                             \
			htbl->barr[idx] = 1;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	QHT_ABORT("max jumps");                                                                    \
}                                                                                              \
static bool T##_unset(T *htbl, KTYPE key)                                                      \
{                                                                                              \
	uint64_t hash = HASH_FUNC(key);                                                            \
	uint64_t idx = hash % SIZE;                                                                \
	if (!htbl->barr[idx]) return false;                                                        \
	if (HASH_EQ(htbl->karr[idx], key)) {                                                       \
		htbl->barr[idx] = 2;                                                                   \
		return true;                                                                           \
	}                                                                                          \
	uint8_t i = 1;                                                                             \
	for (; i < QHT_MAX_JUMPS; i++) {                                                           \
		idx = (idx + 1) % SIZE;                                                                \
		if (!htbl->barr[idx]) return false;                                                    \
		if (HASH_EQ(htbl->karr[idx], key)) {                                                   \
			htbl->barr[idx] = 2;                                                               \
			return true;                                                                       \
		}                                                                                      \
	}                                                                                          \
	return false;                                                                              \
}                                                                                              \
static void	T##_clear(T *htbl)                                                                 \
{                                                                                              \
	ft_memset(htbl->barr, 0, SIZE);                                                            \
}                                                                                              \
static void	T##_del(T *htbl)                                                                   \
{                                                                                              \
	LIBFT_FREE(htbl);                                                                          \
}

#endif
