#include <errno.h>
#include <string.h>
#include "mediafs.h"

#define DEVICE_PATH "/dev/wms/player10"

struct gcf_fv {
	struct gcf_fv			*next;
	char					_pad0[0x10 - 4];
	int						type;
	union {
		struct gcf_fv		*first;
		int					value;
	}						u;
};

struct gcf_msg {
	char					_pad0[0x18];
	struct gcf_fv			*fv;
};

struct status_3gp {
	unsigned				flags;
	unsigned				state;
	unsigned				speed;
	unsigned				ntracks;
	unsigned				track;
	unsigned				length;
	unsigned				pos;
	unsigned				x1c;
	int						x20;
	unsigned				x24;
	unsigned				x28;
	unsigned				changed;
	unsigned char			repeat;
	unsigned char			shuffle;
	char					_pad0[0x40 - 0x32];
};

struct status_3gh {
	unsigned				ntracks;
	unsigned				track;
	unsigned char			state;
	unsigned char			flags;
	unsigned short			changed;
	unsigned				length;
	unsigned				pos;
	unsigned				mode;
};

typedef char status_3gp_size[sizeof(struct status_3gp) == 0x40 ? 1 : -1];
typedef char status_3gh_size[sizeof(struct status_3gh) == 0x18 ? 1 : -1];

typedef int devctl_fn(struct mediafs_dev *dev, void *path, void *msg, int dcmd, void *data, int nbytes, int *ret);

int GCFStruct_GetNextFV4Name(struct gcf_fv *fv, const char *name, struct gcf_fv **found);
int GCFStruct_CountListElements(struct gcf_fv *fv, unsigned *count);
void *internStarRec_PAL_calloc(int n, int size);
void internStarRec_PAL_free(void *p);
int iofsmediabt_devio_mount_3gp(struct mediafs_dev *dev);
int str2ConnState_3gp(const char *s);

static devctl_fn *devctl_3gp;

int device_refresh(struct mediafs_dev *dev, int a, int b, void (*done)(void))
{
	return 0;
}

int GCFStruct_GetIntList(struct gcf_msg *msg, const char *name, unsigned *count, int **list)
{
	struct gcf_fv *fv = 0;
	struct gcf_fv *e;
	unsigned i;
	int ret;

	if (msg == 0 || name == 0 || count == 0 || list == 0)
		return 1;
	*count = 0;
	*list = 0;
	if ((ret = GCFStruct_GetNextFV4Name(msg->fv, name, &fv)) != 0)
		return ret;
	if (fv == 0 || fv->type != 5)
		return 1;
	if ((ret = GCFStruct_CountListElements(fv, count)) != 0)
		return ret;
	if (*count == 0)
		return 1;
	if ((*list = internStarRec_PAL_calloc(*count, 4)) == 0)
		return 5;
	e = fv->u.first;
	for (i = 0; i < *count; i++) {
		if (e == 0 || e->type != 3) {
			internStarRec_PAL_free(*list);
			*list = 0;
			*count = 0;
			return 1;
		}
		(*list)[i] = e->u.value;
		e = e->next;
	}
	return 0;
}

int str2ConnState(const char *s)
{
	if (strcmp(s, "CONNECTION_STATE_CONNECTED") == 0)
		return 1;
	return str2ConnState_3gp(s);
}

void *xmlBufferCreate(void)
{
	return 0;
}

void xmlBufferFree(void *buf)
{
}

void *xmlNewTextWriterMemory(void *buf, int compression)
{
	return 0;
}

void xmlFreeTextWriter(void *writer)
{
}

int xmlTextWriterStartDocument(void *writer, const char *version, const char *encoding, const char *standalone)
{
	return -1;
}

int xmlTextWriterEndDocument(void *writer)
{
	return -1;
}

int xmlTextWriterStartElement(void *writer, const char *name)
{
	return -1;
}

int xmlTextWriterEndElement(void *writer)
{
	return -1;
}

int xmlTextWriterSetIndent(void *writer, int indent)
{
	return -1;
}

int xmlTextWriterWriteFormatAttribute(void *writer, const char *name, const char *format, ...)
{
	return -1;
}

static int empty_string(void *data, int nbytes, int *ret)
{
	if (data != 0 && nbytes > 0)
		*(char *)data = 0;
	if (ret != 0)
		*ret = 0;
	return 0;
}

static int devctl_3gh(struct mediafs_dev *dev, void *path, void *msg, int dcmd, void *data, int nbytes, int *ret)
{
	struct status_3gp s;
	struct status_3gh *o;
	char *url, *p;
	int n, status;

	switch (dcmd) {
	case 0x40180e12:
		if (data == 0 || nbytes < (int)sizeof(*o))
			return EINVAL;
		n = 0;
		memset(&s, 0, sizeof(s));
		if ((status = devctl_3gp(dev, path, msg, 0x40400e19, &s, sizeof(s), &n)) != 0)
			return status;
		o = data;
		memset(o, 0, sizeof(*o));
		o->ntracks = s.ntracks;
		o->track = s.track;
		o->state = s.state;
		o->flags = s.flags & 3;
		o->changed = s.changed;
		o->length = s.length;
		if (o->length == 0 && o->state != 0) {
			n = 0;
			if (devctl_3gp(dev, path, msg, 0xe6b, 0, 0, &n) == 0 && n > 0)
				o->length = n;
		}
		o->pos = s.pos;
		o->mode = (s.flags & 3) ? 2 : 1;
		if (ret != 0)
			*ret = 0;
		return 0;
	case 0x40010e13:
	case 0x40010e15:
		if (devctl_3gp(dev, path, msg, dcmd, data, nbytes, ret) != 0 && data != 0 && nbytes > 0)
			*(unsigned char *)data = 0;
		return 0;
	case 0x40010e64:
	case 0x40010e65:
	case 0x40010e66:
	case 0x40010e67:
	case 0x40010e6a:
		if (devctl_3gp(dev, path, msg, dcmd, data, nbytes, ret) != 0)
			return empty_string(data, nbytes, ret);
		return 0;
	case 0x40010e68:
	case 0x40010e6d:
		return empty_string(data, nbytes, ret);
	case 0x40300e69:
		if (data != 0 && nbytes > 0)
			memset(data, 0, nbytes);
		return 0;
	case 0x40010e6e:
		if (data == 0 || nbytes < (int)sizeof("wms:" DEVICE_PATH))
			return EINVAL;
		url = data;
		status = devctl_3gp(dev, path, msg, dcmd, data, nbytes, ret);
		url[nbytes - 1] = 0;
		if (status != 0 || strncmp(url, "wms:", 4) != 0 || (p = strstr(url + 4, "/dev/")) == 0) {
			strcpy(url, "wms:" DEVICE_PATH);
			if (ret != 0)
				*ret = 0;
		} else if (p != url + 4)
			memmove(url + 4, p, strlen(p) + 1);
		return 0;
	case 0x40010e8b:
	case 0x80010e8a:
		return ENOTSUP;
	}
	return devctl_3gp(dev, path, msg, dcmd, data, nbytes, ret);
}

int iofsmediabt_devio_mount(struct mediafs_dev *dev)
{
	if (dev->caps != (int (*)())devctl_3gh) {
		devctl_3gp = (devctl_fn *)dev->caps;
		dev->caps = (int (*)())devctl_3gh;
	}
	return iofsmediabt_devio_mount_3gp(dev);
}
