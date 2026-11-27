#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "pfs.h"

void mtp_propval_init(struct mtp_propval *v)
{
	v->type = 0;
	v->size = 0;
	v->count = 0;
}

int mtp_propval_free(struct mtp_propval *v)
{
	if (v == NULL)
		return 24;
	switch (v->type) {
	case 0x4001:
	case 0x4002:
	case 0x4003:
	case 0x4004:
	case 0x4005:
	case 0x4006:
	case 0x4007:
	case 0x4008:
	case 0x4009:
	case 0x400a:
		free(v->u.arr);
		break;
	case 0xffff:
		free(v->u.str);
		break;
	}
	mtp_propval_init(v);
	return 0;
}

int mtp_propval_copy(struct mtp_propval *dst, struct mtp_propval *src)
{
	int hr = 0;

	if (dst == NULL || src == NULL)
		return 24;
	mtp_propval_free(dst);
	dst->type = src->type;
	dst->size = src->size;
	dst->count = src->count;
	switch (src->type) {
	case 0x4001:
	case 0x4002:
	case 0x4003:
	case 0x4004:
	case 0x4005:
	case 0x4006:
	case 0x4007:
	case 0x4008:
	case 0x4009:
	case 0x400a:
		if ((unsigned long long)src->size * src->count > 0xffffffffULL) {
			hr = 25;
			break;
		}
		dst->u.arr = NULL;
		dst->u.arr = malloc(src->size * src->count);
		if (dst->u.arr == NULL)
			hr = 26;
		else
			memcpy(dst->u.arr, src->u.arr, src->size * src->count);
		break;
	case 0xffff: {
		unsigned n = wcslen(src->u.str) + 1;

		dst->u.str = NULL;
		dst->u.str = malloc(n * sizeof(wchar_t));
		if (dst->u.str == NULL)
			hr = 26;
		else
			wcscpy(dst->u.str, src->u.str);
		break;
	}
	default:
		memcpy(&dst->u, &src->u, src->size);
		break;
	}
	return hr;
}

int mtp_propval_set_type(struct mtp_propval *v, unsigned short type, unsigned count)
{
	switch (type) {
	case 1:
	case 2:
		v->type = type;
		v->size = 1;
		v->count = 1;
		break;
	case 5:
	case 6:
		v->type = type;
		v->size = 4;
		v->count = 1;
		break;
	case 7:
	case 8:
		v->type = type;
		v->size = 8;
		v->count = 1;
		break;
	case 9:
	case 10:
		v->type = type;
		v->size = 16;
		v->count = 1;
		break;
	case 0x4001:
	case 0x4002:
		v->type = type;
		v->size = 1;
		v->count = count;
		break;
	case 0x4003:
	case 0x4004:
		v->type = type;
		v->size = 2;
		v->count = count;
		break;
	case 0x4005:
	case 0x4006:
		v->type = type;
		v->size = 4;
		v->count = count;
		break;
	case 0x4007:
	case 0x4008:
		v->type = type;
		v->size = 8;
		v->count = count;
		break;
	case 0x4009:
	case 0x400a:
		v->type = type;
		v->size = 16;
		v->count = count;
		break;
	case 3:
	case 4:
	case 0xffff:
		v->type = type;
		v->size = 2;
		v->count = 1;
		break;
	}
	return 0;
}
