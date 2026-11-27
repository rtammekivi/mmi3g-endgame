#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include "pfs.h"

#define MTP_DATASETS_FILE	"/home/builder/cruisecontrol-bin/projects/mediaware_12.7/svn/services/io-fs/drvr/media/pfs/mtp_datasets.c"
#define MTP_CHK(hr)	do { if ((hr) != 0) goto out; } while (0)
#define DATASET_READ(x)	do { hr = (x); if (hr != 0) goto out; } while (0)
#define MTP_REASON(line, hr)	pfs_mtp_log("(%s:%d:%s) reason:%d\n", MTP_DATASETS_FILE, (line), __FUNCTION__, (hr))

wchar_t *mtp_wcsdup(const wchar_t *s)
{
	wchar_t *d;

	d = malloc((wcslen(s) + 1) * sizeof(wchar_t));
	if (d != NULL)
		wcscpy(d, s);
	return d;
}

static int op_get_code(struct mtp_op *o, unsigned short *code);
static int op_get_nparams(struct mtp_op *o, unsigned *n);
static int op_get_param(struct mtp_op *o, unsigned i, unsigned *v);
static int op_get_tranid(struct mtp_op *o, unsigned *id);
static int op_set_code(struct mtp_op *o, unsigned short code, int reset);
static int op_add_param(struct mtp_op *o, unsigned v);
static int op_set_tranid(struct mtp_op *o, unsigned id);

void mtp_op_init(struct mtp_op *o)
{
	o->code = 0x1000;
	o->tranid = 0;
	o->nparams = 0;
	memset(o->params, 0, sizeof(o->params));
	o->get_code = op_get_code;
	o->get_nparams = op_get_nparams;
	o->get_param = op_get_param;
	o->get_tranid = op_get_tranid;
	o->set_code = op_set_code;
	o->add_param = op_add_param;
	o->set_tranid = op_set_tranid;
}

void mtp_op_deinit(struct mtp_op *o)
{
}

static int op_get_code(struct mtp_op *o, unsigned short *code)
{
	*code = o->code;
	return 0;
}

static int op_get_nparams(struct mtp_op *o, unsigned *n)
{
	*n = o->nparams;
	return 0;
}

static int op_get_param(struct mtp_op *o, unsigned i, unsigned *v)
{
	*v = o->params[i];
	return 0;
}

static int op_get_tranid(struct mtp_op *o, unsigned *id)
{
	*id = o->tranid;
	return 0;
}

static int op_set_code(struct mtp_op *o, unsigned short code, int reset)
{
	o->code = code;
	if (reset) {
		o->nparams = 0;
		memset(o->params, 0, sizeof(o->params));
	}
	return 0;
}

static int op_add_param(struct mtp_op *o, unsigned v)
{
	int hr = 0;

	if (o->nparams >= 5)
		hr = 21;
	else {
		unsigned n = o->nparams;

		o->params[n] = v;
		o->nparams = n + 1;
	}
	return hr;
}

static int op_set_tranid(struct mtp_op *o, unsigned id)
{
	o->tranid = id;
	return 0;
}

static int resp_get_code(struct mtp_resp *r, unsigned short *code);
static int resp_get_nparams(struct mtp_resp *r, unsigned *n);
static int resp_get_param(struct mtp_resp *r, unsigned i, unsigned *v);
static int resp_get_tranid(struct mtp_resp *r, unsigned *id);
static int resp_set_code(struct mtp_resp *r, unsigned short code, int reset);
static int resp_add_param(struct mtp_resp *r, unsigned v);
static int resp_set_tranid(struct mtp_resp *r, unsigned id);
static void resp_reset(struct mtp_resp *r);

void mtp_resp_init(struct mtp_resp *r)
{
	r->code = 0x2000;
	r->tranid = 0;
	r->nparams = 0;
	memset(r->params, 0, sizeof(r->params));
	r->get_code = resp_get_code;
	r->get_nparams = resp_get_nparams;
	r->get_param = resp_get_param;
	r->get_tranid = resp_get_tranid;
	r->set_code = resp_set_code;
	r->add_param = resp_add_param;
	r->set_tranid = resp_set_tranid;
	r->reset = resp_reset;
}

void mtp_resp_deinit(struct mtp_resp *r)
{
}

static int resp_get_code(struct mtp_resp *r, unsigned short *code)
{
	*code = r->code;
	return 0;
}

static int resp_get_nparams(struct mtp_resp *r, unsigned *n)
{
	*n = r->nparams;
	return 0;
}

static int resp_get_param(struct mtp_resp *r, unsigned i, unsigned *v)
{
	*v = r->params[i];
	return 0;
}

static int resp_get_tranid(struct mtp_resp *r, unsigned *id)
{
	*id = r->tranid;
	return 0;
}

static int resp_set_code(struct mtp_resp *r, unsigned short code, int reset)
{
	r->code = code;
	if (reset) {
		r->nparams = 0;
		memset(r->params, 0, sizeof(r->params));
	}
	return 0;
}

static int resp_add_param(struct mtp_resp *r, unsigned v)
{
	int hr = 0;

	if (r->nparams >= 5)
		hr = 21;
	else {
		unsigned n = r->nparams;

		r->params[n] = v;
		r->nparams = n + 1;
	}
	return hr;
}

static int resp_set_tranid(struct mtp_resp *r, unsigned id)
{
	r->tranid = id;
	return 0;
}

static void resp_reset(struct mtp_resp *r)
{
	r->code = 0x2000;
	r->tranid = 0;
	r->nparams = 0;
	memset(r->params, 0, sizeof(r->params));
}

static int event_get_code(struct mtp_event *e, unsigned short *code);
static int event_get_nparams(struct mtp_event *e, unsigned *n);
static int event_get_param(struct mtp_event *e, unsigned i, unsigned *v);
static int event_get_tranid(struct mtp_event *e, unsigned *id);
static int event_set_code(struct mtp_event *e, unsigned short code, int reset);
static int event_add_param(struct mtp_event *e, unsigned v);
static int event_set_tranid(struct mtp_event *e, unsigned id);

void mtp_event_init(struct mtp_event *e)
{
	e->code = 0x4000;
	e->tranid = 0;
	e->nparams = 0;
	memset(e->params, 0, sizeof(e->params));
	e->get_code = event_get_code;
	e->get_nparams = event_get_nparams;
	e->get_param = event_get_param;
	e->get_tranid = event_get_tranid;
	e->set_code = event_set_code;
	e->add_param = event_add_param;
	e->set_tranid = event_set_tranid;
}

void mtp_event_deinit(struct mtp_event *e)
{
}

static int event_get_code(struct mtp_event *e, unsigned short *code)
{
	*code = e->code;
	return 0;
}

static int event_get_nparams(struct mtp_event *e, unsigned *n)
{
	*n = e->nparams;
	return 0;
}

static int event_get_param(struct mtp_event *e, unsigned i, unsigned *v)
{
	*v = e->params[i];
	return 0;
}

static int event_get_tranid(struct mtp_event *e, unsigned *id)
{
	*id = e->tranid;
	return 0;
}

static int event_set_code(struct mtp_event *e, unsigned short code, int reset)
{
	e->code = code;
	if (reset) {
		e->nparams = 0;
		memset(e->params, 0, sizeof(e->params));
	}
	return 0;
}

static int event_add_param(struct mtp_event *e, unsigned v)
{
	int hr = 0;

	if (e->nparams >= 3)
		hr = 21;
	else {
		unsigned n = e->nparams;

		e->params[n] = v;
		e->nparams = n + 1;
	}
	return hr;
}

static int event_set_tranid(struct mtp_event *e, unsigned id)
{
	e->tranid = id;
	return 0;
}

static int devinfo_get_std_version(struct mtp_devinfo *info, unsigned short *v);
static int devinfo_get_vendor_ext_id(struct mtp_devinfo *info, unsigned *v);
static int devinfo_get_vendor_ext_version(struct mtp_devinfo *info, unsigned short *v);
static int devinfo_get_vendor_ext_desc(struct mtp_devinfo *info, wchar_t **s);
static int devinfo_get_functional_mode(struct mtp_devinfo *info, unsigned short *v);
static int devinfo_get_ops(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
static int devinfo_get_events(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
static int devinfo_get_props(struct mtp_devinfo *info, unsigned *n, unsigned **codes);
static int devinfo_get_capture(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
static int devinfo_get_playback(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
static int devinfo_get_manufacturer(struct mtp_devinfo *info, wchar_t **s);
static int devinfo_get_model(struct mtp_devinfo *info, wchar_t **s);
static int devinfo_get_device_version(struct mtp_devinfo *info, wchar_t **s);
static int devinfo_get_serial(struct mtp_devinfo *info, wchar_t **s);
static int devinfo_parse(struct mtp_devinfo *info, void *data, unsigned len);

void mtp_devinfo_init(struct mtp_devinfo *info)
{
	info->std_version = 0;
	info->vendor_ext_id = 0;
	info->vendor_ext_version = 0;
	info->vendor_ext_desc = NULL;
	info->functional_mode = 0;
	info->nops = 0;
	info->ops = NULL;
	info->nevents = 0;
	info->events = NULL;
	info->nprops = 0;
	info->props = NULL;
	info->ncapture = 0;
	info->capture = NULL;
	info->nplayback = 0;
	info->playback = NULL;
	info->manufacturer = NULL;
	info->model = NULL;
	info->device_version = NULL;
	info->serial = NULL;
	info->x4c = 0;
	info->get_std_version = devinfo_get_std_version;
	info->get_vendor_ext_id = devinfo_get_vendor_ext_id;
	info->get_vendor_ext_version = devinfo_get_vendor_ext_version;
	info->get_vendor_ext_desc = devinfo_get_vendor_ext_desc;
	info->get_functional_mode = devinfo_get_functional_mode;
	info->get_ops = devinfo_get_ops;
	info->get_events = devinfo_get_events;
	info->get_props = devinfo_get_props;
	info->get_capture = devinfo_get_capture;
	info->get_playback = devinfo_get_playback;
	info->get_manufacturer = devinfo_get_manufacturer;
	info->get_model = devinfo_get_model;
	info->get_device_version = devinfo_get_device_version;
	info->get_serial = devinfo_get_serial;
	info->parse = devinfo_parse;
}

void mtp_devinfo_free(struct mtp_devinfo *info)
{
	if (info->vendor_ext_desc != NULL) {
		free(info->vendor_ext_desc);
		info->vendor_ext_desc = NULL;
	}
	if (info->manufacturer != NULL) {
		free(info->manufacturer);
		info->manufacturer = NULL;
	}
	if (info->model != NULL) {
		free(info->model);
		info->model = NULL;
	}
	if (info->device_version != NULL) {
		free(info->device_version);
		info->device_version = NULL;
	}
	if (info->serial != NULL) {
		free(info->serial);
		info->serial = NULL;
	}
	if (info->ops != NULL) {
		free(info->ops);
		info->ops = NULL;
	}
	if (info->events != NULL) {
		free(info->events);
		info->events = NULL;
	}
	if (info->props != NULL) {
		free(info->props);
		info->props = NULL;
	}
	if (info->capture != NULL) {
		free(info->capture);
		info->capture = NULL;
	}
	if (info->playback != NULL) {
		free(info->playback);
		info->playback = NULL;
	}
}

static int devinfo_get_std_version(struct mtp_devinfo *info, unsigned short *v)
{
	*v = info->std_version;
	return 0;
}

static int devinfo_get_vendor_ext_id(struct mtp_devinfo *info, unsigned *v)
{
	*v = info->vendor_ext_id;
	return 0;
}

static int devinfo_get_vendor_ext_version(struct mtp_devinfo *info, unsigned short *v)
{
	*v = info->vendor_ext_version;
	return 0;
}

#define DEVINFO_STRING(fn, field) \
static int fn(struct mtp_devinfo *info, wchar_t **s) \
{ \
	int hr = 0; \
	wchar_t *d; \
 \
	if (s == NULL) \
		return 24; \
	if (info->field != NULL) \
		d = mtp_wcsdup(info->field); \
	else \
		d = mtp_wcsdup(L""); \
	*s = d; \
	if (d == NULL) \
		hr = 26; \
	return hr; \
}

#define DEVINFO_ARRAY(fn, count, field, type) \
static int fn(struct mtp_devinfo *info, unsigned *n, type **codes) \
{ \
	int hr = 0; \
	unsigned size; \
 \
	if (n == NULL || codes == NULL) \
		return 24; \
	*n = 0; \
	*codes = NULL; \
	size = info->count * sizeof(type); \
	if ((unsigned long long)info->count * sizeof(type) > 0xffffffffULL) \
		hr = 25; \
	else { \
		*codes = malloc(size); \
		if (*codes == NULL) \
			hr = 26; \
		else { \
			memcpy(*codes, info->field, size); \
			*n = info->count; \
		} \
	} \
	return hr; \
}

DEVINFO_STRING(devinfo_get_vendor_ext_desc, vendor_ext_desc)

static int devinfo_get_functional_mode(struct mtp_devinfo *info, unsigned short *v)
{
	int hr;

	if (v != NULL) {
		*v = info->functional_mode;
		hr = 0;
	} else
		hr = 24;
	return hr;
}

DEVINFO_ARRAY(devinfo_get_ops, nops, ops, unsigned short)
DEVINFO_ARRAY(devinfo_get_events, nevents, events, unsigned short)
DEVINFO_ARRAY(devinfo_get_props, nprops, props, unsigned)
DEVINFO_ARRAY(devinfo_get_capture, ncapture, capture, unsigned short)
DEVINFO_ARRAY(devinfo_get_playback, nplayback, playback, unsigned short)
DEVINFO_STRING(devinfo_get_manufacturer, manufacturer)
DEVINFO_STRING(devinfo_get_model, model)
DEVINFO_STRING(devinfo_get_device_version, device_version)
DEVINFO_STRING(devinfo_get_serial, serial)

static int devinfo_parse(struct mtp_devinfo *info, void *data, unsigned len)
{
	void *p;
	char *end;
	int hr;

	if (data == NULL)
		return 24;
	p = data;
	end = (char *)data + len;
	if (len < 8)
		return 27;
	mtp_scalar_read(&p, 2, 2, &info->std_version);
	mtp_scalar_read(&p, 4, 4, &info->vendor_ext_id);
	mtp_scalar_read(&p, 2, 2, &info->vendor_ext_version);
	hr = mtp_string_read(&p, end - (char *)p, &info->vendor_ext_desc);
	MTP_CHK(hr);
	if ((unsigned)(end - (char *)p) < 2)
		return 27;
	mtp_scalar_read(&p, 2, 2, &info->functional_mode);
	hr = mtp_array_read(&p, end - (char *)p, 2, 2, (void **)&info->ops, &info->nops);
	MTP_CHK(hr);
	hr = mtp_array_read(&p, end - (char *)p, 2, 2, (void **)&info->events, &info->nevents);
	MTP_CHK(hr);
	hr = mtp_array_read(&p, end - (char *)p, 2, 4, (void **)&info->props, &info->nprops);
	MTP_CHK(hr);
	hr = mtp_array_read(&p, end - (char *)p, 2, 2, (void **)&info->capture, &info->ncapture);
	MTP_CHK(hr);
	hr = mtp_array_read(&p, end - (char *)p, 2, 2, (void **)&info->playback, &info->nplayback);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &info->manufacturer);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &info->model);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &info->device_version);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &info->serial);
	MTP_CHK(hr);
out:
	return hr;
}

static int storinfo_get_id(struct mtp_storageinfo *si, unsigned *v);
static int storinfo_get_storage_type(struct mtp_storageinfo *si, unsigned short *v);
static int storinfo_get_fs_type(struct mtp_storageinfo *si, unsigned short *v);
static int storinfo_get_access(struct mtp_storageinfo *si, unsigned short *v);
static int storinfo_get_max_capacity(struct mtp_storageinfo *si, unsigned long long *v);
static int storinfo_get_free_space(struct mtp_storageinfo *si, unsigned long long *v);
static int storinfo_get_free_objects(struct mtp_storageinfo *si, unsigned *v);
static int storinfo_get_desc(struct mtp_storageinfo *si, wchar_t **s);
static int storinfo_get_volume_label(struct mtp_storageinfo *si, wchar_t **s);
static int storinfo_parse(struct mtp_storageinfo *si, void *data, unsigned len, unsigned id);

void mtp_storageinfo_init(struct mtp_storageinfo *si)
{
	si->get_id = storinfo_get_id;
	si->get_storage_type = storinfo_get_storage_type;
	si->get_fs_type = storinfo_get_fs_type;
	si->get_access = storinfo_get_access;
	si->get_max_capacity = storinfo_get_max_capacity;
	si->get_free_space = storinfo_get_free_space;
	si->get_free_objects = storinfo_get_free_objects;
	si->get_desc = storinfo_get_desc;
	si->get_volume_label = storinfo_get_volume_label;
	si->parse = storinfo_parse;
	si->id = 0;
	si->storage_type = 0;
	si->fs_type = 0;
	si->access = 0;
	si->max_capacity = 0;
	si->free_space = 0;
	si->free_objects = 0;
	si->desc = NULL;
	si->volume_label = NULL;
	si->x50 = 1;
}

void mtp_storageinfo_free(struct mtp_storageinfo *si)
{
	if (si->desc != NULL) {
		free(si->desc);
		si->desc = NULL;
	}
	if (si->volume_label != NULL) {
		free(si->volume_label);
		si->volume_label = NULL;
	}
}

#define STORINFO_SCALAR(fn, type, field) \
static int fn(struct mtp_storageinfo *si, type *v) \
{ \
	int hr; \
 \
	if (v != NULL) { \
		*v = si->field; \
		hr = 0; \
	} else \
		hr = 24; \
	return hr; \
}

#define STORINFO_STRING(fn, field) \
static int fn(struct mtp_storageinfo *si, wchar_t **s) \
{ \
	int hr = 0; \
	wchar_t *d; \
 \
	if (s == NULL) \
		return 24; \
	if (si->field != NULL) \
		d = mtp_wcsdup(si->field); \
	else \
		d = mtp_wcsdup(L""); \
	*s = d; \
	if (d == NULL) \
		hr = 26; \
	return hr; \
}

STORINFO_SCALAR(storinfo_get_id, unsigned, id)
STORINFO_SCALAR(storinfo_get_storage_type, unsigned short, storage_type)
STORINFO_SCALAR(storinfo_get_fs_type, unsigned short, fs_type)
STORINFO_SCALAR(storinfo_get_access, unsigned short, access)
STORINFO_SCALAR(storinfo_get_max_capacity, unsigned long long, max_capacity)
STORINFO_SCALAR(storinfo_get_free_space, unsigned long long, free_space)
STORINFO_SCALAR(storinfo_get_free_objects, unsigned, free_objects)
STORINFO_STRING(storinfo_get_desc, desc)
STORINFO_STRING(storinfo_get_volume_label, volume_label)

static int storinfo_parse(struct mtp_storageinfo *si, void *data, unsigned len, unsigned id)
{
	void *p;
	char *end;
	int hr;

	if (data == NULL)
		return 24;
	p = data;
	end = (char *)data + len;
	si->id = id;
	if (len >= 22) {
		mtp_scalar_read(&p, 2, 2, &si->storage_type);
		mtp_scalar_read(&p, 2, 2, &si->fs_type);
		mtp_scalar_read(&p, 2, 2, &si->access);
		mtp_scalar_read(&p, 8, 8, &si->max_capacity);
		mtp_scalar_read(&p, 8, 8, &si->free_space);
		mtp_scalar_read(&p, 4, 4, &si->free_objects);
		hr = mtp_string_read(&p, end - (char *)p, &si->desc);
		MTP_CHK(hr);
		hr = mtp_string_read(&p, end - (char *)p, &si->volume_label);
		MTP_CHK(hr);
	}
out:
	return 0;
}

static int MtpObjectInfo_GetHandle(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetHandle(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetStorageId(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetStorageId(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetFormat(struct mtp_objinfo *oi, unsigned short *v);
static int MtpObjectInfo_SetFormat(struct mtp_objinfo *oi, unsigned short v);
static int MtpObjectInfo_GetProtection(struct mtp_objinfo *oi, unsigned short *v);
static int MtpObjectInfo_SetProtection(struct mtp_objinfo *oi, unsigned short v);
static int MtpObjectInfo_GetCompressedSize(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetCompressedSize(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetThumbFormat(struct mtp_objinfo *oi, unsigned short *v);
static int MtpObjectInfo_SetThumbFormat(struct mtp_objinfo *oi, unsigned short v);
static int MtpObjectInfo_GetThumbCompressedSize(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetThumbCompressedSize(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetThumbWidth(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetThumbWidth(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetThumbHeight(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetThumbHeight(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetImageWidth(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetImageWidth(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetImageHeight(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetImageHeight(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetImageBitDepth(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetImageBitDepth(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetParent(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetParent(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetAssociationType(struct mtp_objinfo *oi, unsigned short *v);
static int MtpObjectInfo_SetAssociationType(struct mtp_objinfo *oi, unsigned short v);
static int MtpObjectInfo_GetAssociationDesc(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetAssociationDesc(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetSequenceNumber(struct mtp_objinfo *oi, unsigned *v);
static int MtpObjectInfo_SetSequenceNumber(struct mtp_objinfo *oi, unsigned v);
static int MtpObjectInfo_GetFilename(struct mtp_objinfo *oi, wchar_t **s);
static int MtpObjectInfo_SetFilename(struct mtp_objinfo *oi, const wchar_t *s);
static int MtpObjectInfo_GetDateCreated(struct mtp_objinfo *oi, wchar_t **s);
static int MtpObjectInfo_SetDateCreated(struct mtp_objinfo *oi, const wchar_t *s);
static int MtpObjectInfo_GetDateModified(struct mtp_objinfo *oi, wchar_t **s);
static int MtpObjectInfo_SetDateModified(struct mtp_objinfo *oi, const wchar_t *s);
static int MtpObjectInfo_GetKeywords(struct mtp_objinfo *oi, wchar_t **s);
static int MtpObjectInfo_SetKeywords(struct mtp_objinfo *oi, const wchar_t *s);
static int MtpObjectInfo_Parse(struct mtp_objinfo *oi, void *data, unsigned len, unsigned handle);
static int MtpObjectInfo_FillFrom(struct mtp_objinfo *oi, struct mtp_objinfo *src);
static int MtpObjectInfo_Serialize(struct mtp_objinfo *oi, void *data, unsigned size, unsigned *len);

void mtp_objinfo_init(struct mtp_objinfo *oi)
{
	oi->handle = 0;
	oi->storage_id = 0;
	oi->format = 0x3000;
	oi->protection = 0;
	oi->compressed_size = 0;
	oi->thumb_format = 0x3000;
	oi->thumb_compressed_size = 0;
	oi->thumb_width = 0;
	oi->thumb_height = 0;
	oi->image_width = 0;
	oi->image_height = 0;
	oi->image_bit_depth = 0;
	oi->parent = 0;
	oi->association_type = 0;
	oi->association_desc = 0;
	oi->sequence_number = 0;
	oi->filename = NULL;
	oi->date_created = NULL;
	oi->date_modified = NULL;
	oi->keywords = NULL;
	oi->x4c = 1;
	oi->get_handle = MtpObjectInfo_GetHandle;
	oi->set_handle = MtpObjectInfo_SetHandle;
	oi->get_storage_id = MtpObjectInfo_GetStorageId;
	oi->set_storage_id = MtpObjectInfo_SetStorageId;
	oi->get_format = MtpObjectInfo_GetFormat;
	oi->set_format = MtpObjectInfo_SetFormat;
	oi->get_protection = MtpObjectInfo_GetProtection;
	oi->set_protection = MtpObjectInfo_SetProtection;
	oi->get_compressed_size = MtpObjectInfo_GetCompressedSize;
	oi->set_compressed_size = MtpObjectInfo_SetCompressedSize;
	oi->get_thumb_format = MtpObjectInfo_GetThumbFormat;
	oi->set_thumb_format = MtpObjectInfo_SetThumbFormat;
	oi->get_thumb_compressed_size = MtpObjectInfo_GetThumbCompressedSize;
	oi->set_thumb_compressed_size = MtpObjectInfo_SetThumbCompressedSize;
	oi->get_thumb_width = MtpObjectInfo_GetThumbWidth;
	oi->set_thumb_width = MtpObjectInfo_SetThumbWidth;
	oi->get_thumb_height = MtpObjectInfo_GetThumbHeight;
	oi->set_thumb_height = MtpObjectInfo_SetThumbHeight;
	oi->get_image_width = MtpObjectInfo_GetImageWidth;
	oi->set_image_width = MtpObjectInfo_SetImageWidth;
	oi->get_image_height = MtpObjectInfo_GetImageHeight;
	oi->set_image_height = MtpObjectInfo_SetImageHeight;
	oi->get_image_bit_depth = MtpObjectInfo_GetImageBitDepth;
	oi->set_image_bit_depth = MtpObjectInfo_SetImageBitDepth;
	oi->get_parent = MtpObjectInfo_GetParent;
	oi->set_parent = MtpObjectInfo_SetParent;
	oi->get_association_type = MtpObjectInfo_GetAssociationType;
	oi->set_association_type = MtpObjectInfo_SetAssociationType;
	oi->get_association_desc = MtpObjectInfo_GetAssociationDesc;
	oi->set_association_desc = MtpObjectInfo_SetAssociationDesc;
	oi->get_sequence_number = MtpObjectInfo_GetSequenceNumber;
	oi->set_sequence_number = MtpObjectInfo_SetSequenceNumber;
	oi->get_filename = MtpObjectInfo_GetFilename;
	oi->set_filename = MtpObjectInfo_SetFilename;
	oi->get_date_created = MtpObjectInfo_GetDateCreated;
	oi->set_date_created = MtpObjectInfo_SetDateCreated;
	oi->get_date_modified = MtpObjectInfo_GetDateModified;
	oi->set_date_modified = MtpObjectInfo_SetDateModified;
	oi->get_keywords = MtpObjectInfo_GetKeywords;
	oi->set_keywords = MtpObjectInfo_SetKeywords;
	oi->parse = MtpObjectInfo_Parse;
	oi->copy = MtpObjectInfo_FillFrom;
	oi->serialize = MtpObjectInfo_Serialize;
}

void mtp_objinfo_free(struct mtp_objinfo *oi)
{
	if (oi->filename != NULL) {
		free(oi->filename);
		oi->filename = NULL;
	}
	if (oi->date_created != NULL) {
		free(oi->date_created);
		oi->date_created = NULL;
	}
	if (oi->date_modified != NULL) {
		free(oi->date_modified);
		oi->date_modified = NULL;
	}
	if (oi->keywords != NULL) {
		free(oi->keywords);
		oi->keywords = NULL;
	}
}

#define OBJINFO_SCALAR(name, type, field) \
static int MtpObjectInfo_Get##name(struct mtp_objinfo *oi, type *v) \
{ \
	int hr; \
 \
	if (v != NULL) { \
		*v = oi->field; \
		hr = 0; \
	} else \
		hr = 24; \
	return hr; \
} \
 \
static int MtpObjectInfo_Set##name(struct mtp_objinfo *oi, type v) \
{ \
	oi->field = v; \
	return 0; \
}

#define OBJINFO_STRING(name, field) \
static int MtpObjectInfo_Get##name(struct mtp_objinfo *oi, wchar_t **s) \
{ \
	int hr = 0; \
	wchar_t *d; \
 \
	if (s == NULL) \
		return 24; \
	if (oi->field != NULL) \
		d = mtp_wcsdup(oi->field); \
	else \
		d = mtp_wcsdup(L""); \
	*s = d; \
	if (d == NULL) \
		hr = 26; \
	return hr; \
} \
 \
static int MtpObjectInfo_Set##name(struct mtp_objinfo *oi, const wchar_t *s) \
{ \
	int hr = 0; \
 \
	if (s == NULL) \
		return 24; \
	if (oi->field != NULL) { \
		free(oi->field); \
		oi->field = NULL; \
	} \
	oi->field = mtp_wcsdup(s); \
	if (oi->field == NULL) \
		hr = 26; \
	return hr; \
}

OBJINFO_SCALAR(Handle, unsigned, handle)
OBJINFO_SCALAR(StorageId, unsigned, storage_id)
OBJINFO_SCALAR(Format, unsigned short, format)
OBJINFO_SCALAR(Protection, unsigned short, protection)
OBJINFO_SCALAR(CompressedSize, unsigned, compressed_size)
OBJINFO_SCALAR(ThumbFormat, unsigned short, thumb_format)
OBJINFO_SCALAR(ThumbCompressedSize, unsigned, thumb_compressed_size)
OBJINFO_SCALAR(ThumbWidth, unsigned, thumb_width)
OBJINFO_SCALAR(ThumbHeight, unsigned, thumb_height)
OBJINFO_SCALAR(ImageWidth, unsigned, image_width)
OBJINFO_SCALAR(ImageHeight, unsigned, image_height)
OBJINFO_SCALAR(ImageBitDepth, unsigned, image_bit_depth)
OBJINFO_SCALAR(Parent, unsigned, parent)
OBJINFO_SCALAR(AssociationType, unsigned short, association_type)
OBJINFO_SCALAR(AssociationDesc, unsigned, association_desc)
OBJINFO_SCALAR(SequenceNumber, unsigned, sequence_number)
OBJINFO_STRING(Filename, filename)
OBJINFO_STRING(DateCreated, date_created)
OBJINFO_STRING(DateModified, date_modified)
OBJINFO_STRING(Keywords, keywords)

static int MtpObjectInfo_Parse(struct mtp_objinfo *oi, void *data, unsigned len, unsigned handle)
{
	void *p;
	char *end;
	int hr;

	if (data == NULL)
		return 24;
	p = data;
	end = (char *)data + len;
	oi->handle = handle;
	if (len < 52)
		return 27;
	mtp_scalar_read(&p, 4, 4, &oi->storage_id);
	mtp_scalar_read(&p, 2, 2, &oi->format);
	mtp_scalar_read(&p, 2, 2, &oi->protection);
	mtp_scalar_read(&p, 4, 4, &oi->compressed_size);
	mtp_scalar_read(&p, 2, 2, &oi->thumb_format);
	mtp_scalar_read(&p, 4, 4, &oi->thumb_compressed_size);
	mtp_scalar_read(&p, 4, 4, &oi->thumb_width);
	mtp_scalar_read(&p, 4, 4, &oi->thumb_height);
	mtp_scalar_read(&p, 4, 4, &oi->image_width);
	mtp_scalar_read(&p, 4, 4, &oi->image_height);
	mtp_scalar_read(&p, 4, 4, &oi->image_bit_depth);
	mtp_scalar_read(&p, 4, 4, &oi->parent);
	mtp_scalar_read(&p, 2, 2, &oi->association_type);
	mtp_scalar_read(&p, 4, 4, &oi->association_desc);
	mtp_scalar_read(&p, 4, 4, &oi->sequence_number);
	hr = mtp_string_read(&p, end - (char *)p, &oi->filename);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &oi->date_created);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &oi->date_modified);
	MTP_CHK(hr);
	hr = mtp_string_read(&p, end - (char *)p, &oi->keywords);
	MTP_CHK(hr);
out:
	return hr;
}

static int MtpObjectInfo_FillFrom(struct mtp_objinfo *oi, struct mtp_objinfo *src)
{
	int hr;

	if (src == NULL)
		return 24;
	hr = src->get_handle(src, &oi->handle);
	if (hr != 0)
		goto out;
	hr = src->get_storage_id(src, &oi->storage_id);
	if (hr != 0)
		goto out;
	hr = src->get_format(src, &oi->format);
	if (hr != 0)
		goto out;
	hr = src->get_protection(src, &oi->protection);
	if (hr != 0)
		goto out;
	hr = src->get_compressed_size(src, &oi->compressed_size);
	if (hr != 0)
		goto out;
	hr = src->get_thumb_format(src, &oi->thumb_format);
	if (hr != 0)
		goto out;
	hr = src->get_thumb_compressed_size(src, &oi->thumb_compressed_size);
	if (hr != 0)
		goto out;
	hr = src->get_thumb_width(src, &oi->thumb_width);
	if (hr != 0)
		goto out;
	hr = src->get_thumb_height(src, &oi->thumb_height);
	if (hr != 0)
		goto out;
	hr = src->get_image_width(src, &oi->image_width);
	if (hr != 0)
		goto out;
	hr = src->get_image_height(src, &oi->image_height);
	if (hr != 0)
		goto out;
	hr = src->get_image_bit_depth(src, &oi->image_bit_depth);
	if (hr != 0)
		goto out;
	hr = src->get_parent(src, &oi->parent);
	if (hr != 0)
		goto out;
	hr = src->get_association_type(src, &oi->association_type);
	if (hr != 0)
		goto out;
	hr = src->get_association_desc(src, &oi->association_desc);
	if (hr != 0)
		goto out;
	hr = src->get_sequence_number(src, &oi->sequence_number);
	if (hr != 0)
		goto out;
	hr = src->get_filename(src, &oi->filename);
	if (hr != 0)
		goto out;
	hr = src->get_date_created(src, &oi->date_created);
	if (hr != 0)
		goto out;
	hr = src->get_date_modified(src, &oi->date_modified);
	if (hr != 0)
		goto out;
	hr = src->get_keywords(src, &oi->keywords);
	if (hr != 0)
		goto out;
out:
	if (hr != 0)
		MTP_REASON(1782, hr);
	return hr;
}

static int MtpObjectInfo_Serialize(struct mtp_objinfo *oi, void *data, unsigned size, unsigned *len)
{
	void *p;
	char *end;
	int hr;

	if (data == NULL || len == NULL)
		return 24;
	p = data;
	end = (char *)data + size;
	if (size < 52)
		return 27;
	mtp_scalar_write(&p, 4, &oi->storage_id);
	mtp_scalar_write(&p, 2, &oi->format);
	mtp_scalar_write(&p, 2, &oi->protection);
	mtp_scalar_write(&p, 4, &oi->compressed_size);
	mtp_scalar_write(&p, 2, &oi->thumb_format);
	mtp_scalar_write(&p, 4, &oi->thumb_compressed_size);
	mtp_scalar_write(&p, 4, &oi->thumb_width);
	mtp_scalar_write(&p, 4, &oi->thumb_height);
	mtp_scalar_write(&p, 4, &oi->image_width);
	mtp_scalar_write(&p, 4, &oi->image_height);
	mtp_scalar_write(&p, 4, &oi->image_bit_depth);
	mtp_scalar_write(&p, 4, &oi->parent);
	mtp_scalar_write(&p, 2, &oi->association_type);
	mtp_scalar_write(&p, 4, &oi->association_desc);
	mtp_scalar_write(&p, 4, &oi->sequence_number);
	hr = mtp_string_write(&p, end - (char *)p, oi->filename);
	MTP_CHK(hr);
	hr = mtp_string_write(&p, end - (char *)p, oi->date_created);
	MTP_CHK(hr);
	hr = mtp_string_write(&p, end - (char *)p, oi->date_modified);
	MTP_CHK(hr);
	hr = mtp_string_write(&p, end - (char *)p, oi->keywords);
	MTP_CHK(hr);
	*len = (char *)p - (char *)data;
out:
	return hr;
}

static int MtpDevicePropDesc_GetCode(struct mtp_propdesc *pd, unsigned *v);
static int MtpDevicePropDesc_GetDataType(struct mtp_propdesc *pd, unsigned short *v);
static int MtpDevicePropDesc_GetGetSet(struct mtp_propdesc *pd, unsigned char *v);
static int MtpDevicePropDesc_GetDefault(struct mtp_propdesc *pd, struct mtp_propval *v);
static int MtpDevicePropDesc_GetCurrent(struct mtp_propdesc *pd, struct mtp_propval *v);
static int MtpDevicePropDesc_GetFormFlag(struct mtp_propdesc *pd, unsigned char *v);
static int MtpDevicePropDesc_GetRange(struct mtp_propdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step);
static int MtpDevicePropDesc_GetEnumCount(struct mtp_propdesc *pd, int *n);
static int MtpDevicePropDesc_GetEnum(struct mtp_propdesc *pd, int *n, struct mtp_propval **vals);
static int MtpDevicePropDesc_Parse(struct mtp_propdesc *pd, void *data, unsigned len);

void mtp_propdesc_init(struct mtp_propdesc *pd)
{
	pd->code = 0x5000;
	pd->datatype = 0;
	pd->getset = 0;
	pd->form_flag = 0;
	pd->nenum = 0;
	pd->enum_vals = NULL;
	pd->xa0 = 1;
	mtp_propval_init(&pd->current);
	mtp_propval_init(&pd->deflt);
	mtp_propval_init(&pd->min);
	mtp_propval_init(&pd->max);
	mtp_propval_init(&pd->step);
	pd->get_code = MtpDevicePropDesc_GetCode;
	pd->get_datatype = MtpDevicePropDesc_GetDataType;
	pd->get_getset = MtpDevicePropDesc_GetGetSet;
	pd->get_default = MtpDevicePropDesc_GetDefault;
	pd->get_current = MtpDevicePropDesc_GetCurrent;
	pd->get_form_flag = MtpDevicePropDesc_GetFormFlag;
	pd->get_range = MtpDevicePropDesc_GetRange;
	pd->get_enum_count = MtpDevicePropDesc_GetEnumCount;
	pd->get_enum = MtpDevicePropDesc_GetEnum;
	pd->parse = MtpDevicePropDesc_Parse;
}

void mtp_propdesc_free(struct mtp_propdesc *pd)
{
	int i;

	mtp_propval_free(&pd->current);
	mtp_propval_free(&pd->deflt);
	mtp_propval_free(&pd->min);
	mtp_propval_free(&pd->max);
	mtp_propval_free(&pd->step);
	if (pd->enum_vals != NULL) {
		for (i = 0; i < pd->nenum; i++)
			mtp_propval_free(&pd->enum_vals[i]);
		pd->nenum = 0;
		free(pd->enum_vals);
		pd->enum_vals = NULL;
	}
}

#define PROPDESC_SCALAR(name, type, field) \
static int MtpDevicePropDesc_Get##name(struct mtp_propdesc *pd, type *v) \
{ \
	int hr; \
 \
	if (v != NULL) { \
		*v = pd->field; \
		hr = 0; \
	} else \
		hr = 24; \
	return hr; \
}

#define PROPDESC_VALUE(name, field) \
static int MtpDevicePropDesc_Get##name(struct mtp_propdesc *pd, struct mtp_propval *v) \
{ \
	if (v != NULL) \
		return mtp_propval_copy(v, &pd->field); \
	return 24; \
}

PROPDESC_SCALAR(Code, unsigned, code)
PROPDESC_SCALAR(DataType, unsigned short, datatype)
PROPDESC_SCALAR(GetSet, unsigned char, getset)
PROPDESC_VALUE(Default, deflt)
PROPDESC_VALUE(Current, current)
PROPDESC_SCALAR(FormFlag, unsigned char, form_flag)

static int MtpDevicePropDesc_GetRange(struct mtp_propdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step)
{
	int hr;

	if (min == NULL || max == NULL || step == NULL)
		return 24;
	hr = mtp_propval_copy(min, &pd->min);
	MTP_CHK(hr);
	hr = mtp_propval_copy(max, &pd->max);
	MTP_CHK(hr);
	hr = mtp_propval_copy(step, &pd->step);
out:
	return hr;
}

PROPDESC_SCALAR(EnumCount, int, nenum)

static int MtpDevicePropDesc_GetEnum(struct mtp_propdesc *pd, int *n, struct mtp_propval **vals)
{
	int hr = 0;
	int i;

	if (n == NULL || vals == NULL)
		return 24;
	*n = pd->nenum;
	if (pd->nenum == 0 || pd->nenum > 0xffffffffU / sizeof(struct mtp_propval))
		hr = 15;
	else {
		*vals = malloc(pd->nenum * sizeof(struct mtp_propval));
		if (*vals == NULL)
			hr = 26;
		else
			for (i = 0; i < pd->nenum; i++) {
				mtp_propval_init(&(*vals)[i]);
				hr = mtp_propval_copy(&(*vals)[i], &pd->enum_vals[i]);
				if (hr != 0)
					break;
			}
	}
	return hr;
}

static int MtpDevicePropDesc_Parse(struct mtp_propdesc *pd, void *data, unsigned len)
{
	void *p;
	char *end;
	int hr;

	if (data == NULL || len == 0)
		return 24;
	p = data;
	end = (char *)data + len;
	if (len <= 4) {
		hr = 27;
		goto out;
	}
	mtp_scalar_read(&p, 2, 4, &pd->code);
	mtp_scalar_read(&p, 2, 2, &pd->datatype);
	mtp_scalar_read(&p, 1, 1, &pd->getset);
	hr = mtp_propval_read(&p, end - (char *)p, pd->datatype, &pd->deflt);
	MTP_CHK(hr);
	hr = mtp_propval_read(&p, end - (char *)p, pd->datatype, &pd->current);
	MTP_CHK(hr);
	if (end == (char *)p) {
		hr = 27;
		goto out;
	}
	mtp_scalar_read(&p, 1, 1, &pd->form_flag);
	if (pd->form_flag == 1) {
		hr = mtp_propval_read(&p, end - (char *)p, pd->datatype, &pd->min);
		MTP_CHK(hr);
		hr = mtp_propval_read(&p, end - (char *)p, pd->datatype, &pd->max);
		MTP_CHK(hr);
		hr = mtp_propval_read(&p, end - (char *)p, pd->datatype, &pd->step);
		MTP_CHK(hr);
	} else if (pd->form_flag == 2) {
		hr = mtp_propval_array_read(&p, end - (char *)p, pd->datatype, (void **)&pd->enum_vals, &pd->nenum);
	}
	MTP_CHK(hr);
out:
	return hr;
}

static int MtpObjectPropDesc_GetCode(struct mtp_objpropdesc *pd, unsigned *v);
static int MtpObjectPropDesc_GetDataType(struct mtp_objpropdesc *pd, unsigned short *v);
static int MtpObjectPropDesc_GetGetSet(struct mtp_objpropdesc *pd, unsigned char *v);
static int MtpObjectPropDesc_GetDefault(struct mtp_objpropdesc *pd, struct mtp_propval *v);
static int MtpObjectPropDesc_GetGroup(struct mtp_objpropdesc *pd, unsigned *v);
static int MtpObjectPropDesc_GetFormFlag(struct mtp_objpropdesc *pd, unsigned char *v);
static int MtpObjectPropDesc_GetRange(struct mtp_objpropdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step);
static int MtpObjectPropDesc_GetEnumCount(struct mtp_objpropdesc *pd, int *n);
static int MtpObjectPropDesc_GetEnum(struct mtp_objpropdesc *pd, int *n, struct mtp_propval **vals);
static int MtpObjectPropDesc_Parse(struct mtp_objpropdesc *pd, void **p, unsigned len);
static int MtpObjectPropDesc_Clone(struct mtp_objpropdesc *pd, struct mtp_objpropdesc **out);

void mtp_objpropdesc_init(struct mtp_objpropdesc *pd)
{
	pd->code = 0xd000;
	pd->datatype = 0;
	pd->getset = 0;
	pd->group = 0;
	pd->form_flag = 0;
	pd->nenum = 0;
	pd->enum_vals = NULL;
	pd->x88 = 1;
	mtp_propval_init(&pd->deflt);
	mtp_propval_init(&pd->min);
	mtp_propval_init(&pd->max);
	mtp_propval_init(&pd->step);
	pd->get_code = MtpObjectPropDesc_GetCode;
	pd->get_datatype = MtpObjectPropDesc_GetDataType;
	pd->get_getset = MtpObjectPropDesc_GetGetSet;
	pd->get_default = MtpObjectPropDesc_GetDefault;
	pd->get_group = MtpObjectPropDesc_GetGroup;
	pd->get_form_flag = MtpObjectPropDesc_GetFormFlag;
	pd->get_range = MtpObjectPropDesc_GetRange;
	pd->get_enum_count = MtpObjectPropDesc_GetEnumCount;
	pd->get_enum = MtpObjectPropDesc_GetEnum;
	pd->parse = MtpObjectPropDesc_Parse;
	pd->clone = MtpObjectPropDesc_Clone;
}

void mtp_objpropdesc_free(struct mtp_objpropdesc *pd)
{
	int i;

	if (pd == NULL)
		return;
	pd->x88 = 0;
	mtp_propval_free(&pd->deflt);
	mtp_propval_free(&pd->min);
	mtp_propval_free(&pd->max);
	mtp_propval_free(&pd->step);
	if (pd->enum_vals != NULL) {
		for (i = 0; i < pd->nenum; i++)
			mtp_propval_free(&pd->enum_vals[i]);
		pd->nenum = 0;
		free(pd->enum_vals);
		pd->enum_vals = NULL;
	}
}

#define OBJPROPDESC_SCALAR(name, type, field) \
static int MtpObjectPropDesc_Get##name(struct mtp_objpropdesc *pd, type *v) \
{ \
	int hr; \
 \
	if (v != NULL) { \
		*v = pd->field; \
		hr = 0; \
	} else \
		hr = 24; \
	return hr; \
}

OBJPROPDESC_SCALAR(Code, unsigned, code)
OBJPROPDESC_SCALAR(DataType, unsigned short, datatype)
OBJPROPDESC_SCALAR(GetSet, unsigned char, getset)

static int MtpObjectPropDesc_GetDefault(struct mtp_objpropdesc *pd, struct mtp_propval *v)
{
	if (v != NULL)
		return mtp_propval_copy(v, &pd->deflt);
	return 24;
}

OBJPROPDESC_SCALAR(Group, unsigned, group)
OBJPROPDESC_SCALAR(FormFlag, unsigned char, form_flag)

static int MtpObjectPropDesc_GetRange(struct mtp_objpropdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step)
{
	int hr;

	if (min == NULL || max == NULL || step == NULL)
		return 24;
	hr = mtp_propval_copy(min, &pd->min);
	MTP_CHK(hr);
	hr = mtp_propval_copy(max, &pd->max);
	MTP_CHK(hr);
	hr = mtp_propval_copy(step, &pd->step);
out:
	return hr;
}

OBJPROPDESC_SCALAR(EnumCount, int, nenum)

static int MtpObjectPropDesc_GetEnum(struct mtp_objpropdesc *pd, int *n, struct mtp_propval **vals)
{
	int hr = 0;
	int i;

	if (n == NULL || vals == NULL)
		return 24;
	*n = pd->nenum;
	if (pd->nenum == 0 || pd->nenum > 0xffffffffU / sizeof(struct mtp_propval))
		hr = 15;
	else {
		*vals = malloc(pd->nenum * sizeof(struct mtp_propval));
		if (*vals == NULL)
			hr = 26;
		else
			for (i = 0; i < pd->nenum; i++) {
				mtp_propval_init(&(*vals)[i]);
				hr = mtp_propval_copy(&(*vals)[i], &pd->enum_vals[i]);
				if (hr != 0)
					break;
			}
	}
	return hr;
}

static int MtpObjectPropDesc_Parse(struct mtp_objpropdesc *pd, void **p, unsigned len)
{
	char *end;
	int hr;

	if (p == NULL || len == 0)
		return 24;
	end = (char *)*p + len;
	if (len <= 4) {
		hr = 6;
		goto out;
	}
	mtp_scalar_read(p, 2, 4, &pd->code);
	mtp_scalar_read(p, 2, 2, &pd->datatype);
	mtp_scalar_read(p, 1, 1, &pd->getset);
	DATASET_READ(mtp_propval_read(p, end - (char *)*p, pd->datatype, &pd->deflt));
	if ((unsigned)(end - (char *)*p) <= 4) {
		hr = 6;
		goto out;
	}
	mtp_scalar_read(p, 4, 4, &pd->group);
	mtp_scalar_read(p, 1, 1, &pd->form_flag);
	if (pd->form_flag == 1) {
		DATASET_READ(mtp_propval_read(p, end - (char *)*p, pd->datatype, &pd->min));
		DATASET_READ(mtp_propval_read(p, end - (char *)*p, pd->datatype, &pd->max));
		DATASET_READ(mtp_propval_read(p, end - (char *)*p, pd->datatype, &pd->step));
	} else if (pd->form_flag == 2) {
		do { hr = mtp_propval_array_read(p, end - (char *)*p, pd->datatype, (void **)&pd->enum_vals, &pd->nenum); } while (0);
	}
	MTP_CHK(hr);
out:
	return hr;
}

static int MtpObjectPropDesc_Clone(struct mtp_objpropdesc *pd, struct mtp_objpropdesc **out)
{
	int hr = 0;
	int n = 0;

	if (out == NULL)
		return 24;
	*out = malloc(sizeof(struct mtp_objpropdesc));
	if (*out == NULL) {
		hr = 26;
		goto out;
	}
	mtp_objpropdesc_init(*out);
	(*out)->code = pd->code;
	(*out)->datatype = pd->datatype;
	(*out)->getset = pd->getset;
	(*out)->group = pd->group;
	(*out)->form_flag = pd->form_flag;
	(*out)->nenum = pd->nenum;
	mtp_propval_init(&(*out)->deflt);
	mtp_propval_init(&(*out)->min);
	mtp_propval_init(&(*out)->max);
	mtp_propval_init(&(*out)->step);
	mtp_propval_copy(&(*out)->deflt, &pd->deflt);
	if (pd->form_flag == 1) {
		hr = mtp_propval_copy(&(*out)->min, &pd->min);
		MTP_CHK(hr);
		hr = mtp_propval_copy(&(*out)->max, &pd->max);
		MTP_CHK(hr);
		hr = mtp_propval_copy(&(*out)->step, &pd->step);
		MTP_CHK(hr);
	} else if (pd->form_flag == 2) {
		pd->get_enum(pd, &n, &(*out)->enum_vals);
		(*out)->nenum = n;
	}
	MTP_CHK(hr);
out:
	return hr;
}

static int MtpObjectPropDescEnum_Next(struct mtp_objpropdesc_enum *e, unsigned n, struct mtp_objpropdesc **out, unsigned *fetched);
static int MtpObjectPropDescEnum_Reset(struct mtp_objpropdesc_enum *e);
static int MtpObjectPropDescEnum_Skip(struct mtp_objpropdesc_enum *e, unsigned n);
static int MtpObjectPropDescEnum_Clone(struct mtp_objpropdesc_enum *e, struct mtp_objpropdesc_enum **out);

int mtp_objpropdesc_enum_init(struct mtp_objpropdesc_enum *e, struct mtp_objpropdesc **descs, unsigned n)
{
	int hr = 0;
	unsigned i;
	struct mtp_objpropdesc *tmp = NULL;

	if (e == NULL || descs == NULL)
		return 24;
	e->next = MtpObjectPropDescEnum_Next;
	e->reset = MtpObjectPropDescEnum_Reset;
	e->skip = MtpObjectPropDescEnum_Skip;
	e->clone = MtpObjectPropDescEnum_Clone;
	e->arr = NULL;
	e->count = 0;
	e->pos = 0;
	for (i = 0; i < n; i++)
		if (descs[i] == NULL)
			return 24;
	e->arr = malloc(n * sizeof(struct mtp_objpropdesc *));
	if (e->arr == NULL) {
		hr = 26;
		goto out;
	}
	memset(e->arr, 0, n * sizeof(struct mtp_objpropdesc *));
	for (i = 0; i < n; i++) {
		hr = descs[i]->clone(descs[i], &tmp);
		if (hr != 0)
			goto out;
		do { } while (0);
		e->arr[e->count++] = tmp;
		tmp = NULL;
	}
out:
	if (tmp != NULL) {
		free(tmp);
		tmp = NULL;
	}
	return hr;
}

void mtp_objpropdesc_enum_free(struct mtp_objpropdesc_enum *e)
{
	unsigned i;

	if (e == NULL)
		return;
	if (e->arr != NULL) {
		for (i = 0; i < e->count; i++)
			if (e->arr[i] != NULL) {
				mtp_objpropdesc_free(e->arr[i]);
				free(e->arr[i]);
				e->arr[i] = NULL;
			}
		free(e->arr);
		e->arr = NULL;
	}
	e->count = 0;
}

static int MtpObjectPropDescEnum_Next(struct mtp_objpropdesc_enum *e, unsigned n, struct mtp_objpropdesc **out, unsigned *fetched)
{
	unsigned i = 0;

	while (e->pos < e->count && i < n) {
		out[i] = e->arr[e->pos];
		e->pos++;
		i++;
	}
	if (fetched != NULL)
		*fetched = i;
	return i == n ? 0 : 15;
}

static int MtpObjectPropDescEnum_Reset(struct mtp_objpropdesc_enum *e)
{
	e->pos = 0;
	return 0;
}

static int MtpObjectPropDescEnum_Skip(struct mtp_objpropdesc_enum *e, unsigned n)
{
	unsigned i = 0;

	while (e->pos < e->count && i++ < n)
		e->pos++;
	return i == n ? 0 : 15;
}

static int MtpObjectPropDescEnum_Clone(struct mtp_objpropdesc_enum *e, struct mtp_objpropdesc_enum **out)
{
	struct mtp_objpropdesc_enum *c;
	int hr;

	if (out == NULL)
		return 24;
	c = malloc(sizeof(struct mtp_objpropdesc_enum));
	if (c == NULL)
		hr = 26;
	else {
		hr = mtp_objpropdesc_enum_init(c, e->arr, e->count);
		*out = c;
	}
	return hr;
}

static int MtpObjectPropDescList_GetCount(struct mtp_objpropdesc_list *l, unsigned *n);
static int MtpObjectPropDescList_GetEnum(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_enum **out);
static void MtpObjectPropDescList_Clear(struct mtp_objpropdesc_list *l);
static int MtpObjectPropDescList_Parse(struct mtp_objpropdesc_list *l, void **p, unsigned len);
static int MtpObjectPropDescList_Clone(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_list **out);

void mtp_objpropdesc_list_init(struct mtp_objpropdesc_list *l)
{
	l->get_count = MtpObjectPropDescList_GetCount;
	l->get_enum = MtpObjectPropDescList_GetEnum;
	l->clear = MtpObjectPropDescList_Clear;
	l->parse = MtpObjectPropDescList_Parse;
	l->count = 0;
	l->arr = NULL;
	l->clone = MtpObjectPropDescList_Clone;
}

void mtp_objpropdesc_list_free(struct mtp_objpropdesc_list *l)
{
	if (l != NULL)
		l->clear(l);
}

static int MtpObjectPropDescList_GetCount(struct mtp_objpropdesc_list *l, unsigned *n)
{
	int hr;

	if (n != NULL) {
		*n = l->count;
		hr = 0;
	} else
		hr = 24;
	return hr;
}

static int MtpObjectPropDescList_GetEnum(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_enum **out)
{
	struct mtp_objpropdesc_enum *e;
	int hr;

	if (out == NULL)
		return 24;
	e = malloc(sizeof(struct mtp_objpropdesc_enum));
	if (e == NULL)
		hr = 26;
	else {
		hr = mtp_objpropdesc_enum_init(e, l->arr, l->count);
		*out = e;
	}
	return hr;
}

static void MtpObjectPropDescList_Clear(struct mtp_objpropdesc_list *l)
{
	unsigned i = 0;

	if (l->arr != NULL) {
		for (; i < l->count; i++)
			if (l->arr[i] != NULL) {
				mtp_objpropdesc_free(l->arr[i]);
				free(l->arr[i]);
				l->arr[i] = NULL;
			}
		free(l->arr);
		l->arr = NULL;
	}
	l->count = 0;
}

static int MtpObjectPropDescList_Parse(struct mtp_objpropdesc_list *l, void **p, unsigned len)
{
	int hr = 0;
	struct mtp_objpropdesc *pd = NULL;
	unsigned n = 0;
	char *end = (char *)*p + len;
	unsigned i;

	if (p == NULL)
		return 24;
	l->clear(l);
	if (len <= 3) {
		hr = 6;
		goto out;
	}
	mtp_scalar_read(p, 4, 4, &n);
	l->arr = malloc(n * sizeof(struct mtp_objpropdesc *));
	if (l->arr == NULL) {
		hr = 26;
		goto out;
	}
	memset(l->arr, 0, n * sizeof(struct mtp_objpropdesc *));
	l->count = 0;
	for (i = 0; i < n; i++) {
		pd = malloc(sizeof(struct mtp_objpropdesc));
		if (pd == NULL) {
			hr = 26;
			goto out;
		}
		mtp_objpropdesc_init(pd);
		hr = pd->parse(pd, p, end - (char *)*p);
		if (hr != 0)
			goto out;
		l->arr[l->count++] = pd;
		pd = NULL;
	}
out:
	if (hr != 0)
		l->clear(l);
	if (pd != NULL)
		free(pd);
	return hr;
}

static int MtpObjectPropDescList_Clone(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_list **out)
{
	int hr = 0;
	struct mtp_objpropdesc *tmp = NULL;
	unsigned n;
	unsigned i;

	if (out == NULL)
		return 24;
	*out = malloc(sizeof(struct mtp_objpropdesc_list));
	if (*out == NULL) {
		hr = 26;
		goto out;
	}
	mtp_objpropdesc_list_init(*out);
	n = l->count;
	(*out)->arr = malloc(n * sizeof(struct mtp_objpropdesc *));
	if ((*out)->arr == NULL) {
		hr = 26;
		goto out;
	}
	memset((*out)->arr, 0, n * sizeof(struct mtp_objpropdesc *));
	(*out)->count = 0;
	for (i = 0; i < n; i++) {
		hr = l->arr[i]->clone(l->arr[i], &tmp);
		MTP_CHK(hr);
		(*out)->arr[i] = tmp;
		(*out)->count++;
		tmp = NULL;
	}
out:
	if (hr != 0)
		l->clear(l);
	if (tmp != NULL) {
		free(tmp);
		tmp = NULL;
	}
	return hr;
}

static int MtpObjectPropDescListEnum_Next(struct mtp_objpropdesc_list_enum *e, unsigned n, struct mtp_objpropdesc_list **out, unsigned *fetched);
static int MtpObjectPropDescListEnum_Reset(struct mtp_objpropdesc_list_enum *e);
static int MtpObjectPropDescListEnum_Skip(struct mtp_objpropdesc_list_enum *e, unsigned n);
static int MtpObjectPropDescListEnum_Clone(struct mtp_objpropdesc_list_enum *e, struct mtp_objpropdesc_list_enum **out);

int mtp_objpropdesc_list_enum_init(struct mtp_objpropdesc_list_enum *e, struct mtp_objpropdesc_list **lists, unsigned n)
{
	int hr = 0;
	unsigned i;
	struct mtp_objpropdesc_list *tmp = NULL;

	if (e == NULL || lists == NULL)
		return 24;
	e->next = MtpObjectPropDescListEnum_Next;
	e->reset = MtpObjectPropDescListEnum_Reset;
	e->skip = MtpObjectPropDescListEnum_Skip;
	e->clone = MtpObjectPropDescListEnum_Clone;
	e->arr = NULL;
	e->count = 0;
	e->pos = 0;
	for (i = 0; i < n; i++)
		if (lists[i] == NULL)
			return 24;
	e->arr = malloc(n * sizeof(struct mtp_objpropdesc_list *));
	if (e->arr == NULL) {
		hr = 26;
		goto out;
	}
	memset(e->arr, 0, n * sizeof(struct mtp_objpropdesc_list *));
	for (i = 0; i < n; i++) {
		hr = lists[i]->clone(lists[i], &tmp);
		if (hr != 0)
			goto out;
		do { } while (0);
		e->arr[e->count++] = tmp;
		tmp = NULL;
	}
out:
	if (tmp != NULL) {
		free(tmp);
		tmp = NULL;
	}
	return hr;
}

void mtp_objpropdesc_list_enum_free(struct mtp_objpropdesc_list_enum *e)
{
	unsigned i;

	if (e == NULL)
		return;
	if (e->arr != NULL) {
		for (i = 0; i < e->count; i++)
			if (e->arr[i] != NULL) {
				mtp_objpropdesc_list_free(e->arr[i]);
				free(e->arr[i]);
				e->arr[i] = NULL;
			}
		free(e->arr);
		e->arr = NULL;
	}
	e->count = 0;
}

static int MtpObjectPropDescListEnum_Next(struct mtp_objpropdesc_list_enum *e, unsigned n, struct mtp_objpropdesc_list **out, unsigned *fetched)
{
	unsigned i = 0;

	while (e->pos < e->count && i < n) {
		out[i] = e->arr[e->pos];
		e->pos++;
		i++;
	}
	if (fetched != NULL)
		*fetched = i;
	return i == n ? 0 : 15;
}

static int MtpObjectPropDescListEnum_Reset(struct mtp_objpropdesc_list_enum *e)
{
	e->pos = 0;
	return 0;
}

static int MtpObjectPropDescListEnum_Skip(struct mtp_objpropdesc_list_enum *e, unsigned n)
{
	unsigned i = 0;

	while (e->pos < e->count && i++ < n)
		e->pos++;
	return i == n ? 0 : 15;
}

static int MtpObjectPropDescListEnum_Clone(struct mtp_objpropdesc_list_enum *e, struct mtp_objpropdesc_list_enum **out)
{
	struct mtp_objpropdesc_list_enum *c;
	int hr;

	if (out == NULL)
		return 24;
	c = malloc(sizeof(struct mtp_objpropdesc_list_enum));
	if (c == NULL)
		hr = 26;
	else {
		hr = mtp_objpropdesc_list_enum_init(c, e->arr, e->count);
		*out = c;
	}
	return hr;
}

static int mtp_drm_stub0(void);
static int mtp_drm_stub1(void);
static int mtp_drm_stub2(void);

void mtp_drm_init(struct mtp_device *dev)
{
	dev->ops[38] = mtp_drm_stub0;
	dev->ops[39] = mtp_drm_stub1;
	dev->ops[40] = mtp_drm_stub2;
}

void mtp_drm_deinit(struct mtp_device *dev)
{
}

static int mtp_drm_stub0(void)
{
	return 0;
}

static int mtp_drm_stub1(void)
{
	return 0;
}

static int mtp_drm_stub2(void)
{
	return 0;
}

static int MtpInterdependentPropDesc_Parse(struct mtp_interdep *l, void **p, unsigned len);
static int MtpInterdependentPropDesc_GetEnum(struct mtp_interdep *l, struct mtp_objpropdesc_list_enum **out);
static void MtpInterdependentPropDesc_Clear(struct mtp_interdep *l);
static unsigned MtpInterdependentPropDesc_GetCount(struct mtp_interdep *l);

void mtp_interdep_init(struct mtp_interdep *l)
{
	l->parse = MtpInterdependentPropDesc_Parse;
	l->get_enum = MtpInterdependentPropDesc_GetEnum;
	l->clear = MtpInterdependentPropDesc_Clear;
	l->get_count = MtpInterdependentPropDesc_GetCount;
	l->count = 0;
	l->arr = NULL;
}

void mtp_interdep_free(struct mtp_interdep *l)
{
	if (l != NULL)
		l->clear(l);
}

static int MtpInterdependentPropDesc_Parse(struct mtp_interdep *l, void **p, unsigned len)
{
	int hr = 0;
	struct mtp_objpropdesc_list *pd = NULL;
	unsigned n = 0;
	char *end = (char *)*p + len;
	unsigned i;

	if (p == NULL)
		return 24;
	l->clear(l);
	if (len <= 3) {
		hr = 6;
		goto out;
	}
	mtp_scalar_read(p, 4, 4, &n);
	l->arr = malloc(n * sizeof(struct mtp_objpropdesc_list *));
	if (l->arr == NULL) {
		hr = 26;
		goto out;
	}
	memset(l->arr, 0, n * sizeof(struct mtp_objpropdesc_list *));
	l->count = 0;
	for (i = 0; i < n; i++) {
		pd = malloc(sizeof(struct mtp_objpropdesc_list));
		if (pd == NULL) {
			hr = 26;
			goto out;
		}
		mtp_objpropdesc_list_init(pd);
		hr = pd->parse(pd, p, end - (char *)*p);
		if (hr != 0)
			goto out;
		l->arr[l->count++] = pd;
		pd = NULL;
	}
out:
	if (hr != 0)
		l->clear(l);
	if (pd != NULL)
		free(pd);
	return hr;
}

static int MtpInterdependentPropDesc_GetEnum(struct mtp_interdep *l, struct mtp_objpropdesc_list_enum **out)
{
	struct mtp_objpropdesc_list_enum *e;
	int hr;

	if (out == NULL)
		return 24;
	e = malloc(sizeof(struct mtp_objpropdesc_list_enum));
	if (e == NULL)
		hr = 26;
	else {
		hr = mtp_objpropdesc_list_enum_init(e, l->arr, l->count);
		*out = e;
	}
	return hr;
}

static void MtpInterdependentPropDesc_Clear(struct mtp_interdep *l)
{
	unsigned i;

	if (l->arr != NULL) {
		for (i = 0; i < l->count; i++)
			if (l->arr[i] != NULL) {
				mtp_objpropdesc_list_free(l->arr[i]);
				free(l->arr[i]);
				l->arr[i] = NULL;
			}
		free(l->arr);
		l->arr = NULL;
	}
	l->count = 0;
}

static unsigned MtpInterdependentPropDesc_GetCount(struct mtp_interdep *l)
{
	return l->count;
}

static const wchar_t *mtp_host_ext = L"microsoft.com/mtphost:";

static int MtpVendorExt_SetServiceMode(struct mtp_vendorext *x, unsigned mode, unsigned short *code);
static int MtpVendorExt_GetVersion(struct mtp_vendorext *x, struct mtp_devinfo *info, int *is_mtp, unsigned *version);

int mtp_vendorext_init(struct mtp_vendorext *x, struct mtp_device *dev)
{
	int hr = 0;

	x->priv = malloc(sizeof(struct mtp_device *));
	if (x->priv == NULL) {
		hr = 26;
		goto out;
	}
	*x->priv = dev;
	x->set_mode = MtpVendorExt_SetServiceMode;
	x->get_version = MtpVendorExt_GetVersion;
out:
	return hr;
}

void mtp_vendorext_free(struct mtp_vendorext *x)
{
	free(x->priv);
}

static int MtpVendorExt_GetVersion(struct mtp_vendorext *x, struct mtp_devinfo *info, int *is_mtp, unsigned *version)
{
	int hr;
	wchar_t *desc = NULL;
	unsigned major;
	unsigned minor;
	char *buf = NULL;
	wchar_t *p;
	unsigned n;
	int r;

	hr = info->get_vendor_ext_desc(info, &desc);
	if (hr != 0)
		goto out;
	for (p = desc; *p != 0; p++)
		*p = towlower(*p);
	p = wcsstr(desc, L"microsoft.com/mtphost:");
	if (p == NULL) {
		if (is_mtp != NULL)
			*is_mtp = 0;
		return hr;
	}
	if (is_mtp != NULL)
		*is_mtp = 1;
	if (version != NULL) {
		n = wcslen(L"microsoft.com/mtphost:");
		p += n;
		buf = malloc(n + 1);
		wcstombs(buf, p, n);
		r = sscanf(buf, " %ud.%ud.", &major, &minor);
		if (r == 0 || r == -1)
			*version = 0;
		else
			*version = major << 16 | minor;
	}
out:
	if (buf != NULL)
		free(buf);
	if (desc != NULL)
		free(desc);
	return hr;
}

static int MtpVendorExt_SetServiceMode(struct mtp_vendorext *x, unsigned mode, unsigned short *code)
{
	struct mtp_device *dev = *x->priv;
	struct mtp_op *op;
	struct mtp_resp *resp;
	int hr;

	if (code == NULL)
		return 24;
	hr = dev->ops[52](dev, &op);
	if (hr != 0)
		return hr;
	op->set_code(op, 0x9820, 0);
	op->add_param(op, mode);
	hr = dev->ops[36](dev, op, &resp);
	if (hr != 0)
		return hr;
	return resp->get_code(resp, code);
}
