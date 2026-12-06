#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "pfs.h"

#define MTP_API_FILE	"/home/builder/cruisecontrol-bin/projects/mediaware_12.7/svn/services/io-fs/drvr/media/pfs/mtp_api.c"
#define MTP_CHK(hr)	do { if ((hr) != 0) goto out; } while (0)
#define MTP_REASON(line, hr)	pfs_mtp_log("(%s:%d:%s) reason:%d\n", MTP_API_FILE, (line), __FUNCTION__, (hr))

static const unsigned mtp_limits[] = { 0x2000, 0x06400000, 0x100000, 0x100000, 12, 10 };

static int MtpDevice_Connect(struct mtp_device *dev, void *arg, int a, int b);
static int MtpDevice_Disconnect(struct mtp_device *dev);
static int MtpDevice_GetDeviceInfo(struct mtp_device *dev, struct mtp_devinfo **out, unsigned short *rc);
static int MtpDevice_OpenSession(struct mtp_device *dev, unsigned id, unsigned short *rc);
static int MtpDevice_CloseSession(struct mtp_device *dev, unsigned short *rc);
static int MtpDevice_GetStorageIDs(struct mtp_device *dev, unsigned *count, unsigned **ids, unsigned short *rc);
static int MtpDevice_GetStorageInfo(struct mtp_device *dev, unsigned id, struct mtp_storageinfo **out, unsigned short *rc);
static int MtpDevice_GetNumObjects(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned parent, unsigned *count, unsigned short *rc);
static int MtpDevice_GetObjectHandles(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned parent, unsigned *count, unsigned **handles, unsigned short *rc);
static int MtpDevice_GetObjectInfo(struct mtp_device *dev, unsigned handle, struct mtp_objinfo **out, unsigned short *rc);
static int MtpDevice_GetObject(struct mtp_device *dev, unsigned handle, void *buf, unsigned size, unsigned *nread, unsigned short *rc);
static int MtpDevice_DeleteObject(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned short *rc);
static int MtpDevice_SendObjectInfo(struct mtp_device *dev, unsigned storage, unsigned parent, struct mtp_objinfo *src, unsigned *out_storage, unsigned *out_parent, unsigned *out_handle, unsigned short *rc);
static int MtpDevice_InitiateCapture(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc);
static int MtpDevice_FormatStore(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc);
static int MtpDevice_op15(struct mtp_device *dev, void *arg);
static int MtpDevice_SelfTest(struct mtp_device *dev, unsigned short type, unsigned short *rc);
static int MtpDevice_SetObjectProtection(struct mtp_device *dev, unsigned handle, unsigned short prot, unsigned short *rc);
static int MtpDevice_PowerDown(struct mtp_device *dev, unsigned short *rc);
static int MtpDevice_GetDevicePropDesc(struct mtp_device *dev, unsigned prop, struct mtp_propdesc **out, unsigned short *rc);
static int MtpDevice_GetDevicePropValue(struct mtp_device *dev, unsigned prop, unsigned short type, void *value, unsigned short *rc);
static int MtpDevice_SetDevicePropValue(struct mtp_device *dev, unsigned prop, void *value, unsigned short *rc);
static int MtpDevice_ResetDevicePropValue(struct mtp_device *dev, unsigned prop, unsigned short *rc);
static int MtpDevice_TerminateCapture(struct mtp_device *dev, unsigned tranid, unsigned short *rc);
static int MtpDevice_MoveObject(struct mtp_device *dev, unsigned handle, unsigned storage, unsigned parent, unsigned short *rc);
static int MtpDevice_CopyObject(struct mtp_device *dev, unsigned handle, unsigned storage, unsigned parent, unsigned *newhandle, unsigned short *rc);
static int MtpDevice_GetPartialObject(struct mtp_device *dev, unsigned handle, unsigned offset, void *buf, unsigned size, unsigned *nread, unsigned short *rc);
static int MtpDevice_InitiateOpenCapture(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc);
static int MtpDevice_op28(struct mtp_device *dev, unsigned handle, unsigned *len);
static int MtpDevice_op29(struct mtp_device *dev, unsigned len);
static int MtpDevice_op30(struct mtp_device *dev, void *buf, unsigned size, unsigned *nread);
static int MtpDevice_op31(struct mtp_device *dev, void *buf, unsigned len);
static int MtpDevice_op32(struct mtp_device *dev);
static int MtpDevice_op33(struct mtp_device *dev);
static int MtpDevice_op34(struct mtp_device *dev, struct mtp_resp **resp);
static int MtpDevice_op35(struct mtp_device *dev, unsigned short *rc);
static int MtpDevice_op36(struct mtp_device *dev, struct mtp_op *op, struct mtp_resp **resp);
static int MtpDevice_op37(struct mtp_device *dev, struct mtp_op *op, unsigned len);
static int MtpDevice_op38(struct mtp_device *dev, struct mtp_op *op, unsigned *len);
static int MtpDevice_GetObjectReferences(struct mtp_device *dev, unsigned handle, unsigned *count, unsigned **refs, unsigned short *rc);
static int MtpDevice_SetObjectReferences(struct mtp_device *dev, unsigned handle, unsigned count, unsigned *refs, unsigned short *rc);
static int MtpDevice_GetObjectPropDesc(struct mtp_device *dev, unsigned prop, unsigned short format, struct mtp_objpropdesc **out, unsigned short *rc);
static int MtpDevice_GetObjectPropertiesSupported(struct mtp_device *dev, unsigned short format, unsigned *count, unsigned short **props, unsigned short *rc);
static int MtpDevice_GetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, unsigned short type, void *value, unsigned short *rc);
static int MtpDevice_SetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, void *value, unsigned short *rc);
static int MtpDevice_ResetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, unsigned short *rc);
static int MtpDevice_op46(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned prop, unsigned group, unsigned depth, unsigned *count, struct mtp_objprop **list, unsigned short *rc);
static int MtpDevice_op47(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned prop, unsigned group, unsigned depth, unsigned *len);
static int MtpDevice_SetObjectPropList(struct mtp_device *dev, unsigned count, void *list, unsigned *handle, unsigned short *rc);
static int MtpDevice_UpdateDeviceFirmware(struct mtp_device *dev, unsigned handle, unsigned short *rc);
static int MtpDevice_GetInterdependentPropDesc(struct mtp_device *dev, unsigned short format, struct mtp_objpropdesc_list_enum **out, unsigned *count, unsigned short *rc);
static int MtpDevice_SendObjectPropList(struct mtp_device *dev, unsigned storage, unsigned parent, unsigned short format, uint64_t objsize, unsigned count, struct mtp_objprop *list, unsigned *out_storage, unsigned *out_parent, unsigned *out_handle, unsigned *failed, unsigned short *rc);
static int MtpDevice_op52(struct mtp_device *dev, struct mtp_op **out);
static int MtpDevice_op53(struct mtp_device *dev, struct mtp_objinfo **out);
static int MtpDevice_op54(struct mtp_device *dev, unsigned *out);
static int MtpDevice_op55(struct mtp_device *dev, int *out);
static int MtpDevice_op56(struct mtp_device *dev, int *out);
static int MtpDevice_op57(struct mtp_device *dev);
static int MtpDevice_op58(struct mtp_device *dev, unsigned timeout, unsigned long_timeout);
static int MtpDevice_ResetSession(struct mtp_device *dev);
static int MtpDevice_op60(struct mtp_device *dev);
static int MtpDevice_ApplyQuirks(struct mtp_device *dev, struct mtp_devinfo *info, unsigned short *type, unsigned *major, unsigned *minor);
static int MtpDevice_op62(struct mtp_device *dev, unsigned short *quirk);
static int MtpDevice_op63(struct mtp_device *dev, int *a, int *b);

static int mtp_enum_1000(struct mtp_op *o)
{
	int hr = 0;
	unsigned short code = 0x1000;
	unsigned count = 0;
	unsigned i;

	if (o != NULL && (hr = o->get_code(o, &code)) == 0) {
		if ((hr = o->get_nparams(o, &count)) != 0)
			return hr;
		if (count != 0) {
			for (i = 0; i < count; i++) {
				unsigned item = 0;
				if ((hr = o->get_param(o, i, &item)) != 0)
					break;
			}
		}
	}
	return hr;
}

static int mtp_enum_2000(struct mtp_resp *o)
{
	int hr = 0;
	unsigned short code = 0x2000;
	unsigned count = 0;
	unsigned i;

	if (o != NULL && (hr = o->get_code(o, &code)) == 0) {
		if ((hr = o->get_nparams(o, &count)) != 0)
			return hr;
		if (count != 0) {
			for (i = 0; i < count; i++) {
				unsigned item = 0;
				if ((hr = o->get_param(o, i, &item)) != 0)
					break;
			}
		}
	}
	return hr;
}

static int mtp_enum_4000(struct mtp_event *o)
{
	int hr = 0;
	unsigned short code = 0x4000;
	unsigned count = 0;
	unsigned i;

	if (o != NULL && (hr = o->get_code(o, &code)) == 0) {
		if ((hr = o->get_nparams(o, &count)) != 0)
			return hr;
		if (count != 0) {
			for (i = 0; i < count; i++) {
				unsigned item = 0;
				if ((hr = o->get_param(o, i, &item)) != 0)
					break;
			}
		}
	}
	return hr;
}

int mtp_is_connected(struct mtp_device *dev)
{
	return dev->d->t != NULL;
}

int mtp_in_session(struct mtp_device *dev)
{
	return dev->d->session != 0;
}

int mtp_device_create(struct mtp_device *dev)
{
	int err = 0;

	if ((dev->d = malloc(sizeof(*dev->d))) == NULL)
		err = 26;
	else {
		dev->d->session = 0;
		dev->d->tranid = 1;
		dev->d->x8 = 0;
		dev->d->xc = 0;
		dev->d->x10 = 0;
		dev->d->t = NULL;
		dev->d->xb0 = 0;
		dev->d->xb4 = 0;
		dev->d->xb8 = 0;
		buffer_init(&dev->d->buf);
		mtp_op_init(&dev->d->op);
		mtp_resp_init(&dev->d->resp);
		dev->ops[0] = MtpDevice_Connect;
		dev->ops[1] = MtpDevice_Disconnect;
		dev->ops[2] = MtpDevice_GetDeviceInfo;
		dev->ops[3] = MtpDevice_OpenSession;
		dev->ops[4] = MtpDevice_CloseSession;
		dev->ops[5] = MtpDevice_GetStorageIDs;
		dev->ops[6] = MtpDevice_GetStorageInfo;
		dev->ops[7] = MtpDevice_GetNumObjects;
		dev->ops[8] = MtpDevice_GetObjectHandles;
		dev->ops[9] = MtpDevice_GetObjectInfo;
		dev->ops[10] = MtpDevice_GetObject;
		dev->ops[11] = MtpDevice_DeleteObject;
		dev->ops[12] = MtpDevice_SendObjectInfo;
		dev->ops[13] = MtpDevice_InitiateCapture;
		dev->ops[14] = MtpDevice_FormatStore;
		dev->ops[15] = MtpDevice_op15;
		dev->ops[16] = MtpDevice_SelfTest;
		dev->ops[17] = MtpDevice_SetObjectProtection;
		dev->ops[18] = MtpDevice_PowerDown;
		dev->ops[19] = MtpDevice_GetDevicePropDesc;
		dev->ops[20] = MtpDevice_GetDevicePropValue;
		dev->ops[21] = MtpDevice_SetDevicePropValue;
		dev->ops[22] = MtpDevice_ResetDevicePropValue;
		dev->ops[23] = MtpDevice_TerminateCapture;
		dev->ops[24] = MtpDevice_MoveObject;
		dev->ops[25] = MtpDevice_CopyObject;
		dev->ops[26] = MtpDevice_GetPartialObject;
		dev->ops[27] = MtpDevice_InitiateOpenCapture;
		dev->ops[28] = MtpDevice_op28;
		dev->ops[29] = MtpDevice_op29;
		dev->ops[30] = MtpDevice_op30;
		dev->ops[31] = MtpDevice_op31;
		dev->ops[32] = MtpDevice_op32;
		dev->ops[33] = MtpDevice_op33;
		dev->ops[34] = MtpDevice_op34;
		dev->ops[35] = MtpDevice_op35;
		dev->ops[36] = MtpDevice_op36;
		dev->ops[37] = MtpDevice_op37;
		dev->ops[38] = MtpDevice_op38;
		dev->ops[39] = MtpDevice_GetObjectReferences;
		dev->ops[40] = MtpDevice_SetObjectReferences;
		dev->ops[41] = MtpDevice_GetObjectPropDesc;
		dev->ops[42] = MtpDevice_GetObjectPropertiesSupported;
		dev->ops[43] = MtpDevice_GetObjectPropValue;
		dev->ops[44] = MtpDevice_SetObjectPropValue;
		dev->ops[45] = MtpDevice_ResetObjectPropValue;
		dev->ops[46] = MtpDevice_op46;
		dev->ops[47] = MtpDevice_op47;
		dev->ops[48] = MtpDevice_SetObjectPropList;
		dev->ops[49] = MtpDevice_UpdateDeviceFirmware;
		dev->ops[50] = MtpDevice_GetInterdependentPropDesc;
		dev->ops[51] = MtpDevice_SendObjectPropList;
		dev->ops[52] = MtpDevice_op52;
		dev->ops[53] = MtpDevice_op53;
		dev->ops[54] = MtpDevice_op54;
		dev->ops[55] = MtpDevice_op55;
		dev->ops[56] = MtpDevice_op56;
		dev->ops[57] = MtpDevice_op57;
		dev->ops[58] = MtpDevice_op58;
		dev->ops[59] = MtpDevice_ResetSession;
		dev->ops[60] = MtpDevice_op60;
		dev->ops[61] = MtpDevice_ApplyQuirks;
		dev->ops[62] = MtpDevice_op62;
		dev->ops[63] = MtpDevice_op63;
	}
	return err;
}

void mtp_device_destroy(struct mtp_device *dev)
{
	if (dev != NULL && dev->d != NULL) {
		if (mtp_is_connected(dev))
			dev->ops[1](dev);
		if (dev->d->buf.ptr != NULL)
			buffer_free(&dev->d->buf);
		mtp_op_deinit(&dev->d->op);
		mtp_resp_deinit(&dev->d->resp);
		free(dev->d);
		dev->d = NULL;
	}
}

static int MtpDevice_Connect(struct mtp_device *dev, void *arg, int a, int b)
{
	int hr = 0;
	int opened = 0;
	unsigned type = 0;

	if (arg == NULL)
		return 24;
	hr = mtp_transport_type(dev, arg, &type);
	MTP_CHK(hr);
	dev->d->t = malloc(sizeof(*dev->d->t));
	{ int _t = (unsigned short)type; if (_t < 0) opened = 0; }
	hr = mtp_transport_init(dev->d->t, 0);
	MTP_CHK(hr);
	hr = dev->d->t->open(dev->d->t, arg, a, b);
	MTP_CHK(hr);
	opened = 1;
	hr = dev->d->buf.alloc(&dev->d->buf, 0x2000);
	MTP_CHK(hr);
	dev->d->tranid = 1;
	dev->d->session = 0;
out:
	if (hr != 0 && dev->d->t != NULL) {
		if (opened)
			dev->d->t->close(dev->d->t);
		dev->d->t = NULL;
	}
	return hr;
}

static int MtpDevice_Disconnect(struct mtp_device *dev)
{
	unsigned short rc;
	int state = 0;

	if (dev->d->t != NULL) {
		dev->d->t->cancel(dev->d->t);
		if (dev->d->xb0 != 0)
			dev->ops[32](dev);
		dev->ops[56](dev, &state);
		if (state == 1) {
			int _t;
			rc = 0x2001;
			dev->ops[4](dev, &rc);
			_t = rc;
			if (_t < 0)
				state = 0;
		}
		dev->d->t->close(dev->d->t);
		mtp_transport_deinit(dev->d->t);
		free(dev->d->t);
		dev->d->t = NULL;
	}
	dev->d->session = 0;
	dev->d->tranid = 1;
	dev->d->xb0 = 0;
	return 0;
}

static int MtpDevice_GetDeviceInfo(struct mtp_device *dev, struct mtp_devinfo **out, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	struct mtp_devinfo *info = NULL;

	if (rc == NULL || out == NULL)
		return 24;
	*out = NULL;
	dev->d->op.set_code(&dev->d->op, 0x1001, 1);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(737, hr);
	else if ((info = malloc(sizeof(*info))) == NULL)
		hr = 26;
	else {
		mtp_devinfo_init(info);
		if ((hr = info->parse(info, dev->d->buf.data(&dev->d->buf), len)) == 0)
			*out = info;
	}
	if (hr != 0 && info != NULL) {
		mtp_devinfo_free(info);
		free(info);
	}
	return hr;
}

static int mtp_open_session(struct mtp_device *dev, unsigned id, unsigned short *rc)
{
	int hr;

	dev->d->op.set_code(&dev->d->op, 0x1002, 1);
	dev->d->op.add_param(&dev->d->op, id);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	return hr;
}

static int MtpDevice_OpenSession(struct mtp_device *dev, unsigned id, unsigned short *rc)
{
	int hr;
	unsigned short code;

	if (rc == NULL || id == 0)
		return 24;
	if (mtp_in_session(dev))
		hr = 1;
	else {
		*rc = 0;
		if ((hr = mtp_open_session(dev, id, rc)) == 23 && *rc == 0x201e) {
			dev->d->op.set_code(&dev->d->op, 0x1010, 1);
			dev->d->op.set_tranid(&dev->d->op, dev->d->tranid);
			dev->d->resp.reset(&dev->d->resp);
			hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
			if (hr == 5)
				goto out;
			else if (hr != 0) {
				if (hr != 0)
					goto out;
			}
			if (hr == 0) {
				hr = dev->d->t->get_resp(dev->d->t, &dev->d->resp);
				dev->d->resp.get_code(&dev->d->resp, &code);
				if (hr == 0) {
					MtpDevice_ResetSession(dev);
					hr = mtp_open_session(dev, id, rc);
				}
			}
		}
	}
out:
	if (hr != 0)
		dev->d->session = 0;
	else
		dev->d->session = id;
	return hr;
}

static int MtpDevice_CloseSession(struct mtp_device *dev, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1003, 1);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0) {
		if (hr != 5)
			MTP_REASON(896, hr);
	} else {
		dev->d->session = 0;
		dev->d->tranid = 1;
	}
	return hr;
}

static int MtpDevice_GetStorageIDs(struct mtp_device *dev, unsigned *count, unsigned **ids, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	unsigned n;

	if (count == NULL || ids == NULL || rc == NULL)
		return 24;
	*ids = NULL;
	*count = 0;
	dev->d->op.set_code(&dev->d->op, 0x1004, 1);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(952, hr);
	else {
		n = *(unsigned *)dev->d->buf.data(&dev->d->buf);
		if (len < (n + 1) * sizeof(unsigned))
			hr = 6;
		else if ((unsigned long long)n * sizeof(unsigned) > 0xffffffffULL)
			hr = 25;
		else if ((*ids = malloc(n * sizeof(unsigned))) == NULL)
			hr = 26;
		else {
			memcpy(*ids, (unsigned *)dev->d->buf.data(&dev->d->buf) + 1, n * sizeof(unsigned));
			*count = n;
		}
	}
	return hr;
}

static int MtpDevice_GetStorageInfo(struct mtp_device *dev, unsigned id, struct mtp_storageinfo **out, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	struct mtp_storageinfo *si = NULL;

	if (rc == NULL || out == NULL)
		return 24;
	*out = NULL;
	dev->d->op.set_code(&dev->d->op, 0x1005, 1);
	dev->d->op.add_param(&dev->d->op, id);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1046, hr);
	else if ((si = malloc(sizeof(*si))) == NULL)
		hr = 26;
	else {
		mtp_storageinfo_init(si);
		if ((hr = si->parse(si, dev->d->buf.data(&dev->d->buf), len, id)) == 0)
			*out = si;
	}
	if (hr != 0 && si != NULL) {
		mtp_storageinfo_free(si);
		free(si);
	}
	return hr;
}

static int MtpDevice_GetNumObjects(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned parent, unsigned *count, unsigned short *rc)
{
	int hr;

	if (count == NULL || rc == NULL)
		return 24;
	*count = 0;
	dev->d->op.set_code(&dev->d->op, 0x1006, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, format);
	dev->d->op.add_param(&dev->d->op, parent);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1117, hr);
	else
		hr = dev->d->resp.get_param(&dev->d->resp, 0, count);
	return hr;
}

static int MtpDevice_GetObjectHandles(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned parent, unsigned *count, unsigned **handles, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	unsigned n;

	if (rc == NULL)
		return 24;
	*handles = NULL;
	*count = 0;
	dev->d->op.set_code(&dev->d->op, 0x1007, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, format);
	dev->d->op.add_param(&dev->d->op, parent);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0) {
		if (hr != 23)
			MTP_REASON(1176, hr);
	} else {
		n = *(unsigned *)dev->d->buf.data(&dev->d->buf);
		if (len < (n + 1) * sizeof(unsigned))
			hr = 6;
		else if ((unsigned long long)n * sizeof(unsigned) > 0xffffffffULL)
			hr = 25;
		else if ((*handles = malloc(n * sizeof(unsigned))) == NULL)
			hr = 26;
		else {
			memcpy(*handles, (unsigned *)dev->d->buf.data(&dev->d->buf) + 1, n * sizeof(unsigned));
			*count = n;
		}
	}
	return hr;
}

static int MtpDevice_GetObjectInfo(struct mtp_device *dev, unsigned handle, struct mtp_objinfo **out, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	struct mtp_objinfo *oi = NULL;

	if (rc == NULL || out == NULL)
		return 24;
	*out = NULL;
	dev->d->op.set_code(&dev->d->op, 0x1008, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1278, hr);
	else if ((oi = malloc(sizeof(*oi))) == NULL)
		hr = 26;
	else {
		mtp_objinfo_init(oi);
		if ((hr = oi->parse(oi, dev->d->buf.data(&dev->d->buf), len, handle)) == 0)
			*out = oi;
	}
	if (hr != 0 && oi != NULL) {
		mtp_objinfo_free(oi);
		free(oi);
	}
	return hr;
}

static int MtpDevice_GetObject(struct mtp_device *dev, unsigned handle, void *buf, unsigned size, unsigned *nread, unsigned short *rc)
{
	int hr = 0;
	unsigned short code;
	unsigned len = 0;
	int empty = 0;

	if (buf == NULL || size == 0 || nread == NULL || rc == NULL)
		return 24;
	*nread = 0;
	*rc = 0x2000;
	dev->d->op.set_code(&dev->d->op, 0x100a, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	if ((hr = dev->d->t->data_begin(dev->d->t, &len)) == 4)
		empty = 1;
	else {
		MTP_CHK(hr);
		if (len > size) {
			hr = 18;
			dev->d->t->data_abort(dev->d->t);
			goto out;
		}
		hr = dev->d->t->data_read(dev->d->t, buf, size, nread);
		MTP_CHK(hr);
		hr = dev->d->t->data_end(dev->d->t);
		MTP_CHK(hr);
	}
	hr = dev->d->t->get_resp(dev->d->t, &dev->d->resp);
	MTP_CHK(hr);
	dev->d->resp.get_code(&dev->d->resp, &code);
	if (empty && code == 0x2001) {
		hr = 17;
		goto out;
	}
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (*rc != 0x2001)
		hr = 23;
out:
	return hr;
}

static int MtpDevice_DeleteObject(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x100b, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1452, hr);
	return hr;
}

static int MtpDevice_SendObjectInfo(struct mtp_device *dev, unsigned storage, unsigned parent, struct mtp_objinfo *src, unsigned *out_storage, unsigned *out_parent, unsigned *out_handle, unsigned short *rc)
{
	int hr;
	struct mtp_objinfo oi;
	unsigned len;
	unsigned n;

	if (src == NULL || out_storage == NULL || out_parent == NULL || out_handle == NULL || rc == NULL)
		return 24;
	mtp_objinfo_init(&oi);
	hr = oi.copy(&oi, src);
	MTP_CHK(hr);
	len = 0;
	hr = oi.serialize(&oi, dev->d->buf.data(&dev->d->buf), dev->d->buf.size(&dev->d->buf), &len);
	MTP_CHK(hr);
	if (dev->d->x8 == 4)
		dev->d->op.set_code(&dev->d->op, 0x9005, 1);
	else
		dev->d->op.set_code(&dev->d->op, 0x100c, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, parent);
	hr = mtp_execute(dev, 0, 0, len);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1533, hr);
	else {
		dev->d->resp.get_nparams(&dev->d->resp, &n);
		if (n < 3)
			hr = 16;
		else {
			dev->d->resp.get_param(&dev->d->resp, 0, out_storage);
			dev->d->resp.get_param(&dev->d->resp, 1, out_parent);
			dev->d->resp.get_param(&dev->d->resp, 2, out_handle);
		}
	}
out:
	return hr;
}

static int MtpDevice_InitiateCapture(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x100e, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1592, hr);
	return hr;
}

static int MtpDevice_FormatStore(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x100f, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1632, hr);
	return hr;
}

static int MtpDevice_op15(struct mtp_device *dev, void *arg)
{
	int hr;

	if (arg == NULL)
		return 24;
	if (!mtp_is_connected(dev))
		hr = 10;
	else
		hr = dev->d->t->f24(dev->d->t, arg);
	return hr;
}

static int MtpDevice_ResetSession(struct mtp_device *dev)
{
	int hr = 0;

	dev->d->session = 0;
	dev->d->tranid = 1;
	dev->d->xb0 = 0;
	return hr;
}

static int MtpDevice_op60(struct mtp_device *dev)
{
	int hr;
	struct mtp_transport *t = dev->d->t;

	if (t != NULL) {
		if ((hr = t->f50(t)) != 0)
			return hr;
	} else
		hr = 10;
	return hr;
}

static int MtpDevice_SelfTest(struct mtp_device *dev, unsigned short type, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1011, 1);
	dev->d->op.add_param(&dev->d->op, type);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1742, hr);
	return hr;
}

static int MtpDevice_SetObjectProtection(struct mtp_device *dev, unsigned handle, unsigned short prot, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1012, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, prot);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1784, hr);
	return hr;
}

static int MtpDevice_PowerDown(struct mtp_device *dev, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1013, 1);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1822, hr);
	return hr;
}

static int MtpDevice_GetDevicePropDesc(struct mtp_device *dev, unsigned prop, struct mtp_propdesc **out, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	struct mtp_propdesc *pd = NULL;

	if (out == NULL || rc == NULL)
		return 24;
	*out = NULL;
	dev->d->op.set_code(&dev->d->op, 0x1014, 1);
	dev->d->op.add_param(&dev->d->op, prop);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1867, hr);
	else if ((pd = malloc(sizeof(*pd))) == NULL)
		hr = 26;
	else {
		mtp_propdesc_init(pd);
		if ((hr = pd->parse(pd, dev->d->buf.data(&dev->d->buf), len)) == 0)
			*out = pd;
	}
	if (hr != 0 && pd != NULL) {
		mtp_propdesc_free(pd);
		free(pd);
	}
	return hr;
}

static int MtpDevice_GetDevicePropValue(struct mtp_device *dev, unsigned prop, unsigned short type, void *value, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	void *p;

	if (value == NULL || rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1015, 1);
	dev->d->op.add_param(&dev->d->op, prop);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(1931, hr);
	else {
		p = dev->d->buf.data(&dev->d->buf);
		hr = mtp_propval_read(&p, len, type, value);
	}
out:
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_SetDevicePropValue(struct mtp_device *dev, unsigned prop, void *value, unsigned short *rc)
{
	int hr = 0;
	unsigned size = 0;
	void *p;
	int len;

	if (rc == NULL)
		return 24;
	hr = mtp_propval_size(value, &size);
	MTP_CHK(hr);
	hr = dev->d->buf.alloc(&dev->d->buf, size);
	MTP_CHK(hr);
	p = dev->d->buf.data(&dev->d->buf);
	hr = mtp_propval_write(&p, dev->d->buf.size(&dev->d->buf), value);
	MTP_CHK(hr);
	{
		len = (char *)p - (char *)dev->d->buf.data(&dev->d->buf);
		dev->d->op.set_code(&dev->d->op, 0x1016, 1);
		dev->d->op.add_param(&dev->d->op, prop);
		hr = mtp_execute(dev, 0, 0, len);
		dev->d->resp.get_code(&dev->d->resp, rc);
		if (hr != 0)
			MTP_REASON(2012, hr);
	}
out:
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_ResetDevicePropValue(struct mtp_device *dev, unsigned prop, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1017, 1);
	dev->d->op.add_param(&dev->d->op, prop);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2059, hr);
	return hr;
}

static int MtpDevice_TerminateCapture(struct mtp_device *dev, unsigned tranid, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1018, 1);
	dev->d->op.add_param(&dev->d->op, tranid);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2099, hr);
	return hr;
}

static int MtpDevice_MoveObject(struct mtp_device *dev, unsigned handle, unsigned storage, unsigned parent, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x1019, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, parent);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2143, hr);
	return hr;
}

static int MtpDevice_CopyObject(struct mtp_device *dev, unsigned handle, unsigned storage, unsigned parent, unsigned *newhandle, unsigned short *rc)
{
	int hr;

	if (newhandle == NULL || rc == NULL)
		return 24;
	*newhandle = 0;
	dev->d->op.set_code(&dev->d->op, 0x101a, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, parent);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2190, hr);
	else
		hr = dev->d->resp.get_param(&dev->d->resp, 0, newhandle);
	return hr;
}

static int MtpDevice_GetPartialObject(struct mtp_device *dev, unsigned handle, unsigned offset, void *buf, unsigned size, unsigned *nread, unsigned short *rc)
{
	int hr = 0;
	unsigned short code;
	unsigned len = 0;
	unsigned actual;
	int empty = 0;

	if (buf == NULL || size == 0 || nread == NULL || rc == NULL)
		return 24;
	*nread = 0;
	dev->d->op.set_code(&dev->d->op, 0x101b, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, offset);
	dev->d->op.add_param(&dev->d->op, size);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	if ((hr = dev->d->t->data_begin(dev->d->t, &len)) == 4)
		empty = 1;
	else {
		MTP_CHK(hr);
		if (len > size) {
			hr = 18;
			dev->d->t->data_abort(dev->d->t);
			goto out;
		}
		hr = dev->d->t->data_read(dev->d->t, buf, size, nread);
		MTP_CHK(hr);
		hr = dev->d->t->data_end(dev->d->t);
		MTP_CHK(hr);
	}
	hr = dev->d->t->get_resp(dev->d->t, &dev->d->resp);
	MTP_CHK(hr);
	dev->d->resp.get_code(&dev->d->resp, &code);
	if (empty && code == 0x2001) {
		hr = 17;
		goto out;
	}
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (*rc != 0x2001) {
		hr = 23;
		goto out;
	}
	actual = 0;
	hr = dev->d->resp.get_param(&dev->d->resp, 0, &actual);
	if (hr != 0)
		hr = 0;
out:
	return hr;
}

static int MtpDevice_InitiateOpenCapture(struct mtp_device *dev, unsigned storage, unsigned short format, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x101c, 1);
	dev->d->op.add_param(&dev->d->op, storage);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2379, hr);
	return hr;
}

static int MtpDevice_GetObjectReferences(struct mtp_device *dev, unsigned handle, unsigned *count, unsigned **refs, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	unsigned n;

	if (count == NULL || refs == NULL || rc == NULL)
		return 24;
	*count = 0;
	*refs = NULL;
	dev->d->op.set_code(&dev->d->op, 0x9810, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0) {
		if (hr != 17 && hr != 23)
			MTP_REASON(2430, hr);
	} else {
		n = *(unsigned *)dev->d->buf.data(&dev->d->buf);
		if (len < (n + 1) * sizeof(unsigned))
			hr = 6;
		else if ((unsigned long long)n * sizeof(unsigned) > 0xffffffffULL)
			hr = 25;
		else if ((*refs = malloc(n * sizeof(unsigned))) == NULL)
			hr = 26;
		else {
			memcpy(*refs, (unsigned *)dev->d->buf.data(&dev->d->buf) + 1, n * sizeof(unsigned));
			*count = n;
		}
	}
	return hr;
}

static int MtpDevice_SetObjectReferences(struct mtp_device *dev, unsigned handle, unsigned count, unsigned *refs, unsigned short *rc)
{
	int hr;
	int locked = 0;
	unsigned size;

	if (refs == NULL || rc == NULL)
		return 24;
	hr = dev->d->t->set_timeouts(dev->d->t, dev->d->xb4, 0, dev->d->xb8, 0);
	MTP_CHK(hr);
	locked = 1;
	dev->d->op.set_code(&dev->d->op, 0x9811, locked);
	dev->d->op.add_param(&dev->d->op, handle);
	if ((unsigned long long)count * sizeof(unsigned) > 0xffffffffULL) {
		hr = 25;
		goto out;
	}
	size = count * sizeof(unsigned) + sizeof(unsigned);
	hr = dev->d->buf.alloc(&dev->d->buf, size);
	MTP_CHK(hr);
	{
		*(unsigned *)dev->d->buf.data(&dev->d->buf) = count;
		memcpy((unsigned *)dev->d->buf.data(&dev->d->buf) + 1, refs, count * sizeof(unsigned));
		hr = mtp_execute(dev, 0, 0, size);
		dev->d->resp.get_code(&dev->d->resp, rc);
		if (hr != 0)
			MTP_REASON(2551, hr);
	}
out:
	if (locked)
		dev->d->t->set_timeouts(dev->d->t, dev->d->xb4, 0, dev->d->xb4, 0);
	return hr;
}

static int MtpDevice_GetObjectPropDesc(struct mtp_device *dev, unsigned prop, unsigned short format, struct mtp_objpropdesc **out, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	void *p;
	struct mtp_objpropdesc *pd = NULL;

	if (out == NULL || rc == NULL)
		return 24;
	*out = NULL;
	dev->d->op.set_code(&dev->d->op, 0x9802, 1);
	dev->d->op.add_param(&dev->d->op, prop);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2610, hr);
	else if ((pd = malloc(sizeof(*pd))) == NULL)
		hr = 26;
	else {
		mtp_objpropdesc_init(pd);
		p = dev->d->buf.data(&dev->d->buf);
		if ((hr = pd->parse(pd, &p, len)) == 0)
			*out = pd;
	}
	if (hr != 0 && pd != NULL) {
		mtp_objpropdesc_free(pd);
		free(pd);
	}
	return hr;
}

static int MtpDevice_GetObjectPropertiesSupported(struct mtp_device *dev, unsigned short format, unsigned *count, unsigned short **props, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	void *p;
	void *arr = NULL;
	unsigned n = 0;

	if (count == NULL || props == NULL || rc == NULL)
		return 24;
	*count = 0;
	*props = NULL;
	dev->d->op.set_code(&dev->d->op, 0x9801, 1);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2680, hr);
	else {
		p = dev->d->buf.data(&dev->d->buf);
		if ((hr = mtp_array_read(&p, len, 2, 4, &arr, &n)) != 0)
			MTP_REASON(2692, hr);
		else {
			*props = arr;
			*count = n;
		}
	}
	if (hr != 0 && arr != NULL) {
		free(arr);
		arr = NULL;
	}
	return hr;
}

static int MtpDevice_GetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, unsigned short type, void *value, unsigned short *rc)
{
	int hr = 0;
	unsigned len = 0;
	void *p;

	if (value == NULL || rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x9803, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, prop);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0) {
		if (hr != 23)
			MTP_REASON(2763, hr);
	} else {
		p = dev->d->buf.data(&dev->d->buf);
		hr = mtp_propval_read(&p, len, type, value);
	}
out:
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_SetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, void *value, unsigned short *rc)
{
	int hr = 0;
	unsigned size = 0;
	void *p;
	int len;

	if (value == NULL || rc == NULL)
		return 24;
	hr = mtp_propval_size(value, &size);
	MTP_CHK(hr);
	hr = dev->d->buf.alloc(&dev->d->buf, size);
	MTP_CHK(hr);
	p = dev->d->buf.data(&dev->d->buf);
	hr = mtp_propval_write(&p, dev->d->buf.size(&dev->d->buf), value);
	MTP_CHK(hr);
	{
		len = (char *)p - (char *)dev->d->buf.data(&dev->d->buf);
		dev->d->op.set_code(&dev->d->op, 0x9804, 1);
		dev->d->op.add_param(&dev->d->op, handle);
		dev->d->op.add_param(&dev->d->op, prop);
		hr = mtp_execute(dev, 0, 0, len);
		dev->d->resp.get_code(&dev->d->resp, rc);
		if (hr != 0)
			MTP_REASON(2851, hr);
	}
out:
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_ResetObjectPropValue(struct mtp_device *dev, unsigned handle, unsigned prop, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x9813, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, prop);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(2900, hr);
	return hr;
}

static int MtpDevice_op46(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned prop, unsigned group, unsigned depth, unsigned *count, struct mtp_objprop **list, unsigned short *rc)
{
	int hr = 0;
	unsigned short code;
	unsigned nread = 0;
	unsigned len = 0;
	unsigned n;
	void *p;
	int empty = 0;
	int locked = 0;

	if (count == NULL || list == NULL || rc == NULL)
		return 24;
	*list = NULL;
	hr = dev->d->t->set_timeouts(dev->d->t, dev->d->xb8, 0, dev->d->xb4, 0);
	MTP_CHK(hr);
	locked = 1;
	dev->d->op.set_code(&dev->d->op, 0x9805, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, format);
	dev->d->op.add_param(&dev->d->op, prop);
	dev->d->op.add_param(&dev->d->op, group);
	dev->d->op.add_param(&dev->d->op, depth);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	if ((hr = dev->d->t->data_begin(dev->d->t, &len)) == 4)
		empty = 1;
	else {
		MTP_CHK(hr);
		if (len != 0xffffffff && len > 0x06400000) {
			hr = 18;
			dev->d->t->data_abort(dev->d->t);
			goto out;
		}
		if ((n = len) == 0xffffffff) {
			hr = mtp_read_all(dev, 0x06400000, &nread);
			MTP_CHK(hr);
			if (nread == 0x06400000) {
				hr = 18;
				dev->ops[32](dev);
				goto out;
			}
		} else {
			hr = dev->d->buf.alloc(&dev->d->buf, n);
			MTP_CHK(hr);
			hr = dev->d->t->data_read(dev->d->t, dev->d->buf.data(&dev->d->buf), len, &nread);
			MTP_CHK(hr);
		}
		hr = dev->d->t->data_end(dev->d->t);
		MTP_CHK(hr);
	}
	hr = dev->d->t->get_resp(dev->d->t, &dev->d->resp);
	MTP_CHK(hr);
	dev->d->resp.get_code(&dev->d->resp, &code);
	if (empty && code == 0x2001) {
		hr = 17;
		goto out;
	}
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (*rc != 0x2001) {
		hr = 23;
		goto out;
	}
	p = dev->d->buf.data(&dev->d->buf);
	hr = mtp_proplist_read(&p, nread, count, list);
out:
	if (locked)
		dev->d->t->set_timeouts(dev->d->t, dev->d->xb4, 0, dev->d->xb4, 0);
	if (hr != 0 && *list != NULL)
		free(*list);
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_op47(struct mtp_device *dev, unsigned handle, unsigned short format, unsigned prop, unsigned group, unsigned depth, unsigned *len)
{
	int hr;
	int locked = 0;

	if (len == NULL)
		return 24;
	hr = dev->d->t->set_timeouts(dev->d->t, dev->d->xb8, 0, dev->d->xb4, 0);
	MTP_CHK(hr);
	locked = 1;
	dev->d->op.set_code(&dev->d->op, 0x9805, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.add_param(&dev->d->op, format);
	dev->d->op.add_param(&dev->d->op, prop);
	dev->d->op.add_param(&dev->d->op, group);
	dev->d->op.add_param(&dev->d->op, depth);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	if ((hr = dev->d->t->data_begin(dev->d->t, len)) == 4) {
		hr = 0;
		*len = 0;
	}
out:
	if (locked)
		dev->d->t->set_timeouts(dev->d->t, dev->d->xb4, 0, dev->d->xb4, 0);
	return hr;
}

static int MtpDevice_SetObjectPropList(struct mtp_device *dev, unsigned count, void *list, unsigned *handle, unsigned short *rc)
{
	int hr = 0;
	unsigned size = 0;
	void *p;
	unsigned n;
	int len;

	if (count == 0 || list == NULL || handle == NULL || rc == NULL)
		return 24;
	*handle = 0;
	hr = mtp_proplist_size(list, count, &size);
	MTP_CHK(hr);
	hr = dev->d->buf.alloc(&dev->d->buf, size);
	MTP_CHK(hr);
	p = dev->d->buf.data(&dev->d->buf);
	hr = mtp_proplist_write(&p, dev->d->buf.size(&dev->d->buf), count, list);
	MTP_CHK(hr);
	{
		len = (char *)p - (char *)dev->d->buf.data(&dev->d->buf);
		dev->d->op.set_code(&dev->d->op, 0x9806, 1);
		hr = mtp_execute(dev, 0, 0, len);
		dev->d->resp.get_code(&dev->d->resp, rc);
		if (hr != 0)
			MTP_REASON(3272, hr);
		else {
			dev->d->resp.get_nparams(&dev->d->resp, &n);
			if (n != 0)
				hr = dev->d->resp.get_param(&dev->d->resp, 0, handle);
		}
	}
out:
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_UpdateDeviceFirmware(struct mtp_device *dev, unsigned handle, unsigned short *rc)
{
	int hr;

	if (rc == NULL)
		return 24;
	dev->d->op.set_code(&dev->d->op, 0x9812, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	hr = mtp_execute(dev, 0, 0, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(3331, hr);
	return hr;
}

static int MtpDevice_GetInterdependentPropDesc(struct mtp_device *dev, unsigned short format, struct mtp_objpropdesc_list_enum **out, unsigned *count, unsigned short *rc)
{
	int hr = 0;
	struct mtp_interdep id;
	unsigned len = 0;
	void *p;

	if (out == NULL || count == NULL)
		return 24;
	*out = NULL;
	*count = 0;
	mtp_interdep_init(&id);
	dev->d->op.set_code(&dev->d->op, 0x9807, 1);
	dev->d->op.add_param(&dev->d->op, format);
	hr = mtp_execute(dev, 0x06400000, &len, 0);
	dev->d->resp.get_code(&dev->d->resp, rc);
	if (hr != 0)
		MTP_REASON(3382, hr);
	else {
		p = dev->d->buf.data(&dev->d->buf);
		if ((hr = id.parse(&id, &p, len)) == 0 && (hr = id.get_enum(&id, out)) == 0) {
			*count = id.get_count(&id);
			mtp_interdep_free(&id);
		}
	}
	dev->d->buf.shrink(&dev->d->buf, 0x100000, 0x2000);
	return hr;
}

static int MtpDevice_SendObjectPropList(struct mtp_device *dev, unsigned storage, unsigned parent, unsigned short format, uint64_t objsize, unsigned count, struct mtp_objprop *list, unsigned *out_storage, unsigned *out_parent, unsigned *out_handle, unsigned *failed, unsigned short *rc)
{
	int hr = 0;
	unsigned size = 0;
	void *p;
	unsigned n;
	int len;

	if (list == NULL || out_storage == NULL || out_parent == NULL || out_handle == NULL || failed == NULL || rc == NULL)
		return 24;
	*failed = 0;
	hr = mtp_proplist_size(list, count, &size);
	MTP_CHK(hr);
	hr = dev->d->buf.alloc(&dev->d->buf, size);
	MTP_CHK(hr);
	p = dev->d->buf.data(&dev->d->buf);
	hr = mtp_proplist_write(&p, dev->d->buf.size(&dev->d->buf), count, list);
	MTP_CHK(hr);
	{
		len = (char *)p - (char *)dev->d->buf.data(&dev->d->buf);
		dev->d->op.set_code(&dev->d->op, 0x9808, 1);
		dev->d->op.add_param(&dev->d->op, storage);
		dev->d->op.add_param(&dev->d->op, parent);
		dev->d->op.add_param(&dev->d->op, format);
		dev->d->op.add_param(&dev->d->op, objsize >> 32);
		dev->d->op.add_param(&dev->d->op, objsize);
		hr = mtp_execute(dev, 0, 0, len);
		dev->d->resp.get_code(&dev->d->resp, rc);
		if (hr != 0)
			MTP_REASON(3519, hr);
		else if (*rc == 0x2001) {
			dev->d->resp.get_nparams(&dev->d->resp, &n);
			if (n < 3)
				hr = 16;
			else {
				dev->d->resp.get_param(&dev->d->resp, 0, out_storage);
				dev->d->resp.get_param(&dev->d->resp, 1, out_parent);
				dev->d->resp.get_param(&dev->d->resp, 2, out_handle);
			}
		} else {
			dev->d->resp.get_nparams(&dev->d->resp, &n);
			if (n > 3)
				hr = dev->d->resp.get_param(&dev->d->resp, 3, failed);
		}
	}
out:
	return hr;
}

static int MtpDevice_op52(struct mtp_device *dev, struct mtp_op **out)
{
	int hr = 0;
	struct mtp_op *o;

	if (out == NULL)
		return 24;
	*out = NULL;
	if ((o = malloc(sizeof(*o))) == NULL)
		hr = 26;
	else {
		mtp_op_init(o);
		*out = o;
	}
	return hr;
}

static int MtpDevice_op53(struct mtp_device *dev, struct mtp_objinfo **out)
{
	int hr = 0;
	struct mtp_objinfo *oi;

	if (out == NULL)
		return 24;
	*out = NULL;
	if ((oi = malloc(sizeof(*oi))) == NULL)
		hr = 26;
	else {
		mtp_objinfo_init(oi);
		*out = oi;
	}
	return hr;
}

static int MtpDevice_op54(struct mtp_device *dev, unsigned *out)
{
	if (out == NULL)
		return 24;
	*out = dev->d->tranid - 1;
	return 0;
}

unsigned mtp_next_tranid(struct mtp_device *dev)
{
	unsigned id;

	if (mtp_in_session(dev)) {
		if (dev->d->tranid == 0xfffffffe) {
			id = 0xfffffffe;
			dev->d->tranid = 1;
		} else
			id = dev->d->tranid++;
	} else
		id = 0;
	return id;
}

static int MtpDevice_op55(struct mtp_device *dev, int *out)
{
	int hr;

	if (out != NULL) {
		*out = mtp_is_connected(dev);
		hr = 0;
	} else
		hr = 24;
	return hr;
}

static int MtpDevice_op56(struct mtp_device *dev, int *out)
{
	if (out == NULL)
		return 24;
	if (dev->d->session != 0)
		*out = 1;
	else
		*out = 0;
	return 0;
}

static int MtpDevice_op57(struct mtp_device *dev)
{
	int hr;
	unsigned short code = 0x2000;

	if (!mtp_is_connected(dev))
		hr = 10;
	else
		hr = dev->d->t->f20(dev->d->t, &code);
	return hr;
}

static int MtpDevice_op58(struct mtp_device *dev, unsigned timeout, unsigned long_timeout)
{
	int hr;

	if (!mtp_is_connected(dev)) {
		hr = 10;
		goto out;
	}
	hr = dev->d->t->set_timeouts(dev->d->t, timeout, 0, timeout, 0);
	MTP_CHK(hr);
	dev->d->xb4 = timeout;
	dev->d->xb8 = long_timeout;
out:
	return hr;
}

int mtp_transport_type(struct mtp_device *dev, void *arg, unsigned *type)
{
	if (arg == NULL || type == NULL)
		return 24;
	*type = 0;
	return 0;
}

static int MtpDevice_ApplyQuirks(struct mtp_device *dev, struct mtp_devinfo *info, unsigned short *type, unsigned *major, unsigned *minor)
{
	int hr = 0;
	char buf[256];
	struct {
		int (*ops[41])();
	} drm;
	wchar_t *model = NULL;
	wchar_t *version = NULL;
	wchar_t *manufacturer = NULL;
	char *end;
	wchar_t *p;
	unsigned maj;
	unsigned min;
	short quirk;

	if (info == NULL)
		return 24;
	dev->d->x8 = *type;
	dev->d->xc = 0;
	dev->d->x10 = 0;
	hr = info->get_model(info, &model);
	MTP_CHK(hr);
	hr = info->get_device_version(info, &version);
	MTP_CHK(hr);
	hr = info->get_manufacturer(info, &manufacturer);
	MTP_CHK(hr);
	if (wcscmp(model, L"DC4800 Zoom Digital Device") == 0)
		dev->d->x8 = 1;
	if (wcscmp(model, L"Kodak mc3") == 0)
		dev->d->x8 = 4;
	else if (wcsstr(model, L"Sony") != NULL) {
		wcstombs(buf, version, sizeof(buf) - 1);
		maj = strtoul(buf, &end, 10);
		if (*end == '.')
			min = strtoul(end + 1, NULL, 0);
		else
			min = 0;
		if (maj != 0 || min != 0) {
			dev->d->x8 = 3;
			dev->d->xc = maj;
			dev->d->x10 = min;
		}
	} else if (wcsstr(model, L"Canon Digital Camera") != NULL) {
		wcstombs(buf, version, sizeof(buf) - 1);
		maj = strtoul(buf, &end, 10);
		if (*end == '.')
			min = strtoul(end + 1, NULL, 0);
		else
			min = 0;
		if (maj != 0 || min != 0) {
			dev->d->x8 = 6;
			dev->d->xc = maj;
			dev->d->x10 = min;
		}
	} else if (wcsstr(manufacturer, L"Nikon") != NULL && wcscmp(model, L"E2500") == 0) {
		if ((p = wcsrchr(version, 'v')) != NULL) {
			wcstombs(buf, p + 1, sizeof(buf) - 1);
			maj = strtoul(buf, &end, 10);
			if (*end == '.')
				min = strtoul(end + 1, NULL, 0);
			else
				min = 0;
			if (maj != 0 || min != 0) {
				dev->d->x8 = 2;
				dev->d->xc = maj;
				dev->d->x10 = min;
			}
		}
	} else if ((p = wcsstr(version, L"%")) != NULL && (p = wcsstr(p, L"OUT_PAD:128")) != NULL && wcsstr(p, L"%") != NULL) {
		dev->d->x8 = 5;
		dev->d->xc = 0;
		dev->d->x10 = 0;
	}
	quirk = dev->d->x8;
	if (type != NULL)
		*type = quirk;
	if (major != NULL)
		*major = dev->d->xc;
	if (minor != NULL)
		*minor = dev->d->x10;
	if (dev->d->t != NULL) {
		mtp_drm_init((struct mtp_device *)&drm);
		drm.ops[38](&drm, info, type, major, minor);
		hr = dev->d->t->f28(dev->d->t, &drm);
	}
out:
	free(model);
	free(version);
	free(manufacturer);
	return hr;
}

static int MtpDevice_op62(struct mtp_device *dev, unsigned short *quirk)
{
	if (quirk == NULL)
		return 24;
	*quirk = dev->d->x8;
	return 0;
}

static int MtpDevice_op63(struct mtp_device *dev, int *a, int *b)
{
	if (a == NULL || b == NULL)
		return 24;
	*a = dev->d->xc;
	*b = dev->d->x10;
	return 0;
}

int mtp_read_all(struct mtp_device *dev, unsigned limit, unsigned *len)
{
	int hr = 0;
	int done = 0;
	unsigned total = 0;
	unsigned n = 0;

	if (len == NULL)
		return 24;
	*len = 0;
	while (!done && total < limit) {
		n = 0;
		hr = dev->d->t->data_read(dev->d->t, (char *)dev->d->buf.data(&dev->d->buf) + total,
		    dev->d->buf.size(&dev->d->buf) - total, &n);
		MTP_CHK(hr);
		total += n;
		if (total < dev->d->buf.size(&dev->d->buf))
			done = 1;
		else {
			unsigned step = dev->d->buf.size(&dev->d->buf) + 0x100000;
			unsigned pct = dev->d->buf.size(&dev->d->buf) * 12 / 10;
			unsigned want = pct;

			if (want < step)
				want = step;
			if (want > limit)
				want = limit;
			hr = dev->d->buf.grow(&dev->d->buf, want);
			MTP_CHK(hr);
		}
	}
	*len = total;
out:
	return hr;
}

int mtp_execute(struct mtp_device *dev, unsigned rsize, unsigned *len, unsigned wlen)
{
	int hr = 0;
	unsigned short opcode;
	unsigned short code;
	int empty = 0;
	unsigned n = 0;
	unsigned rid;
	unsigned tid;

	dev->d->op.get_code(&dev->d->op, &opcode);
	if (rsize != 0 && wlen != 0) {
		hr = 24;
		goto out;
	}
	if (rsize != 0 && len == NULL) {
		hr = 24;
		goto out;
	}
	dev->d->resp.reset(&dev->d->resp);
	if (!mtp_is_connected(dev)) {
		hr = 10;
		goto out;
	}
	dev->d->op.set_tranid(&dev->d->op, tid = mtp_next_tranid(dev));
	mtp_enum_1000(&dev->d->op);
	if ((hr = dev->d->t->send_op(dev->d->t, &dev->d->op)) == 5)
		goto out;
	MTP_CHK(hr);
	if (rsize != 0) {
		n = 0;
		*len = 0;
		if ((hr = dev->d->t->data_begin(dev->d->t, &n)) == 4) {
			empty = 1;
			goto resp;
		}
		MTP_CHK(hr);
		if (n == 0xffffffff) {
			if (rsize < 1024 || rsize > 0x100000) {
				hr = 19;
				goto out;
			}
			n = rsize / 1024 * 1024;
		} else if (n > rsize) {
			hr = 15;
			goto out;
		}
		hr = dev->d->buf.alloc(&dev->d->buf, n);
		MTP_CHK(hr);
		hr = dev->d->t->data_read(dev->d->t, dev->d->buf.data(&dev->d->buf), n, len);
	} else {
		if (wlen == 0)
			goto resp;
		hr = dev->d->t->data_send_begin(dev->d->t, wlen);
		MTP_CHK(hr);
		hr = dev->d->t->data_write(dev->d->t, dev->d->buf.data(&dev->d->buf), wlen);
	}
	MTP_CHK(hr);
	hr = dev->d->t->data_end(dev->d->t);
	MTP_CHK(hr);
resp:
	hr = dev->d->t->get_resp(dev->d->t, &dev->d->resp);
	MTP_CHK(hr);
	mtp_enum_2000(&dev->d->resp);
	dev->d->resp.get_tranid(&dev->d->resp, &rid);
	if (rid != tid) {
		fs_log("MTP", 2, "ExecuteSimpleCommand: ERROR, TRANSACTION MISMATCH, write=%d, read=%d", tid, rid);
		hr = 34;
		goto out;
	}
	dev->d->resp.get_code(&dev->d->resp, &code);
	if (empty && code == 0x2001) {
		hr = 17;
		goto out;
	}
	if (code != 0x2001)
		hr = 23;
out:
	return hr;
}

static int MtpDevice_op28(struct mtp_device *dev, unsigned handle, unsigned *len)
{
	int hr;

	if (len == NULL)
		return 24;
	*len = 0;
	dev->d->op.set_code(&dev->d->op, 0x1009, 1);
	dev->d->op.add_param(&dev->d->op, handle);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	hr = dev->d->t->data_begin(dev->d->t, len);
	if (hr == 4) {
		hr = 0;
		*len = 0;
		dev->d->xb0 = 0;
	} else if (hr == 0)
		dev->d->xb0 = 1;
out:
	return hr;
}

static int MtpDevice_op29(struct mtp_device *dev, unsigned len)
{
	int hr;

	dev->d->op.set_code(&dev->d->op, 0x100d, 1);
	dev->d->op.set_tranid(&dev->d->op, mtp_next_tranid(dev));
	hr = dev->d->t->send_op(dev->d->t, &dev->d->op);
	MTP_CHK(hr);
	hr = dev->d->t->data_send_begin(dev->d->t, len);
	MTP_CHK(hr);
	do { dev->d->xb0 = 1; } while (0);
out:
	return hr;
}

static int MtpDevice_op30(struct mtp_device *dev, void *buf, unsigned size, unsigned *nread)
{
	if (buf == NULL || nread == NULL)
		return 24;
	*nread = 0;
	if (!dev->d->xb0 && size != 0)
		return 10;
	return dev->d->t->data_read(dev->d->t, buf, size, nread);
}

static int MtpDevice_op31(struct mtp_device *dev, void *buf, unsigned len)
{
	int hr;

	if (buf == NULL)
		hr = 24;
	else if (!dev->d->xb0)
		hr = 10;
	else
		hr = dev->d->t->data_write(dev->d->t, buf, len);
	return hr;
}

static int MtpDevice_op32(struct mtp_device *dev)
{
	int hr;

	if (!dev->d->xb0) {
		hr = 10;
		goto out;
	}
	hr = dev->d->t->data_abort(dev->d->t);
	MTP_CHK(hr);
	dev->d->xb0 = 0;
out:
	return hr;
}

static int MtpDevice_op33(struct mtp_device *dev)
{
	int hr = 5;

	if (dev->d->t != NULL)
		hr = dev->d->t->f48(dev->d->t);
	return hr;
}

static int MtpDevice_op34(struct mtp_device *dev, struct mtp_resp **resp)
{
	int hr;

	if (resp == NULL)
		return 24;
	*resp = NULL;
	if (dev->d->xb0) {
		hr = dev->d->t->data_end(dev->d->t);
		MTP_CHK(hr);
		dev->d->xb0 = 0;
	}
	if ((*resp = malloc(sizeof(**resp))) == NULL)
		hr = 26;
	else {
		mtp_resp_init(*resp);
		hr = dev->d->t->get_resp(dev->d->t, *resp);
	}
out:
	if (hr != 0 && *resp != NULL) {
		mtp_resp_deinit(*resp);
		free(*resp);
		*resp = NULL;
	}
	return hr;
}

static int MtpDevice_op35(struct mtp_device *dev, unsigned short *rc)
{
	int hr = 0;
	struct mtp_resp *resp = NULL;

	if (rc == NULL)
		return 24;
	hr = dev->ops[34](dev, &resp);
	MTP_CHK(hr);
	hr = resp->get_code(resp, rc);
	MTP_CHK(hr);
	if (*rc != 0x2001)
		hr = 23;
out:
	if (resp != NULL) {
		free(resp);
		resp = NULL;
	}
	return hr;
}

static int MtpDevice_op36(struct mtp_device *dev, struct mtp_op *op, struct mtp_resp **resp)
{
	int hr;

	if (op == NULL || resp == NULL)
		return 24;
	*resp = NULL;
	hr = op->set_tranid(op, mtp_next_tranid(dev));
	MTP_CHK(hr);
	hr = dev->d->t->send_op(dev->d->t, op);
	MTP_CHK(hr);
	if ((*resp = malloc(sizeof(**resp))) == NULL)
		hr = 26;
	else {
		mtp_resp_init(*resp);
		hr = dev->d->t->get_resp(dev->d->t, *resp);
	}
out:
	if (hr != 0 && *resp != NULL) {
		mtp_resp_deinit(*resp);
		free(*resp);
		*resp = NULL;
	}
	return hr;
}

static int MtpDevice_op37(struct mtp_device *dev, struct mtp_op *op, unsigned len)
{
	int hr;

	if (op == NULL)
		return 24;
	hr = op->set_tranid(op, mtp_next_tranid(dev));
	MTP_CHK(hr);
	hr = dev->d->t->send_op(dev->d->t, op);
	MTP_CHK(hr);
	hr = dev->d->t->data_send_begin(dev->d->t, len);
	MTP_CHK(hr);
	do { dev->d->xb0 = 1; } while (0);
out:
	return hr;
}

static int MtpDevice_op38(struct mtp_device *dev, struct mtp_op *op, unsigned *len)
{
	int hr;

	if (op == NULL || len == NULL)
		return 24;
	*len = 0;
	hr = op->set_tranid(op, mtp_next_tranid(dev));
	MTP_CHK(hr);
	hr = dev->d->t->send_op(dev->d->t, op);
	MTP_CHK(hr);
	hr = dev->d->t->data_begin(dev->d->t, len);
	if (hr == 4) {
		hr = 0;
		*len = 0;
		dev->d->xb0 = 0;
	} else if (hr == 0)
		dev->d->xb0 = 1;
out:
	return hr;
}

int mtp_command(struct mtp_device *dev, unsigned code, int nin, unsigned *in, unsigned sendlen, void *sendbuf, int *nout,
    unsigned *out, unsigned *recvlen, void *recvbuf, unsigned short *rc)
{
	int hr = 0;
	unsigned len;
	int i;

	if (recvlen == NULL) {
		len = 0;
		recvlen = &len;
	}
	dev->d->op.set_code(&dev->d->op, code, 1);
	for (i = 0; i < nin; i++)
		dev->d->op.add_param(&dev->d->op, in[i]);
	if (sendbuf != NULL) {
		dev->d->buf.alloc(&dev->d->buf, sendlen);
		memcpy(dev->d->buf.data(&dev->d->buf), sendbuf, sendlen);
	}
	hr = mtp_execute(dev, *recvlen, recvlen, sendlen);
	if (recvbuf != NULL)
		memcpy(recvbuf, dev->d->buf.data(&dev->d->buf), *recvlen);
	if (nout != NULL) {
		dev->d->resp.get_nparams(&dev->d->resp, (unsigned *)nout);
		for (i = 0; i < *nout; i++)
			dev->d->resp.get_param(&dev->d->resp, i, &out[i]);
	}
	dev->d->resp.get_code(&dev->d->resp, rc);
	return hr;
}
