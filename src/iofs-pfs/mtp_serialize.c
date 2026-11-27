#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "pfs.h"

#define MTP_CHK(hr)	do { if ((hr) != 0) goto out; } while (0)

static int mtp_utf16_to_wcs(const unsigned char *src, int n, wchar_t *dst)
{
	unsigned hi = 0;
	int left = n;
	int swap;
	unsigned c;

	n = 0;
	swap = 0;
	while (left-- != 0 && (c = src[0] | src[1] << 8) != 0) {
		src += 2;
		if (c == 0xfeff)
			swap = 0;
		else if (c == 0xfffe)
			swap = 1;
		else {
			if (swap)
				c = ((c >> 8) & 0xff) | ((c & 0xff) << 8);
			if ((c & 0xfc00) == 0xd800)
				hi = ((c & 0x3ff) << 10) + 0x10000;
			else {
				if ((c & 0xfc00) == 0xdc00) {
					if (hi == 0)
						continue;
					c = hi + (c & 0x3ff);
				}
				hi = 0;
				*dst++ = c;
				n++;
			}
		}
	}
	*dst = 0;
	return n;
}

static wchar_t *mtp_utf16_dup(const unsigned char *src, unsigned n)
{
	wchar_t *d;

	if ((unsigned long long)n + 1 > 0xffffffffULL || (unsigned long long)(n + 1) * sizeof(wchar_t) > 0xffffffffULL)
		return NULL;
	d = malloc((n + 1) * sizeof(wchar_t));
	if (d != NULL)
		mtp_utf16_to_wcs(src, n, d);
	return d;
}

int mtp_scalar_write(void **p, unsigned size, void *src)
{
	memcpy(*p, src, size);
	src = *p;
	src = (char *)src + size;
	*p = src;
	return 0;
}

int mtp_string_write(void **p, unsigned len, const wchar_t *s)
{
	int hr = 0;
	unsigned n;
	unsigned cch;
	unsigned i;
	unsigned char *d;

	if (p == NULL || *p == NULL || s == NULL || len == 0)
		return 24;
	n = wcslen(s);
	if (n == 0) {
		*(*(unsigned char **)p)++ = n;
	} else {
		cch = n + 1;
		if (cch > 0xff) {
			hr = 6;
			goto out;
		}
		*(*(unsigned char **)p)++ = cch;
		if (len < cch * 2 + 1) {
			hr = 18;
			goto out;
		}
		d = *p;
		for (i = 0; i < cch; i++) {
			d[0] = s[i];
			d[1] = s[i] >> 8;
			d += 2;
		}
		*p += cch * 2;
	}
out:
	return hr;
}

int mtp_array_write(void **p, unsigned len, unsigned elemsize, unsigned count, void *arr)
{
	int hr = 0;

	if (p == NULL || arr == NULL)
		return 24;
	if (count * elemsize + 4 > len) {
		hr = 18;
		goto out;
	}
	if (count * elemsize + 4 < count * elemsize) {
		hr = 25;
		goto out;
	}
	mtp_scalar_write(p, 4, &count);
	memcpy(*p, arr, elemsize * count);
	*p += elemsize * count;
out:
	return hr;
}

int mtp_string_read(void **p, unsigned len, wchar_t **s)
{
	int hr = 0;
	unsigned n;
	unsigned char *d;
	unsigned char *q;

	if (p == NULL || *p == NULL || s == NULL || len == 0)
		return 24;
	q = *p;
	n = *q;
	d = q + 1;
	if (n * 2 + 1 > len) {
		hr = 6;
		goto out;
	}
	*s = mtp_utf16_dup(d, n);
	if (*s == NULL) {
		hr = 26;
		goto out;
	}
	*p += n * 2 + 1;
out:
	return hr;
}

static int mtp_propval_read_array(void **p, unsigned len, unsigned short type, struct mtp_propval *v);

int mtp_propval_read(void **p, unsigned len, unsigned short type, struct mtp_propval *v)
{
	int hr;

	if (p == NULL || *p == NULL || len == 0 || v == NULL)
		return 24;
	mtp_propval_init(v);
	if (type == 0xffff) {
		mtp_propval_set_type(v, type, 0);
		hr = mtp_string_read(p, len, &v->u.str);
		if (hr != 0)
			return hr;
	} else if (type & 0x4000) {
		hr = mtp_propval_read_array(p, len, type, v);
		if (hr != 0)
			return hr;
	} else {
		mtp_propval_set_type(v, type, 0);
		if (len < v->size)
			return 6;
		hr = mtp_scalar_read(p, v->size, v->size, &v->u);
	}
	return hr;
}

static int mtp_propval_read_array(void **p, unsigned len, unsigned short type, struct mtp_propval *v)
{
	int hr = 0;
	unsigned n = 0;
	unsigned size;

	if (p == NULL || v == NULL || type == 0)
		return 24;
	v->u.arr = NULL;
	if (len <= 3) {
		hr = 6;
		goto out;
	}
	mtp_scalar_read(p, 4, 4, &n);
	mtp_propval_set_type(v, type, n);
	size = v->size;
	if (size * n + 4 > len) {
		hr = 6;
		goto out;
	}
	if (size * n + 4 < size * n) {
		hr = 25;
		goto out;
	}
	if ((unsigned long long)n * size > 0xffffffffULL) {
		hr = 25;
		goto out;
	}
	v->u.arr = malloc(n * size);
	if (v->u.arr == NULL) {
		hr = 26;
		goto out;
	}
	memcpy(v->u.arr, *p, n * size);
	*p += n * size;
out:
	if (hr != 0 && v->u.arr != NULL) {
		free(v->u.arr);
		v->u.arr = NULL;
	}
	return hr;
}

int mtp_propval_array_read(void **p, unsigned len, unsigned short type, struct mtp_propval **vals, int *n)
{
	int hr = 0;
	int i;
	char *end;

	if (p == NULL || *p == NULL || len == 0 || vals == NULL || n == NULL)
		return 24;
	*vals = NULL;
	end = (char *)*p + len;
	mtp_scalar_read(p, 2, 2, n);
	*vals = malloc(*n * sizeof(struct mtp_propval));
	if (*vals == NULL) {
		hr = 26;
		goto out;
	}
	for (i = 0; i < *n; i++)
		mtp_propval_init(&(*vals)[i]);
	for (i = 0; i < *n; i++) {
		hr = mtp_propval_read(p, end - (char *)*p, type, &(*vals)[i]);
		if (hr != 0)
			goto out;
	}
out:
	if (hr != 0 && *vals != NULL) {
		for (i = 0; i < *n; i++)
			mtp_propval_free(&(*vals)[i]);
		free(*vals);
	}
	return hr;
}

int mtp_propval_size(struct mtp_propval *v, unsigned *size)
{
	unsigned sz;
	unsigned n;

	if (v == NULL || size == NULL)
		return 24;
	*size = 0;
	sz = v->size;
	if (v->type == 0xffff) {
		n = wcslen(v->u.str);
		if (n == 0)
			*size = 1;
		else
			*size = (n + 1) * 2 + 1;
	} else if (v->type & 0x4000) {
		unsigned c = v->count;

		*size = c * sz + 4;
	} else
		*size = sz;
	return 0;
}

int mtp_propval_write(void **p, unsigned len, struct mtp_propval *v)
{
	int hr = 0;

	if (p == NULL || *p == NULL || len == 0 || v == NULL)
		return 24;
	if (v->type == 0xffff) {
		hr = mtp_string_write(p, len, v->u.str);
		if (hr != 0)
			goto out;
	} else if (v->type & 0x4000) {
		hr = mtp_array_write(p, len, v->size, v->count, v->u.arr);
		if (hr != 0)
			goto out2;
	} else
		mtp_scalar_write(p, v->size, &v->u);
	return hr;
out:
	return hr;
out2:
	return hr;
}

int mtp_scalar_read(void **p, unsigned size, unsigned dstsize, void *dst)
{
	void *q;

	memset(dst, 0, dstsize);
	q = *p;
	memcpy(dst, q, size);
	q = *p;
	q = (char *)q + size;
	*p = q;
	return 0;
}

int mtp_array_read(void **p, unsigned len, unsigned elemsize, unsigned memsize, void **arr, unsigned *count)
{
	unsigned n;
	int hr = 0;
	unsigned i;

	if (p == NULL || *p == NULL || len <= 3 || elemsize == 0 || memsize == 0 || arr == NULL || count == NULL)
		return 24;
	*arr = NULL;
	mtp_scalar_read(p, 4, 4, &n);
	if (n > 0xffffff || len <= 3) {
		hr = 25;
		goto out;
	}
	if (n > (len - 4) / elemsize) {
		hr = 25;
		goto out;
	}
	if ((unsigned long long)n * memsize > 0xffffffffULL) {
		hr = 25;
		goto out;
	}
	*arr = malloc(n * memsize);
	if (*arr == NULL) {
		hr = 26;
		goto out;
	}
	for (i = 0; i < n; i++)
		mtp_scalar_read(p, elemsize, memsize, (char *)*arr + memsize * i);
	*count = n;
out:
	if (hr != 0 && *arr != NULL)
		free(*arr);
	return hr;
}

int mtp_proplist_read(void **p, unsigned len, unsigned *count, struct mtp_objprop **list)
{
	int hr = 0;
	unsigned done = 0;
	char *end;
	unsigned i;
	unsigned size;

	if (p == NULL || *p == NULL || list == NULL)
		return 24;
	*list = NULL;
	*count = 0;
	end = (char *)*p + len;
	mtp_scalar_read(p, 4, 4, count);
	size = *count * sizeof(struct mtp_objprop);
	*list = malloc(size);
	if (*list == NULL) {
		hr = 26;
		goto out;
	}
	memset(*list, 0, size);
	for (i = 0; i < *count; i++) {
		struct mtp_objprop *e;

		if (end - (char *)*p <= 7)
			break;
		e = &(*list)[i];
		mtp_scalar_read(p, 4, 4, &e->handle);
		mtp_scalar_read(p, 2, 4, &e->code);
		mtp_scalar_read(p, 2, 2, &e->datatype);
		hr = mtp_propval_read(p, end - (char *)*p, e->datatype, &e->val);
		if (hr != 0)
			break;
		done++;
	}
out:
	if (hr != 0) {
		for (i = 0; i < done; i++)
			mtp_propval_free(&(*list)[i].val);
		free(*list);
		*list = NULL;
		*count = 0;
	}
	return hr;
}

int mtp_proplist_write(void **p, unsigned size, unsigned count, struct mtp_objprop *list)
{
	int hr = 0;
	char *end;
	int left;
	unsigned i;

	if (p == NULL || *p == NULL || size <= 4 || count == 0 || list == NULL)
		return 24;
	end = (char *)*p + size;
	left = end - (char *)*p;
	memset(*p, 0, size);
	if (left >= sizeof(count)) {
		mtp_scalar_write(p, 4, &count);
		left = end - (char *)*p;
	}
	for (i = 0; i < count && left > 0; i++) {
		mtp_scalar_write(p, 4, &list[i].handle);
		mtp_scalar_write(p, 2, &list[i].code);
		list[i].datatype = list[i].val.type;
		mtp_scalar_write(p, 2, &list[i].datatype);
		left = end - (char *)*p;
		hr = mtp_propval_write(p, left, &list[i].val);
		if (hr != 0)
			break;
		left = end - (char *)*p;
	}
	return hr;
}

int mtp_proplist_size(struct mtp_objprop *list, unsigned count, unsigned *size)
{
	int hr = 0;
	unsigned sz = 0;
	unsigned i;

	if (list == NULL || size == NULL)
		return 24;
	*size = 4;
	for (i = 0; i < count; i++) {
		sz = 0;
		hr = mtp_propval_size(&list[i].val, &sz);
		MTP_CHK(hr);
		*size += 8 + sz;
	}
out:
	return hr;
}
