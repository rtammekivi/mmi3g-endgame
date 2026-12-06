#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <process.h>
#include <alloca.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <wchar.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/usbdi.h>
#include "pfs.h"

#define PFS_TRACE		0
#define TRACE(args)		if (PFS_TRACE) fs_log args

struct pfs_session {
	unsigned				id;
	unsigned				handle;
	struct pfs_drm			*drm;
};

struct pfs_drmctx {
	int						x00;
	void					*key;
	char					x08[0x31 - 0x08];
	char					id[0x44 - 0x31];
	void					*cipher;
};

struct pfs_drm {
	int						x00;
	int						verbose;
	char					x08[0x90 - 0x08];
	void					*cipher;
};

struct pfs_drmlib {
	char					x00[0x14];
	int						(*x14)(void);
	void					(*crypt)(void *key, void *out, void *in, int nblocks);
	void					(*release)(void *ctx);
	void					(*free_cert)(void *cert);
	int						(*load)(void *cert, int certlen, void *key, int keylen, void *store);
	void					(*session_init)(struct pfs_drm *drm, int arg);
	void					(*reset)(struct pfs_drm *drm);
	int						(*decrypt)(struct pfs_drm *drm, void *buf, unsigned len);
	int						(*build_request)(char *id, void **req, unsigned *len);
	int						(*get_cert)(void **cert, unsigned *len);
	struct pfs_drmctx		*(*create)(void);
	void					(*destroy)(struct pfs_drmctx *ctx);
	int						(*process)(struct pfs_drmctx *ctx, void *data, unsigned len);
	int						(*init)(struct pfs_drmctx *ctx, void *data, unsigned len);
};

struct pfs_mtp {
	struct pfs_dev			dev;
	int						x7c;
	struct mtp_device		mtp;
	int						x184;
	uint64_t				offset;
	uint64_t				remaining;
	unsigned				handle;
	unsigned				mode;
	uint64_t				size;
	int						verbose;
	const char				*name;
	unsigned				dir;
	int						dir_off;
	unsigned				dir_last;
	unsigned				*refs;
	int						nrefs;
	struct ptp				*ptp;
	void					*map;
	unsigned				mapsize;
	unsigned				maphandle;
	unsigned				datasize;
	struct pfs_drmctx		*drm;
	int						nsessions;
	struct pfs_session		sessions[4];
	unsigned short			unsupported;
	unsigned short			flags;
	char					x214;
	char					x215;
	char					group_mode;
	signed char				group_prop;
	unsigned				group1;
	unsigned				group2;
	unsigned short			ngroups;
	unsigned short			x222;
	unsigned				groups[2];
	unsigned				propgroup[8];
	unsigned				meta_handle;
	char					meta[0x1e0];
	unsigned				nformats;
	unsigned				*nprops;
	unsigned				**props;
	unsigned short			*formats;
	unsigned				last_format;
	unsigned				last_handle;
	struct mtp_objprop		*plist;
	unsigned				plist_handle;
	unsigned				plist_count;
	char					*manufacturer;
	char					*model;
	char					*version;
	char					*serial;
	char					namebuf[0x960];
	char					*namep;
};

enum {
	OP_GET_DEVICE_INFO = 2,
	OP_GET_OBJECT_HANDLES = 8,
	OP_GET_OBJECT_INFO = 9,
	OP_28 = 28,
	OP_30 = 30,
	OP_33 = 33,
	OP_GET_OBJECT_REFERENCES = 39,
	OP_GET_OBJECT_PROPS_SUPPORTED = 42,
	OP_GET_OBJECT_PROP_VALUE = 43,
	OP_GET_OBJECT_PROP_LIST = 46,
	OP_GET_OBJECT_PROP_DESC = 41,
	OP_35 = 35
};

void ptp_set_timeouts(struct ptp *ptp, int wr, int rd);
int mtp_command(struct mtp_device *dev, unsigned code, int nin, unsigned *in, unsigned sendlen, void *sendbuf, int *nout,
    unsigned *out, unsigned *recvlen, void *recvbuf, unsigned short *rc);

static int pfs_get_prop_string(struct pfs_mtp *p, unsigned handle, char *buf, int size, int *type, unsigned prop);
void ptp_set_verbose(struct ptp_driver *drv, int verbose);
int ptp_open(const char *name, int mode);
int ptp_close(int fd);
void *ptp_get_ident(int fd, unsigned short *vendor, unsigned short *product);
int ptp_vend_prod_match(struct ptp_driver *drv, int id, unsigned short vendor, unsigned short product);

static void pfs_set_debug(struct iofs_driver *drv, int level)
{
	drv->verbose = level;
	TRACE(("PFS", 5, "set pfs_debug=%d", level));
	if (level > 4) {
		pfs_log_flags = 0xff;
		pfs_debug = 0xff;
		pfs_iohelper_debug = 5;
	} else if (level == 4) {
		pfs_log_flags = 0xff;
		pfs_debug = 7;
		pfs_iohelper_debug = 4;
	} else if (level == 3) {
		pfs_log_flags = 3;
		pfs_debug = 7;
		pfs_iohelper_debug = 3;
	} else if (level == 2) {
		pfs_log_flags = 3;
		pfs_debug = 3;
		pfs_iohelper_debug = 2;
	} else if (level == 1) {
		pfs_log_flags = 3;
		pfs_debug = 1;
		pfs_iohelper_debug = 1;
	} else {
		pfs_log_flags = 0;
		pfs_debug = 0;
		pfs_iohelper_debug = 0;
	}
	ptp_set_verbose(drv->ptp, level);
}

static int pfs_hr_errno(int hr)
{
	if (hr == 0)
		return 0;
	if (hr == 29)
		return ETIMEDOUT;
	if (hr == 12 || hr == 28)
		return ENODATA;
	if (hr == 5)
		return ENODEV;
	if (hr == 1)
		return EBUSY;
	if (hr == 30)
		return EIO;
	if (hr == 23 || hr == 11)
		return ENOTSUP;
	return EAGAIN;
}

static time_t pfs_parse_time(const char *s)
{
	static const unsigned short days[] = { 0, 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
	static long gmtoff = -1;
	struct tm tm;
	time_t t;
	int year, mon, day, hour, min, sec;
	int n;

	if (s[0] == '\0' || s[1] == '\0')
		return 0;
	year = (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
	mon = (s[4] - '0') * 10 + (s[5] - '0');
	day = (s[6] - '0') * 10 + (s[7] - '0');
	if (s[8] == 'T') {
		hour = (s[9] - '0') * 10 + (s[10] - '0');
		min = (s[11] - '0') * 10 + (s[12] - '0');
		sec = (s[13] - '0') * 10 + (s[14] - '0');
	} else {
		sec = 0;
		min = 0;
		hour = 0;
	}
	year -= 1969;
	if (year < 0 || mon <= 0 || mon > 12 || day == 0)
		return 0;
	n = year * 365 + days[mon] + (day - 1) + (year + 1) / 4;
	if (((year + 1) & 3) == 0 && mon <= 2)
		n--;
	t = ((n * 24 + hour) * 60 + min) * 60 + sec - 365 * 86400;
	if (gmtoff == -1) {
		localtime_r(&t, &tm);
		gmtoff = tm.tm_gmtoff;
	}
	t -= gmtoff;
	return t;
}

static int pfs_abort_transfer(struct pfs_mtp *p, unsigned handle)
{
	int hr = 0;
	unsigned short rc;

	if (p->remaining != 0 && (handle == 0 || p->handle == handle)) {
		if ((hr = p->mtp.ops[OP_33](&p->mtp)) != 0)
			hr = p->mtp.ops[OP_35](&p->mtp, &rc);
		TRACE(("PFS", 5, "ABORT FILE TRANSFER: hr=%d (stream_size=%llu - offset=%llu) = %u bytes remaining", hr));
		TRACE(("PFS", 5, "ABORT FILE TRANSFER: handle=%#x, hr=%d, RC=%#x", handle, hr, rc));
		p->remaining = 0;
	}
	return pfs_hr_errno(hr);
}

static int pfs_close_session(struct pfs_mtp *p, unsigned handle)
{
	struct pfs_drmlib *lib = p->dev.driver->drmlib;
	unsigned short rc;
	unsigned params[2];
	int i;
	int n;
	int hr;

	for (i = p->nsessions - 1; i >= 0; i--) {
		if (p->sessions[i].handle == handle)
			break;
	}
	if (i < 0)
		return EINVAL;
	TRACE(("PFS", 5, "close_session: num_sessions=%d, i=%d, drm=%p", p->nsessions, i, p->sessions[i].drm));
	if (p->sessions[i].drm != NULL && p->sessions[i].drm->cipher != NULL) {
		lib->release(p->sessions[i].drm->cipher);
		p->sessions[i].drm->cipher = NULL;
	}
	params[0] = p->sessions[i].id;
	free(p->sessions[i].drm);
	p->sessions[i].drm = NULL;
	p->sessions[i].id = 0;
	n = --p->nsessions;
	if (n != 0 && i != n) {
		memcpy(&p->sessions[i], &p->sessions[n], sizeof(p->sessions[0]));
		memset(&p->sessions[n], 0, sizeof(p->sessions[0]));
	}
	TRACE(("PFS", 5, "CLOSE_MEDIA_SESSION: sessionId=%#x, stream_handle=%#x, num_sessions=%d", params[0], handle, p->nsessions));
	hr = mtp_command(&p->mtp, 0x9171, 1, params, 0, 0, 0, 0, 0, 0, &rc);
	TRACE(("PFS", 5, "CLOSE_MEDIA_SESSION: hr=%d, RC=%#x", hr, rc));
	return pfs_hr_errno(hr);
}

static void pfs_close(struct pfs_mtp *p, struct pfs_dirctx *ctx)
{
	if (ctx->has_parent) {
		TRACE(("PFS", 5, "enter pfs_close: object_handle=%#x (depth=%d)", ctx->index, 0));
		if (p->flags & 0x4000)
			pfs_close_session(p, ctx->index);
		else if (ctx->index == p->handle)
			pfs_abort_transfer(p, ctx->index);
		if (p->map != NULL && ctx->index == p->maphandle) {
			if (p->dev.getbuf == NULL)
				munmap(p->map, p->mapsize);
			p->map = NULL;
			p->maphandle = 0;
		}
	}
}

static char *pfs_wcsdup(const wchar_t *ws)
{
	char buf[128];
	char *s = NULL;
	int n;

	if ((n = wcstombs(buf, ws, sizeof(buf))) >= 0) {
		if ((s = malloc(n + 1)) != NULL) {
			memcpy(s, buf, n + 1);
			s[n] = '\0';
		}
	}
	return s;
}

static void pfs_free_strings(struct pfs_mtp *p)
{
	free(p->manufacturer);
	free(p->model);
	free(p->serial);
	free(p->version);
	p->manufacturer = NULL;
	p->model = NULL;
	p->serial = NULL;
	p->version = NULL;
}

static int pfs_get_device_info(struct pfs_mtp *p, struct mtp_devinfo **info)
{
	unsigned short rc;
	wchar_t *manufacturer, *model, *version, *serial;
	int hr;

	ptp_set_timeouts(p->ptp, 0, 10000);
	hr = p->mtp.ops[OP_GET_DEVICE_INFO](&p->mtp, info, &rc);
	ptp_set_timeouts(p->ptp, 0, 60000);
	if (hr == 0) {
		manufacturer = (*info)->manufacturer;
		model = (*info)->model;
		version = (*info)->device_version;
		serial = (*info)->serial;
		pfs_free_strings(p);
		hr = 26;
		if ((p->manufacturer = pfs_wcsdup(manufacturer)) != NULL && (p->model = pfs_wcsdup(model)) != NULL &&
			(p->serial = pfs_wcsdup(serial)) != NULL && (p->version = pfs_wcsdup(version)) != NULL)
			return 0;
	}
	pfs_free_strings(p);
	return hr;
}

static void pfs_xml_codes(void *xml, const char *tag, void *codes, int size, int count)
{
	char buf[80];
	char *end = buf + 70;
	char *p;
	unsigned code;
	int i;

	if (count > 200)
		count = 200;
	p = buf;
	for (i = 0; i < count; i++) {
		if (p != buf)
			*p++ = ',';
		if (size == 2)
			code = *((unsigned short *)codes)++;
		else
			code = *((unsigned *)codes)++;
		sprintf(p, "%04x", code);
		p += strlen(p);
		if (p > end) {
			xmlbuf_add(xml, tag, buf);
			p = buf;
		}
	}
	if (p != buf)
		xmlbuf_add(xml, tag, buf);
}

static char *pfs_trim(char *s)
{
	char *e;

	if (s == NULL)
		return "";
	while (*s == ' ')
		s++;
	e = s + strlen(s);
	while (e[-1] == ' ' && e > s)
		e--;
	*e = '\0';
	return s;
}

static int pfs_get_object_prop_group(struct pfs_mtp *p, unsigned prop, unsigned short format, unsigned *group, void *xml)
{
	unsigned short rc;
	struct mtp_objpropdesc *desc = NULL;
	int hr;

	hr = p->mtp.ops[OP_GET_OBJECT_PROP_DESC](&p->mtp, prop, format, &desc, &rc);
	if (hr == 0) {
		desc->get_group(desc, group);
		mtp_objpropdesc_free(desc);
		free(desc);
		if (xml != NULL)
			xmlbuf_addf(xml, "g", "%04x:%04x=%d", format, prop, *group);
		TRACE(("PFS", 5, "get_object_prop_group: Prop=%#x, Format=%#x, group=%d", prop, format, *group));
	} else {
		fs_log(p->name, 2, "get_object_prop_group: ERROR, Prop=%#x, Format=%#x, hr=%d, RC=%#x", prop, format, hr, rc);
		*group = 0;
	}
	return hr;
}

static unsigned short pfs_required_ops[] = { 0x1001, 0x1002, 0x1003, 0x1007, 0x1008, 0x1009, 0x9801, 0x9803, 0x9802 };

static unsigned pfs_meta_props[8] = { 0xdc8b, 0xdc89, 0xdc44, 0xdc46, 0xdc9a, 0xdc8c, 0xdc96, 0xdc99 };

static void pfs_device_info(struct pfs_mtp *p, struct mtp_devinfo *info, void *xml, unsigned flags)
{
	char buf[400];
	char found[9];
	unsigned short rc;
	unsigned short vendor;
	unsigned short product;
	unsigned group;
	unsigned std_version;
	unsigned vendor_ext_id;
	unsigned vendor_ext_version;
	wchar_t *vendor_ext_desc;
	unsigned nops, nevents, nprops, ncapture;
	unsigned short *ops;
	unsigned *props;
	unsigned short *events;
	unsigned short *capture;
	int mismatch = 0;
	int groups = 0;
	unsigned nplayback;
	unsigned short *playback;
	unsigned functional_mode;
	void *gxml;
	struct ptp_driver *drv;
	unsigned prop;
	unsigned i, j, k;
	int fd;
	int hr;

	if (xml != NULL && (flags & 0x80)) {
		unsigned t = flags & 0x7f;
		groups = t != 0;
	}
	if (info == NULL) {
		p->unsupported = 0xfff8;
		goto out;
	}
	std_version = info->std_version;
	vendor_ext_id = info->vendor_ext_id;
	vendor_ext_version = info->vendor_ext_version;
	vendor_ext_desc = info->vendor_ext_desc;
	functional_mode = info->functional_mode;
	nops = info->nops;
	ops = info->ops;
	nevents = info->nevents;
	events = info->events;
	nprops = info->nprops;
	props = info->props;
	ncapture = info->ncapture;
	capture = info->capture;
	nplayback = info->nplayback;
	playback = info->playback;
	if (xml != NULL) {
		xmlbuf_addf(xml, "Standard_version", "%d", std_version);
		xmlbuf_addf(xml, "VendorExtId", "%#x", vendor_ext_id);
		xmlbuf_addf(xml, "VendorExtVer", "%d", vendor_ext_version);
		wcstombs(buf, vendor_ext_desc, sizeof(buf));
		buf[sizeof(buf) - 1] = '\0';
		xmlbuf_add(xml, "VendorExtDesc", pfs_trim(buf));
		xmlbuf_addf(xml, "FunctionMode", "%#x", functional_mode);
	}
	if (nplayback > 1000)
		nplayback = 1000;
	else if (nplayback == 0) {
		p->formats = NULL;
		p->nformats = 0;
		p->unsupported = 0xfff0;
		goto out;
	}
	{
		unsigned nb = nplayback * sizeof(*p->formats);
		if ((p->formats = malloc(nb)) == NULL) {
			p->unsupported = 0xfff1;
			goto out;
		}
		memcpy(p->formats, playback, nb);
	}
	if (!(p->flags & 0x100)) {
		unsigned j;
		p->unsupported = 0;
		memset(found, 0, sizeof(found));
		for (i = 0; i < nops; i++) {
			if (ops[i] == 0x101b)
				p->flags |= 0x1000;
			else if (ops[i] == 0x9805)
				p->flags |= 0x400;
			else if (ops[i] == 0x9170)
				p->flags |= 0x4000;
			else if (ops[i] == 0x9180)
				p->flags |= 0x2000;
			else if (ops[i] == 0x9810)
				p->flags |= 0x10;
			for (j = 0; j < 9; j++) {
				if (ops[i] == pfs_required_ops[j]) {
					found[j] = 1;
					break;
				}
			}
		}
		for (j = 0; j < 9; j++) {
			if (!found[j]) {
				p->unsupported = pfs_required_ops[j];
				break;
			}
		}
		if (!(p->flags & 0x1000) && p->dev.getsize == -1U)
			p->unsupported = 0x101b;
		p->nformats = nplayback;
		if ((p->nprops = calloc(nplayback, sizeof(*p->nprops))) == NULL) {
			p->unsupported = 0xfff2;
			goto out;
		}
		if ((p->props = calloc(p->nformats, sizeof(*p->props))) == NULL) {
			free(p->nprops);
			p->unsupported = 0xfff3;
			goto out;
		}
		for (i = 0; i < p->nformats; i++) {
			hr = p->mtp.ops[OP_GET_OBJECT_PROPS_SUPPORTED](&p->mtp, p->formats[i], &p->nprops[i], &p->props[i], &rc);
			TRACE(("PFS", 5, "hr=%d, RC=%#x, i=%d, ObjectFmt=%#x, PropCount=%d", hr, rc, i, p->formats[i], p->nprops[i]));
			if (hr != 0) {
				p->unsupported = hr | 0xff00;
				goto out;
			}
		}
	}
	if (!(p->flags & 0x100) || groups) {
		gxml = groups ? xml : NULL;
		p->group1 = 0;
		p->group2 = 0;
		p->group_mode = 0;
		p->group_prop = 0;
		if (p->flags & 0x400) {
			if (pfs_get_object_prop_group(p, 0xdc07, 0x3001, &p->group1, gxml) == 0) {
				for (i = 0; i < 8; i++)
					p->propgroup[i] = 0;
				for (i = 0; i < p->nformats; i++) {
					unsigned short format = p->formats[i];
					if (format == 0x3001)
						continue;
					pfs_get_object_prop_group(p, 0xdc07, format, &group, gxml);
					if (group != p->group1)
						p->group1 = 0;
					if (p->group1 != 0) {
						pfs_get_object_prop_group(p, 0xdc04, format, &group, gxml);
						if (group != p->group1)
							p->group1 = 0;
					}
					if (p->group1 != 0) {
						pfs_get_object_prop_group(p, 0xdc02, format, &group, gxml);
						if (group != p->group1)
							p->group1 = 0;
					}
					if (p->group1 != 0) {
						for (j = 0; j < p->nprops[i]; j++) {
							unsigned pcode = 0xdc09;
							prop = p->props[i][j];
							TRACE(("PFS", 5, "i=%d, j=%d, PropCode=%#x, GroupCode=%#x", i, j, prop, group));
							if (prop == pcode) {
								p->flags |= 0x20;
								pfs_get_object_prop_group(p, prop, format, &group, gxml);
								if (group != p->group1)
									p->group2 = group;
							}
						}
					}
					for (j = 0; j < p->nprops[i]; j++) {
						prop = p->props[i][j];
						if (prop == 0xdc44)
							k = 2;
						else if (prop == 0xdc46)
							k = 3;
						else if (prop == 0xdc9a)
							k = 4;
						else if (prop == 0xdc8c)
							k = 5;
						else if (prop == 0xdc8b)
							k = 0;
						else if (prop == 0xdc89)
							k = 1;
						else if (prop == 0xdc96)
							k = 6;
						else if (prop == 0xdc99) {
							p->flags |= 0x80;
							k = 7;
						} else
							continue;
						pfs_get_object_prop_group(p, prop, format, &group, gxml);
						TRACE(("PFS", 5, "i=%d, j=%d, k=%d, PropCode=%#x, GroupCode=%#x", i, j, k, prop, group));
						if (group == 0)
							group = -1;
						if (p->propgroup[k] == 0)
							p->propgroup[k] = group;
						else if (group != p->propgroup[k]) {
							if (k != 1) {
								mismatch = 1;
								break;
							}
							p->propgroup[k] = -1;
						}
					}
				}
			}
			p->group_mode = 3;
			TRACE(("PFS", 5, "groupCode=%#x, groupCode2=%#x, mismatch=%d", p->group1, p->group2, mismatch));
			if (p->group1 == 0 || mismatch) {
				TRACE(("PFS", 5, "disable groupCode"));
				p->group_prop = -1;
			}
		}
		if ((fd = ptp_open((const char *)p->ptp, -1)) > 0) {
			drv = p->dev.driver->ptp;
			if (ptp_get_ident(fd, &vendor, &product) != NULL) {
				if (p->flags & 0x1000) {
					p->dev.getsize = 0;
					p->dev.getbuf = NULL;
				} else if (ptp_vend_prod_match(drv, 1, vendor, product) != 0 &&
					ptp_vend_prod_match(drv, 2, vendor, product) == 0) {
					p->dev.getsize = 0;
					p->dev.getbuf = NULL;
				} else
					p->flags |= 0x8000;
				if (ptp_vend_prod_match(drv, 3, vendor, product) != 0)
					p->group_mode = 0;
			}
			ptp_close(fd);
		}
		p->ngroups = 0;
		p->x222 = 0;
		if (p->group_prop != 0)
			p->ngroups = 1;
		else {
			for (j = 0; j < 2; j++)
				p->groups[j] = 0;
			for (i = 0; i < 8; i++) {
				unsigned g = p->propgroup[i];
				if (g == 0 || g == -1)
					continue;
				for (j = 0; j < 2; j++) {
					if (p->groups[j] == 0) {
						p->groups[j] = g;
						break;
					}
					if (p->groups[j] == g)
						break;
				}
				if (j == 2) {
					if (i == 0x40300e69)
						p->propgroup[i] = 0;
					else {
						p->group_prop = -1;
						p->ngroups = 1;
					}
					break;
				}
				if (j >= p->ngroups)
					p->ngroups = j + 1;
			}
		}
		p->flags |= 0x100;
	}
	if (xml == NULL)
		goto out;
	if (p->unsupported == 0) {
		if (p->flags & 0x1000)
			xmlbuf_add(xml, "GetPartialObject", "");
		else if (!(p->flags & 0x8000))
			xmlbuf_add(xml, "ExtendedGetObject", "");
		else {
			xmlbuf_add(xml, "GetEntireObject", "");
			xmlbuf_addf(xml, "GetObjectSize", "%d", p->dev.getsize);
		}
		if (p->flags & 0x400) {
			xmlbuf_add(xml, "GetObjectPropList", "");
			if (p->group_mode != 0) {
				xmlbuf_add(xml, "GroupCodeEnabled", "");
				if (p->group_prop == 0)
					xmlbuf_addf(xml, "GroupCodes1", "%d,%d", p->group1, p->group2);
				else
					xmlbuf_addf(xml, "propCode", "%d", p->group1);
			}
			xmlbuf_addf(xml, "NumGroups", "%d", p->ngroups);
			if (p->ngroups != 0)
				xmlbuf_addf(xml, "GroupCodes2", "%d,%d", p->groups[0], p->groups[1]);
		}
		if (p->flags & 0x4000)
			xmlbuf_add(xml, "StreamCapable", "");
		if (p->flags & 0x2000)
			xmlbuf_add(xml, "DRMcapable", "");
		if (p->dev.driver->drmlib != NULL)
			xmlbuf_add(xml, "DRMloaded", "");
		if (p->drm != NULL)
			xmlbuf_add(xml, "DRMregistered", "");
	}
	if (flags == 0)
		goto out;
	pfs_xml_codes(xml, "OpsSupported", ops, 2, nops);
	pfs_xml_codes(xml, "DevPropsSupported", props, 4, nprops);
	pfs_xml_codes(xml, "ObjFmtsSupported", p->formats, 2, p->nformats);
	pfs_xml_codes(xml, "EventsSupported", events, 2, nevents);
	pfs_xml_codes(xml, "CaptureFmtsSupported", capture, 2, ncapture);
	xmlbuf_add(xml, "ObjFmts", NULL);
	for (i = 0; i < p->nformats; i++) {
		xmlbuf_addf(xml, "ObjFmt", "%04x", p->formats[i]);
		if (p->nprops[i] != 0 && p->props[i] != NULL)
			pfs_xml_codes(xml, "ObjFmtProps", p->props[i], 4, p->nprops[i]);
	}
	xmlbuf_add(xml, NULL, NULL);
out:
	if (info != NULL) {
		mtp_devinfo_free(info);
		free(info);
	}
	if (xml != NULL && p->unsupported != 0)
		xmlbuf_addf(xml, "NotSupported", "%04x", p->unsupported);
}

static int pfs_nop(void)
{
	return 0;
}

static int pfs_get_object(struct pfs_mtp *p, unsigned handle, unsigned *psize, void **pbuf)
{
	void *buf = MAP_FAILED;
	unsigned short rc;
	unsigned size = 0;
	unsigned nread;
	int hr;

	*psize = 0;
	*pbuf = NULL;
	if ((hr = p->mtp.ops[OP_28](&p->mtp, handle, &size)) != 0)
		goto out;
	nread = 0;
	TRACE(("PFS", 5, "enter get_object: handle=%#x, DataSize=%d", handle, size));
	if ((p->datasize = size) != 0) {
		if ((buf = p->dev.getbuf) == NULL) {
			if ((buf = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0)) == MAP_FAILED) {
				hr = 26;
				goto out;
			}
		} else if (size > p->dev.getsize) {
			if (p->verbose > 1)
				fs_log(p->name, 5, "get_object: reduce size from %d to %d", size, p->dev.getsize);
			size = p->dev.getsize;
		}
		if ((hr = p->mtp.ops[OP_30](&p->mtp, buf, size, &nread)) != 0)
			goto out;
		if (nread != size) {
			fs_log(p->name, 2, "get_object: ERROR, not enough data (cbToRead=%u, cbRead=%u)", size, nread);
			hr = 27;
			goto out;
		}
	}
	if ((hr = p->mtp.ops[OP_35](&p->mtp, &rc)) != 0)
		goto out;
	if (rc != 0x2001) {
		fs_log(p->name, 2, "get_object: ERROR, ResponseCode=%#x\n", rc);
		hr = 23;
		goto out;
	}
	*pbuf = buf;
	*psize = size;
out:
	TRACE(("PFS", 5, "exit get_object: handle=%#x, hr=%d, RC=%#x, ReportedSize=%d, bytesRead=%d, buffer=%p", handle, hr, rc,
		p->datasize, nread, buf));
	if (hr != 0) {
		fs_log(p->name, 5, "get_object: ERROR, handle=%#x, hr=%d, buffer=%p", handle, hr, buf);
		if (buf != MAP_FAILED && p->dev.getbuf == NULL)
			munmap(buf, size);
		*pbuf = NULL;
	}
	return hr;
}

static unsigned pfs_get_references(struct pfs_mtp *p, unsigned handle, unsigned **refs)
{
	unsigned short rc;
	unsigned count;
	int hr;

	hr = p->mtp.ops[OP_GET_OBJECT_REFERENCES](&p->mtp, handle, &count, refs, &rc);
	TRACE(("PFS", 5, "get_object_references: ObjectHandle=%#x, celt=%d, hr=%x, RC=%x", handle, count, hr, rc));
	if (hr != 0)
		count = 0;
	return count;
}

static unsigned pfs_get_handles(struct pfs_mtp *p, unsigned parent, unsigned **handles)
{
	unsigned short rc;
	unsigned count;
	unsigned all = -1;
	int hr;

	ptp_set_timeouts(p->ptp, 0, 90000);
	hr = p->mtp.ops[OP_GET_OBJECT_HANDLES](&p->mtp, all, 0, parent, &count, handles, &rc);
	ptp_set_timeouts(p->ptp, 0, all);
	TRACE(("PFS", 5, "get_object_handles: ParentObjectHandle=%#x, celt=%d, hr=%x, RC=%x", parent, count, hr, rc));
	if (hr != 0)
		count = 0;
	return count;
}

static int pfs_process_filename(struct pfs_mtp *p, const wchar_t *ws, char **name)
{
	int err = 0;
	int avail = sizeof(p->namebuf) - (p->namep - p->namebuf);
	int n;

	*name = "???";
	if (ws != NULL) {
		if ((int)wcslen(ws) + 1 >= avail)
			err = 25;
		else {
			if ((n = wcstombs(p->namep, ws, avail)) == 0) {
				*name = "";
				return 0;
			}
			TRACE(("PFS", 5, "process_filename: '%s', nbytes=%d %s", p->namep, n, n >= avail ? "OVERFLOW" : ""));
			if (n < 0 || n >= avail || p->namep[n] != '\0')
				err = 25;
			else {
				*name = p->namep;
				p->namep += strlen(p->namep) + 1;
			}
		}
	}
	return err;
}

static void pfs_process_mode(struct pfs_mtp *p, unsigned handle, unsigned short format, unsigned *mode)
{
	unsigned *refs = NULL;
	int isdir = 0;
	int n;

	if (p->dev.driver->refs && (p->flags & 0x10) && format > 0xb9ff && format <= 0xba7f) {
		n = pfs_get_references(p, handle, &refs);
		TRACE(("PFS", 5, "process_mode: num_ref=%d, references=%p, p_object_handles=%p, FormatCode=%#x", n, refs, p->refs, format));
		if (n > 0) {
			if (refs != NULL) {
				if (p->refs == NULL) {
					p->nrefs = n;
					p->refs = refs;
				} else
					free(refs);
			}
			format = 0x3001;
			isdir = 1;
		} else
			free(refs);
	}
	if (format == 0x3001)
		*mode = ~isdir & (S_IFDIR | 0555);
	else
		*mode = S_IFREG | 0444;
}

static int pfs_get_object_info(struct pfs_mtp *p, unsigned handle, unsigned *mode, char **name, time_t *mtime, uint64_t *size)
{
	struct mtp_objinfo *info = NULL;
	unsigned short rc;
	unsigned short format = 0x3000;
	wchar_t *ws = NULL;
	unsigned count;
	struct mtp_objprop *list;
	unsigned count2;
	unsigned csize;
	wchar_t *wdate;
	wchar_t *str;
	unsigned flags;
	unsigned i;
	int hr;

	*size = 0;
	if (p->group_mode != 0) {
		if ((list = p->plist) != NULL) {
			for (i = 0; i < p->plist_count; i++)
				mtp_propval_free(&list[i].val);
			free(list);
			p->plist_count = 0;
			p->plist = NULL;
		}
		count = 0;
		hr = p->mtp.ops[OP_GET_OBJECT_PROP_LIST](&p->mtp, handle, 0, p->group_prop, p->group1, 0, &count, &list, &rc);
		if (hr == 0) {
			char date[20];

			{ int _t = rc; if (_t < 0) count = 0; }
			*mode = S_IFREG | 0444;
			flags = 0;
			for (i = 0; i < count; i++) {
				TRACE(("PFS", 5, "HANDLE=%#x, (%#x) PROPCODE=%#x, DATATYPE=%#x, FORMATCODE=%#x", list[i].handle, handle, list[i].code,
					list[i].datatype, format));
				TRACE(("PFS", 5, "HANDLE=%#x, PROPCODE=%#x, DATATYPE=%#x", list[i].handle, list[i].code, list[i].datatype));
				if (list[i].code == ({ unsigned _c = 0xdc07; _c; }) && (str = list[i].val.u.str) != NULL) {
					if (name != NULL && (hr = pfs_process_filename(p, list[i].val.u.str, name)) != 0)
						return hr;
					flags |= 1;
				} else if (list[i].code == 0xdc04) {
					*size = *(uint64_t *)list[i].val.u.raw;
					flags |= 2;
				} else if (list[i].code == 0xdc02) {
					unsigned short f = *(unsigned short *)list[i].val.u.raw;
					format = f;
					pfs_process_mode(p, handle, f, mode);
					p->last_handle = handle;
					p->last_format = format;
					flags |= 4;
				} else if (list[i].code == 0xdc09 && (str = list[i].val.u.str) != NULL) {
					if (mtime != NULL) {
						wcstombs(date, str, sizeof(date));
						date[sizeof(date) - 1] = '\0';
						*mtime = pfs_parse_time(date);
					}
					flags |= 8;
				}
			}
			if (count != 0) {
				p->plist = list;
				p->plist_count = count;
				p->plist_handle = handle;
				if ((flags & 3) == 3) {
					TRACE(("PFS", 5, "get_object_info1: kk=%d, Handle=%#x, name=%s, Format=%#x, Size=%llu", flags, handle,
						name != NULL ? *name : "<N/A>", format, *size));
					if ((unsigned char)p->group_mode < 3)
						p->group_mode++;
					if (mtime != NULL && !(flags & 8)) {
						*mtime = 0;
						if (!(p->flags & 0x40)) {
							if (p->flags & 0x20)
								pfs_get_prop_string(p, handle, date, sizeof(date), NULL, 0xdc09);
							else
								date[0] = '\0';
							if (date[0] == '\0' && p->group2 != 0)
								p->flags |= 0x40;
							else {
								if (p->flags & 0x80)
									pfs_get_prop_string(p, handle, date, sizeof(date), NULL, 0xdc99);
								if (date[0] != '\0')
									*mtime = pfs_parse_time(date);
								return 0;
							}
						}
						if (p->group_prop != 0)
							return 0;
						hr = p->mtp.ops[OP_GET_OBJECT_PROP_LIST](&p->mtp, handle, 0, 0, p->group2, 0, &count2, &list, &rc);
						if (hr == 0) {
							for (i = 0; i < count2; i++) {
								if (list[i].code == 0xdc09 && (str = list[i].val.u.str) != NULL) {
									wcstombs(date, str, sizeof(date));
									date[sizeof(date) - 1] = '\0';
									*mtime = pfs_parse_time(date);
									break;
								}
								if (list[i].code == 0xdc99 && (str = list[i].val.u.str) != NULL) {
									wcstombs(date, str, sizeof(date));
									date[sizeof(date) - 1] = '\0';
									*mtime = pfs_parse_time(date);
								}
							}
							for (i = 0; i < count2; i++)
								mtp_propval_free(&list[i].val);
							free(list);
						}
					}
					return 0;
				}
			}
		}
		TRACE(("PFS", 5, "get_object_info: ERROR, Handle=%#x, hr=%d, count=%d, kk=%d, groupCodeEnabled=%d", handle, hr, count, flags,
			p->group_mode));
		p->group_mode--;
		if (hr != 0)
			return hr;
	}
	if ((hr = p->mtp.ops[OP_GET_OBJECT_INFO](&p->mtp, handle, &info, &rc)) != 0) {
		fs_log(p->name, 2, "get_object_info: ERROR, handle=%#x, hr=%d RC=%#x\n", handle, hr, rc);
		return hr;
	}
	info->get_format(info, &format);
	p->last_handle = handle;
	p->last_format = format;
	info->get_compressed_size(info, &csize);
	if (csize == 0xffffffff) {
		struct mtp_propval val;
		struct mtp_propval *pval;
		unsigned short rc2;

		if (p->mtp.ops[OP_GET_OBJECT_PROP_VALUE](&p->mtp, handle, 0xdc04, 8, (pval = &val), &rc2) != 0)
			goto done;
		*size = *(uint64_t *)pval->u.raw;
	} else
		*size = csize;
	if (name != NULL) {
		info->get_filename(info, &ws);
		if ((hr = pfs_process_filename(p, ws, name)) != 0)
			goto done;
	}
	if (mtime != NULL) {
		info->get_date_modified(info, &wdate);
		if (wdate != NULL) {
			char date2[20];

			wcstombs(date2, wdate, sizeof(date2));
			date2[sizeof(date2) - 1] = '\0';
			*mtime = pfs_parse_time(date2);
			free(wdate);
		}
	}
	TRACE(("PFS", 5, "get_object_info2: Handle=%#x, name=%s, Format=%#x, Size=%llu", handle, name != NULL ? *name : "<N/A>", format,
		*size));
	pfs_process_mode(p, handle, format, mode);
done:
	if (info != NULL) {
		mtp_objinfo_free(info);
		free(info);
	}
	if (ws != NULL)
		free(ws);
	return hr;
}

static void pfs_swap_words(unsigned char *dst, const unsigned char *src)
{
	int i;

	for (i = 0; i < 16; i += 4) {
		dst[i + 3] = src[i];
		dst[i + 2] = src[i + 1];
		dst[i + 1] = src[i + 2];
		dst[i] = src[i + 3];
	}
}

static int pfs_drm_register(struct pfs_mtp *p)
{
	struct {
		unsigned id;
		unsigned char data[16];
	} enc, result;
	unsigned challenge[4];
	unsigned char plain[16];
	unsigned char buf[512];
	unsigned short rc;
	void *cert = NULL;
	unsigned certlen;
	unsigned nout;
	unsigned len;
	struct pfs_drmlib *lib = p->dev.driver->drmlib;
	int i;
	void *key;
	int err;

	if (lib->get_cert(&cert, &certlen) != 0)
		return ENOENT;
	nout = 1;
	if (mtp_command(&p->mtp, 0x9180, 0, NULL, certlen, cert, &nout, &enc, 0, 0, &rc) != 0)
		return EIO;
	lib->free_cert(cert);
	len = sizeof(buf);
	if (mtp_command(&p->mtp, 0x9181, 1, &enc, 0, 0, 0, 0, &len, buf, &rc) != 0)
		return EIO;
	result.id = enc.id;
	if (p->drm != NULL)
		lib->destroy(p->drm);
	if ((p->drm = lib->create()) == NULL)
		return ENOMEM;
	err = lib->init(p->drm, buf, len);
	key = p->drm->key;
	TRACE(("PFS", 5, "drm_register ERROR, dr=%#x", err));
	if (err != 0 || key == NULL) {
		TRACE(("PFS", 5, "drm_register ERROR, dr=%#x, aes_key=%p", err, key));
		lib->destroy(p->drm);
		p->drm = NULL;
		return EAGAIN;
	}
	for (i = 0; i < 10; i++) {
		nout = 4;
		if (mtp_command(&p->mtp, 0x9182, 1, &enc, 0, 0, &nout, challenge, 0, 0, &rc) != 0) {
			TRACE(("PFS", 5, "drm_register: PROXIMITY START ERROR: i=%d, hr=%d, RC=%#x", i, 0, rc));
			usleep(30000);
			continue;
		}
		pfs_swap_words(plain, (unsigned char *)challenge);
		lib->crypt(key, enc.data, plain, 1);
		pfs_swap_words(result.data, enc.data);
		if (mtp_command(&p->mtp, 0x9183, 5, &result, 0, 0, 0, 0, 0, 0, &rc) == 0)
			return 0;
		TRACE(("PFS", 5, "drm_register: PROXIMITY CHALLENGE RESULT: i=%d, hr=%d, RC=%#x", i, 0, rc));
		usleep(30000);
	}
	lib->destroy(p->drm);
	p->drm = NULL;
	return ETIMEDOUT;
}

static int pfs_open_session(struct pfs_mtp *p, unsigned handle)
{
	unsigned out[5];
	char buf[2000];
	unsigned short rc = 0;
	unsigned in[2];
	unsigned nout;
	void *req = NULL;
	unsigned reqlen = 0;
	unsigned recvlen;
	unsigned i;
	struct iofs_driver *drv = p->dev.driver;
	struct pfs_drmlib *lib = drv->drmlib;
	int hr;

	for (i = 0; i < p->nsessions; i++) {
		unsigned h = p->sessions[i].handle;

		if (h == handle)
			break;
	}
	TRACE((p->name, 5, "open_session: object_handle=%#x, i=%d/%d, stream_handle=%#x", handle, i, p->nsessions, 0));
	if (p->nsessions == 4 || i < p->nsessions)
		return EBUSY;
	i = p->nsessions;
	if (lib != NULL && p->drm == NULL) {
		int err = pfs_drm_register(p);

		if (err != 0)
			return err;
	}
	out[0] = 0;
	in[0] = handle;
	in[1] = p->nsessions == 0;
	nout = 5;
	hr = mtp_command(&p->mtp, 0x9170, 2, in, 0, NULL, &nout, out, NULL, NULL, &rc);
	if (drv->verbose)
		fs_log(p->name, 5, "OPEN_MEDIA_SESSION: hr=%d, RC=%#x, resp_parms: SessionID=%#x cap=%#x DRM=%#x lic=%#x del=%#x",
		    hr, rc, out[0], out[1], out[2], out[3], out[4]);
	if (hr == 0 && out[0] != 0 && (!(out[2] & 1) || ((out[3] & 1) && (out[4] & 1)))) {
		if (out[2] & 1) {
			for (;;) {
				int dr;

				if (lib == NULL || !(p->flags & 0x2000))
					return 0x30;
				dr = lib->build_request(p->drm->id, &req, &reqlen);
				if (dr != 0 || req == NULL) {
					fs_log(p->name, 2, "ERROR building DRM license request, dr=%d", dr);
					hr = 27;
					break;
				}
				in[0] = out[0];
				hr = mtp_command(&p->mtp, 0x9184, 1, in, reqlen, req, NULL, NULL, NULL, NULL, &rc);
				lib->free_cert(req);
				if (hr == 0) {
					recvlen = 2000;
					hr = mtp_command(&p->mtp, 0x9185, 1, in, 0, NULL, NULL, NULL, &recvlen, buf, &rc);
					if (hr != 0 || recvlen == 0 || recvlen == 2000) {
						if (drv->verbose)
							fs_log(p->name, 2, "GET_LICENSE_RESPONSE ERROR: hr=%d, RC=%#x, num_bytes=%d", hr, rc, recvlen);
						if (hr == 23 && rc == 0xa188) {
							lib->destroy(p->drm);
							p->drm = NULL;
							continue;
						}
						if (hr != 0)
							break;
						TRACE((p->name, 2, "DRM License error, num_bytes=%d", recvlen));
						return EAGAIN;
					}
					dr = lib->process(p->drm, buf, recvlen);
					if (dr != 0 || p->drm->cipher == NULL) {
						TRACE((p->name, 2, "DRM License error, dr=%d, cipher=%p", dr, p->drm->cipher));
						return EAGAIN;
					}
					TRACE((p->name, 5, "WmdrmNetProcessLicenseResponseMessage return dr=%d (%#x), RC=%#x, num_bytes=%d, cipher=%p",
					    dr, dr, rc, recvlen, p->drm->cipher));
					p->sessions[i].drm = calloc(1, sizeof(struct pfs_drm));
					if (p->sessions[i].drm == NULL)
						return ENOMEM;
					p->sessions[i].drm->cipher = p->drm->cipher;
					p->sessions[i].drm->verbose = drv->verbose;
					lib->session_init(p->sessions[i].drm, drv->x54);
					break;
				}
				if (hr == 23) {
					if (rc == 0xa188) {
						lib->destroy(p->drm);
						p->drm = NULL;
						continue;
					}
					if (rc == 0xa183)
						return 0x137;
					TRACE((p->name, 2, "DRM License error, hr=%d, RC=%#x", hr, rc));
					break;
				}
				return pfs_hr_errno(hr);
			}
		}
		if (out[1] & 1)
			p->flags |= 0x200;
		else
			p->flags &= ~0x200;
		p->sessions[i].handle = handle;
		p->sessions[i].id = out[0];
		p->nsessions++;
		if (drv->verbose)
			fs_log(p->name, 5, "open_session: num_sessions=%d, i=%d, Id=%#x, handle=%#x, drm=%p",
			    p->nsessions, i, p->sessions[i].id, p->sessions[i].handle, p->sessions[i].drm);
	} else {
		if (hr == 0)
			hr = 27;
		else if (hr == 23 && rc == 0xa171)
			hr = 1;
	}
	return pfs_hr_errno(hr);
}

static void pfs_free_handles(struct pfs_mtp *p)
{
	if (p->refs != NULL) {
		free(p->refs);
		p->refs = NULL;
	}
}

static int pfs_readdir(struct pfs_mtp *p, struct pfs_dirctx *ctx, struct pfs_entry *ent, unsigned n, int how)
{
	uint64_t size;
	unsigned mode;
	uint64_t dirsize;
	int hr = 0;
	unsigned handle = ctx->has_parent ? ctx->index : (unsigned)-1;
	unsigned i;
	int j;

	TRACE((p->name, 5, "enter pfs_readdir: cnt=%d, handle=%#x, last=%#x, last_off=%d, nrdirs=%d, flags=%#x",
	    n, handle, p->dir_last, p->dir_off, p->nrefs, how));
	if (p->unsupported)
		return 0;
	if (p->remaining != 0)
		pfs_abort_transfer(p, 0);
	p->namep = p->namebuf;
	if (!(how & 1)) {
		for (i = 0; i < n; i++) {
			hr = pfs_get_object_info(p, ent[i].handle, &ent[i].mode, (char **)&ent[i].name, &ent[i].mtime, &size);
			if (hr != 0) {
				hr = pfs_hr_errno(hr);
				break;
			}
			if (*ent[i].name == '\0')
				ent[i].name = "???";
			p->size = size;
			p->mode = ent[i].mode;
			p->dir_last = ent[i].handle;
		}
		TRACE((p->name, 5, "exit pfs_readdir: status=%d, handle=%#x, mode=%#x, name=%s, size=%llu, return i=%d",
		    hr, ent->handle, ent->mode, ent->name, size, i));
		if (hr != 0 && hr != EAGAIN) {
			errno = hr;
			i = -1;
		}
		return i;
	}
	if (handle != p->dir) {
		p->dir = 0;
		pfs_free_handles(p);
		p->nrefs = pfs_get_handles(p, handle, &p->refs);
		if (p->nrefs == 0 && p->dev.driver->refs) {
			pfs_free_handles(p);
			pfs_get_object_info(p, handle, &mode, NULL, NULL, &dirsize);
		}
		p->dir = handle;
		if (p->nrefs <= 0) {
			TRACE((p->name, 5, "exit pfs_readdir: num_object_handles=%d, return 0", p->nrefs));
			return 0;
		}
		p->dir_off = 0;
		p->dir_last = 0;
	}
	if (ent->handle == (unsigned)-1) {
		TRACE((p->name, 5, "pfs_readdir: READDIR_FIRST!! set last_offset to -1 (was %d)", p->dir_off));
		p->dir_off = ent->handle;
	} else {
		if (p->dir_off >= p->nrefs) {
			p->dir_off = 0;
			p->dir_last = -1;
		}
		TRACE((p->name, 5, "pfs_readdir: last_handle=%#x, offset=%d, fsys_handle=%#x, last_handle_returned=%#x, num_object_handles=%d",
		    p->dir_last, p->dir_off, ent->handle, p->dir_last, p->nrefs));
		if (ent->handle != p->dir_last) {
			j = p->dir_off;
			p->dir_off = -1;
			for (i = 0; (int)i < p->nrefs; i++) {
				if (ent->handle == p->refs[j])
					p->dir_off = j;
				if (++j >= p->nrefs)
					j = 0;
			}
			if (p->dir_off == -1) {
				TRACE((p->name, 5, "exit pfs_readdir: ERROR: i=%d, j=%d, numObjectHandles=%d, handle=%#x (last=%#x)",
				    i, j, p->nrefs, ent->handle, p->dir_last));
				return 0;
			}
		}
	}
	TRACE((p->name, 5, "pfs_readdir: last_handle=%#x, offset=%d, nrdirs=%d, num_object_handles=%d",
	    p->dir_last, p->dir_off, n, p->nrefs));
	for (i = 0, j = p->dir_off + 1; i < n && j < p->nrefs; j++) {
		hr = pfs_get_object_info(p, ent[i].handle = p->refs[j], &ent[i].mode, (char **)&ent[i].name, &ent[i].mtime, &ent[i].size);
		if (hr != 0) {
			hr = pfs_hr_errno(hr);
			break;
		}
		TRACE((p->name, 5, "pfs_readdir: in_loop: status=%d, i=%d, handle=%#x, mode=%#x, name=%s, size=%llu",
		    hr, i, ent[i].handle, ent[i].mode, ent[i].name, ent[i].size));
		if (*ent[i].name != '\0') {
			p->size = size;
			p->mode = ent[i].mode;
			p->dir_off = j;
			p->dir_last = ent[i].handle;
			i++;
		}
	}
	TRACE((p->name, 5, "exit pfs_readdir: status=%d, return num_ent=%d, handle=%#x", hr, i, ent->handle));
	if (hr != 0 && hr != EAGAIN) {
		errno = hr;
		i = -1;
	}
	return i;
}

static int pfs_getattr(struct pfs_mtp *p, struct pfs_dirctx *ctx, struct fsinode *ino, int flags)
{
	int err = 0;
	uint64_t size = 0;
	time_t mtime = 0;
	unsigned mode;

	TRACE((p->name, 5, "enter pfs_get_getattr: dep=%p, handpath=%p, handle=%#x, fip=%p, flags=%#x",
	    p, ctx, ctx->index, ino, flags));
	if (p->unsupported) {
		ino->mode = 0x416d;
		return 0;
	}
	if (p->remaining != 0)
		pfs_abort_transfer(p, 0);
	if (!ctx->has_parent) {
		ino->size = 0;
		ino->mode = 0x416d;
	} else if (p->mode == 0x8124 && p->dir_last == ctx->index) {
		ino->size = p->size;
		ino->mode = 0x8124;
		TRACE((p->name, 5, "exit pfs_getattr: fip=%p, use CACHED handle=%#x, size=%llu", ino, ctx->index, ino->size));
	} else {
		err = pfs_hr_errno(pfs_get_object_info(p, ctx->index, &mode, NULL, &mtime, &size));
		ino->atime = mtime;
		if ((ino->mode = mode) == 0x8124)
			ino->size = size;
		TRACE((p->name, 5, "exit pfs_getattr: CACHE handle=%#x, mode=%#x, size=%llu, status=%d", ctx->index, mode, size, err));
	}
	return err;
}

static int pfs_read(struct pfs_mtp *p, struct pfs_dirctx *ctx, void *buf, int len, int64_t off)
{
	unsigned short rc;
	int hr = 0;
	int ret = -1;
	unsigned size;
	int n;
	int skip;
	char *dst = buf;
	int left;

	TRACE((p->name, 5, "enter pfs_read: dep=%p, handle=%#x, pbuf=%p, size=%d, off=%lld", p, ctx->index, buf, len, off));
	if (p->flags & 0x1000) {
		hr = p->mtp.ops[26](&p->mtp, ctx->index, (unsigned)off, dst, len, &ret, &rc);
		TRACE((p->name, 5, "pfs_read: GetPartial"));
	} else if (p->flags & 0x8000) {
		if (p->maphandle != ctx->index) {
			if (p->map != NULL) {
				if (p->dev.getbuf == NULL)
					munmap(p->map, p->mapsize);
				p->map = NULL;
			}
			hr = pfs_get_object(p, ctx->index, &p->mapsize, &p->map);
			TRACE((p->name, 5, "GET_ENTIRE_FILE: get_object hr=%d, buffer_size=%d, buffer_addr=%p, getsize=%d, getbuffer=%p",
			    hr, p->mapsize, p->map, p->dev.getsize, p->dev.getbuf));
			if (hr == 0)
				p->maphandle = ctx->index;
			else
				p->maphandle = 0;
		}
		if (hr == 0 && p->map != NULL) {
			if (off >= (int)p->mapsize) {
				ret = hr;
			} else {
				ret = len < (int)p->mapsize - off ? len : (int)p->mapsize - off;
				memcpy(dst, (char *)p->map + (int)off, ret);
				off += ret;
			}
		}
		if (off >= p->datasize && p->map != NULL) {
			if (p->dev.getbuf == NULL)
				munmap(p->map, p->mapsize);
			p->map = NULL;
			p->maphandle = 0;
		}
	} else {
		left = len;
		size = 0;
		if (p->remaining != 0 && p->handle != ctx->index)
			return EBUSY;
		if ((uint64_t)off < p->offset)
			pfs_abort_transfer(p, p->handle);
		ret = 0;
		if (p->remaining == 0) {
			p->handle = ctx->index;
			hr = p->mtp.ops[28](&p->mtp, p->handle, &size);
			if (p->verbose)
				fs_log(p->name, 5, "START FILE TRANSFER: off=%d, size=%d, handle=%#x, file_size=%d, hr=%d, RC=%#x",
				    (int)off, len, p->handle, size, hr, rc);
			if (hr == 0 && size != 0) {
				p->remaining = size;
				p->offset = 0;
			} else if (hr != 0) {
				fs_log(p->name, 2, "FILE TRANSFER READ ERROR: hr=%d, RC=%#x", hr, rc);
			} else {
				left = 0;
				hr = p->mtp.ops[35](&p->mtp, &rc);
				if (p->verbose)
					fs_log(p->name, 5, "CLOSE EMPTY FILE TRANSFER: stream_handle=%#x, size=%d, hr=%d, RC=%#x",
					    p->handle, size, hr, rc);
			}
		}
		skip = (uint64_t)off > p->offset;
		if (hr == 0) {
			do {
				if (skip) {
					n = (int)off - (int)p->offset;
					if (n > left)
						n = left;
				} else {
					n = left;
				}
				if (p->verbose > 1)
					fs_log(p->name, 5, "TRANSFER DATA: off=%d, size=%d, size_left=%d, stream_off=%llu, num_read=%d, d=%d",
					    (int)off, len, left, p->offset, n, skip);
				hr = p->mtp.ops[30](&p->mtp, dst, n, &n);
				if (hr != 0) {
					pfs_abort_transfer(p, p->handle);
					break;
				}
				if (n == 0)
					break;
				p->offset += n;
				if (!skip) {
					dst += n;
					ret += n;
					left -= n;
				} else if (p->offset == off) {
					skip = 0;
				}
				if ((unsigned)p->offset >= p->remaining) {
					hr = p->mtp.ops[35](&p->mtp, &rc);
					if (left != 0) {
						fs_log(p->name, 2, "TRANSFER EOF ERROR: handle=%#x, size=%lld, offset=%llu, size_left=%d, hr=%d",
						    p->handle, p->remaining, p->offset, left, hr);
					} else if (p->verbose) {
						fs_log(p->name, 5, "FINISH TRANSFER: stream_size=%llu, hr=%d", p->remaining, hr);
					}
					if (hr != 0)
						p->mtp.ops[33](&p->mtp);
					p->remaining = 0;
					break;
				}
			} while (left > 0);
		}
	}
	if (hr != 0 || len != ret) {
		TRACE((p->name, 2, "exit pfs_read: ERROR, hr=%d, size=%d, nread=%d", hr, len, ret));
		ret = -1;
		if ((errno = pfs_hr_errno(hr)) == 0)
			errno = EIO;
	}
	TRACE((p->name, 5, "exit pfs_read: hr=%d, size=%d, return nread=%d", hr, len, ret));
	return ret;
}

static int pfs_prop_supported(struct pfs_mtp *p, unsigned handle, unsigned prop)
{
	unsigned short rc;
	unsigned short format;
	struct mtp_objinfo *info;
	int hr = EAGAIN;
	unsigned i;
	unsigned j;

	if (handle == p->last_handle) {
		format = p->last_format;
	} else {
		info = NULL;
		for (i = 0; i < p->nformats; i++) {
			for (j = 0; j < p->nprops[i]; j++) {
				if (p->props[i][j] == prop) {
					hr = 0;
					break;
				}
			}
		}
		if (hr != 0)
			return hr;
		hr = p->mtp.ops[OP_GET_OBJECT_INFO](&p->mtp, handle, &info, &rc);
		if (hr != 0)
			return hr;
		if (info == NULL)
			return EAGAIN;
		info->get_format(info, &format);
		p->last_handle = handle;
		p->last_format = format;
		mtp_objinfo_free(info);
		free(info);
	}
	if (format == 0x3001)
		return EAGAIN;
	for (i = 0; i < p->nformats; i++) {
		if (p->formats[i] == format) {
			for (j = 0; j < p->nprops[i]; j++) {
				if (p->props[i][j] == prop)
					return 0;
			}
		}
	}
	return EAGAIN;
}

static int pfs_get_int_prop(struct pfs_mtp *p, unsigned handle, unsigned *value, unsigned prop)
{
	struct mtp_propval val;
	unsigned short rc;
	int hr;

	TRACE((p->name, 5, "enter pfs_get_int_prop(%#x): handle=%#x", prop, handle));
	hr = pfs_prop_supported(p, handle, prop);
	if (hr != 0)
		return pfs_hr_errno(hr);
	hr = p->mtp.ops[OP_GET_OBJECT_PROP_VALUE](&p->mtp, handle, prop, prop == 0xdc8b ? 4 : 5, &val, &rc);
	if (hr == 0)
		*value = prop == 0xdc8b ? *(unsigned short *)val.u.raw : *(unsigned *)val.u.raw;
	TRACE((p->name, 5, "pfs_get_int_prop(%#x): RC=%#x, hr=%d, value=%#x", prop, rc, hr, *value));
	return pfs_hr_errno(hr);
}

static int pfs_get_prop_string(struct pfs_mtp *p, unsigned handle, char *buf, int size, int *type, unsigned prop)
{
	struct mtp_propval val;
	unsigned short rc;
	int len = 0;
	int hr;

	hr = pfs_prop_supported(p, handle, prop);
	if (hr != 0)
		return pfs_hr_errno(hr);
	buf[0] = '\0';
	for (;;) {
		val.u.str = NULL;
		hr = p->mtp.ops[OP_GET_OBJECT_PROP_VALUE](&p->mtp, handle, prop, 0xffff, &val, &rc);
		if (hr == 0)
			len = wcslen(val.u.str);
		else if (hr != 23)
			break;
		if (len == 0) {
			if (prop != 0xdc44)
				break;
			prop = 0xdc07;
			free(val.u.str);
			continue;
		}
		len = wcstombs(buf, val.u.str, size - 1);
		if (len < 0 || len >= size || buf[len] != '\0') {
			fs_log(p->name, 2, "MTP STRING ERROR: string[len=%d]=%02x\n", len, buf[len]);
			hr = 27;
		}
		break;
	}
	free(val.u.str);
	if (type != NULL)
		*type = len + 1;
	return pfs_hr_errno(hr);
}

static int pfs_media_read(struct pfs_mtp *p, unsigned handle, void *data, int size, int *nread)
{
	unsigned out[5];
	unsigned short rc;
	unsigned in[2];
	unsigned nout;
	unsigned recvlen;
	int left = size;
	char *buf = data;
	struct iofs_driver *drv = p->dev.driver;
	int i;
	int hr;

	for (i = p->nsessions - 1; i >= 0; i--)
		if (p->sessions[i].handle == handle)
			break;
	if (i < 0)
		return EINVAL;
	in[0] = p->sessions[i].id;
	hr = 0;
	TRACE((p->name, 5, "i=%d, stream_handle=%#x, sessionId=%#x", i, handle, in[0]));
	while (left > 0) {
		recvlen = left;
		in[1] = recvlen;
		nout = 2;
		TRACE((p->name, 5, "GET_NEXT_DATA_BLOCK: sessionId=%#x, size=%d/%d, nr=%d", in[0], left, size, recvlen));
		hr = mtp_command(&p->mtp, 0x9172, 2, in, 0, NULL, &nout, out, &recvlen, buf, &rc);
		TRACE((p->name, 5, "GET_NEXT_DATA_BLOCK: hr=%d, RC=%#x, resp_parms: actual_read=%d (num_read=%d) EOF=%d",
		    hr, rc, out[0], recvlen, out[1]));
		if (hr != 0 || out[0] == 0) {
			if (hr == 23 && rc == 0xa172)
				hr = 0;
			break;
		}
		if (out[0] != recvlen) {
			TRACE((p->name, 2, "STREAM READ ERROR: %d != %d", out[0], recvlen));
			hr = 27;
			break;
		}
		recvlen = out[0];
		if (p->sessions[i].drm != NULL) {
			hr = drv->drmlib->decrypt(p->sessions[i].drm, buf, recvlen);
			if (hr < 0) {
				fs_log(p->name, 2, "DRM PROCESS ERROR1: %d", hr);
				hr = 27;
				break;
			}
		}
		buf += recvlen;
		left -= recvlen;
		if (out[1] != 0) {
			TRACE((p->name, 5, "STREAM READ EOF"));
			break;
		}
	}
	*nread = size - left;
	if (hr != 0 || drv->verbose > 1)
		fs_log(p->name, 5, "DCMD_MEDIA_READ_STREAM: hr=%d, num_read=%d/%d, retval=%d", hr, out[0], recvlen, *nread);
	return pfs_hr_errno(hr);
}

static int pfs_media_seek(struct pfs_mtp *p, unsigned handle, unsigned msec)
{
	unsigned short rc;
	unsigned in[2];
	int i;
	int hr;

	for (i = p->nsessions - 1; i >= 0; i--)
		if (p->sessions[i].handle == handle)
			break;
	if (i < 0)
		return EINVAL;
	in[0] = p->sessions[i].id;
	in[1] = msec;
	hr = mtp_command(&p->mtp, 0x9173, 2, in, 0, NULL, NULL, NULL, NULL, NULL, &rc);
	TRACE((p->name, 5, "DCMD_MEDIA_SET_STREAM: sessionId=%#x, hr=%d, RC=%#x, msec=%d", in[0], hr, rc, msec));
	if (hr == 0 && p->sessions[i].drm != NULL)
		p->dev.driver->drmlib->reset(p->sessions[i].drm);
	return pfs_hr_errno(hr);
}

static int pfs_info_xml(struct pfs_mtp *p, void *xml, unsigned flags)
{
	unsigned short vendor;
	unsigned short product;
	struct mtp_devinfo *info;
	int hr;
	int fd;
	char *name;

	if (p->remaining != 0)
		pfs_abort_transfer(p, 0);
	xmlbuf_del(xml, "media");
	xmlbuf_add(xml, "media", NULL);
	TRACE((p->name, 5, "enter pfs_getinfo: dep=%p, verbose=%d", p, p->verbose));
	hr = pfs_get_device_info(p, &info);
	xmlbuf_add(xml, "device", "PlaysForSure");
	xmlbuf_add(xml, "name", pfs_trim(p->model));
	xmlbuf_add(xml, "manufacturer", pfs_trim(p->manufacturer));
	xmlbuf_add(xml, "serial", pfs_trim(p->serial));
	xmlbuf_add(xml, "swversion", pfs_trim(p->version));
	xmlbuf_add(xml, "model", NULL);
	fd = ptp_open((const char *)p->ptp, -1);
	if (fd > 0) {
		name = ptp_get_ident(fd, &vendor, &product);
		if (name != NULL) {
			xmlbuf_addf(xml, "vendorID", "%#x", vendor);
			xmlbuf_addf(xml, "productID", "%#x", product);
			xmlbuf_add(xml, "product", name);
		}
		ptp_close(fd);
	}
	xmlbuf_add(xml, NULL, NULL);
	if (hr != 0) {
		if (p->unsupported == 0)
			p->unsupported = 0xfff9;
		if (xml != NULL)
			xmlbuf_addf(xml, "NotSupported", "%04x", p->unsupported);
	} else {
		pfs_device_info(p, info, xml, flags | p->verbose);
	}
	xmlbuf_add(xml, NULL, NULL);
	return 0;
}

void pfs_set_name(struct pfs_mtp *p, const char *path)
{
	int i;

	if (path != NULL && (i = strlen(path)) != 0) {
		while (--i != -1 && path[i] != '/')
			;
		p->name = path + i + 1;
	}
}

static int pfs_info(struct pfs_mtp *p, void *xml)
{
	return pfs_info_xml(p, xml, 0);
}

static int pfs_get_metadata(struct pfs_mtp *p, struct pfs_dirctx *ctx, char *buf, int size, int *nread)
{
	unsigned short rc;
	struct mtp_objprop *lists[2];
	unsigned counts[2];
	unsigned value;
	int start;
	int err;
	unsigned handle;
	char *dst = buf;
	int i;
	int g;
	unsigned j;
	int hr;
	int len;

	if (!ctx->has_parent)
		return EINVAL;
	handle = ctx->index;
	g = p->ngroups;
	if (g == 0)
		return 0x30;
	if (size <= sizeof(unsigned))
		return ENOMEM;
	TRACE((p->name, 5, "get_metadata: num_groups=%d, groupCode=%#x, groups[0]=%#x, propCode=%d", g, p->group1, p->groups[0], p->group_prop));
	for (i = 0; i < g; i++) {
		if (p->groups[i] == p->group1 && p->plist != NULL && handle == p->plist_handle) {
			lists[i] = p->plist;
			counts[i] = p->plist_count;
		} else {
			hr = p->mtp.ops[OP_GET_OBJECT_PROP_LIST](&p->mtp, handle, 0, p->group_prop, p->groups[i], 0, &counts[i], &lists[i], &rc);
			if (hr != 0) {
				TRACE((p->name, 2, "get_metadata: ERROR, hr=%d, RC=%#x", hr, rc));
				err = pfs_hr_errno(hr);
				goto out;
			}
		}
	}
	err = 0;
	for (i = 0; i < 8; i++) {
		g = 0;
		if (p->group_prop == 0) {
			for (; g < p->ngroups; g++)
				if (p->propgroup[i] == p->groups[g])
					break;
		}
		start = size;
		if (g != p->ngroups) {
			TRACE((p->name, 5, "get_metadata: i=%d, MetaCode=%d, j=%d, ListCount=%d", i, pfs_meta_props[i], g, counts[g]));
			for (j = 0; j < counts[g]; j++) {
				struct mtp_objprop *list = lists[g];

				if (list[j].code == 0xdc02) {
					p->last_handle = handle;
					p->last_format = *(unsigned short *)list[j].val.u.raw;
					TRACE((p->name, 5, "get_metadata: object_handle=%#x, format=%#x", p->last_handle, p->last_format));
				} else if (list[j].code == pfs_meta_props[i]) {
					if (i > 1) {
						if (list[j].datatype != 0xffff) {
							err = EINVAL;
							break;
						}
						if (size == 0) {
							err = ENOMEM;
							break;
						}
						len = wcstombs(dst, list[j].val.u.str, size - 1);
						if (len < 0 || len >= size || dst[len] != '\0') {
							err = ERANGE;
							break;
						}
						TRACE((p->name, 5, "get_metadata(i=%d,j=%d,k=%d): PropCode=%#x, nbytes=%d, wcstombs len=%d, data='%s'",
						    i, g, j, list[j].code, size, len, dst));
						len++;
						dst += len;
						size -= len;
					} else {
						if (i == 0) {
							value = *(unsigned short *)list[j].val.u.raw;
							memcpy(dst, &value, sizeof value);
							TRACE((p->name, 5, "get_metadata(i=%d,j=%d,k=%d): PropCode=%#x, nbytes=%d, Uint16=%#x",
							    i, g, j, list[j].code, size, value));
						} else if (i == 1) {
							value = *(unsigned *)list[j].val.u.raw;
							memcpy(dst, &value, sizeof value);
							TRACE((p->name, 5, "get_metadata(i=%d,j=%d,k=%d): PropCode=%#x, nbytes=%d, Uint32=%#x",
							    i, g, j, list[j].code, size, value));
						} else {
							TRACE((p->name, 5, "get_metadata(i=%d,j=%d,k=%d): PropCode=%#x", i, g, j, list[j].code));
							err = EINVAL;
							break;
						}
						dst += 4;
						size -= 4;
					}
				}
			}
		}
		if (err != 0) {
			TRACE((p->name, 2, "get_metadata ERROR (i=%d,j=%d,k=%d): PropCode=%#x, DataType=%d, status=%d",
			    i, g, j, lists[g][j].code, lists[g][j].datatype, err));
			break;
		}
		if (size == start) {
			if (i < 2) {
				memset(dst, 0, 4);
				dst += 4;
				size -= 4;
			} else {
				*dst++ = '\0';
				size--;
			}
		}
	}
	for (g = 0; g < p->ngroups; g++) {
		if (lists[g] != p->plist) {
			for (j = 0; j < counts[g]; j++)
				mtp_propval_free(&lists[g][j].val);
			free(lists[g]);
		}
	}
out:
	*nread = dst - buf;
	return err;
}

static int pfs_get_meta_item(struct pfs_mtp *p, struct pfs_dirctx *ctx, int idx, void *out, int size, void *pnread)
{
	int *nread = pnread;
	unsigned handle;
	char *s;
	char *end;
	int err;
	int i;

	if (!ctx->has_parent)
		return EINVAL;
	handle = ctx->index;
	if (p->ngroups == 0 || p->propgroup[idx] == 0 || (p->group_prop == 0 && p->propgroup[idx] == (unsigned)-1))
		return 0x30;
	if (handle == p->meta_handle) {
again:
		if (idx == 0) {
			memcpy(out, &p->meta[0], 4);
			*nread = 4;
			return 0;
		}
		if (idx == 1) {
			memcpy(out, &p->meta[4], 4);
			*nread = 4;
			return 0;
		}
		s = &p->meta[8];
		end = &p->meta[sizeof p->meta - 1];
		for (i = idx - 2; i != 0; i--) {
			while (*s != '\0' && s < end)
				s++;
			if (*s++ != '\0')
				return ERANGE;
		}
		i = strlen(s) + 1;
		if (i > size) {
			s[size - 1] = '\0';
			*nread = size;
		} else {
			*nread = i;
		}
		memcpy(out, s, *nread);
		return 0;
	}
	p->meta_handle = 0;
	err = pfs_get_metadata(p, ctx, p->meta, sizeof p->meta, nread);
	TRACE((p->name, 5, "get_cached_metadata: metadata_code=%d, status=%d, handle=%#x", idx, err, handle));
	if (err != 0)
		return err;
	p->meta_handle = handle;
	goto again;
}

struct pfs_uid {
	unsigned				d[4];
};

struct pfs_date {
	unsigned short			year;
	unsigned char			x02;
	unsigned char			x03;
	unsigned char			x04;
	unsigned char			day;
	unsigned char			month;
	unsigned char			x07;
	char					text[40];
};

struct pfs_drminfo {
	char					drm;
	char					flag;
	char					x02[6];
	int64_t					x08;
};

struct pfs_xmlbuf {
	char					*data;
	int						x04;
	int						len;
	int						x0c;
	int						x10;
};

static int pfs_devctl(struct pfs_mtp *p, struct pfs_dirctx *ctx, unsigned ioflag, int dcmd, void *arg, int nbytes, int *pret)
{
	struct mtp_propval val;
	unsigned short rc;
	unsigned value;
	char *data = arg;
	struct iofs_driver *drv = p->dev.driver;
	unsigned handle = ctx->has_parent ? ctx->index : (unsigned)-1;
	int err;
	int i;

	p->verbose = p->dev.driver->verbose;
	if (drv->verbose > 1)
		fs_log(p->name, 5, "enter pfs_devctl: handpath=%u/%#x, dcmd=%#x, data=%p, nbytes=%d", ctx->has_parent, handle, dcmd, arg,
		    nbytes);
	err = EINVAL;
	*pret = 0;
	switch (dcmd) {
	case 0x40100215:
		if (p->mtp.ops[OP_GET_OBJECT_PROP_VALUE](&p->mtp, handle, 0xdc41, 10, &val, &rc) == 0) {
			*(struct pfs_uid *)data = *(struct pfs_uid *)val.u.raw;
			*pret = sizeof(struct pfs_uid);
			err = 0;
		}
		break;
	case 0x40010e64:
		TRACE((p->name, 5, "case DCMD_MEDIA_SONG:"));
		if (nbytes > 0) {
			err = pfs_get_meta_item(p, ctx, 2, data, nbytes, pret);
			if (err != 0)
				err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc44);
		}
		break;
	case 0x40010e65:
		TRACE((p->name, 5, "case DCMD_MEDIA_ALBUM:"));
		if (nbytes > 0) {
			err = pfs_get_meta_item(p, ctx, 4, data, nbytes, pret);
			if (err != 0)
				err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc9a);
		}
		break;
	case 0x40010e66:
		TRACE((p->name, 5, "case DCMD_MEDIA_ARTIST:"));
		if (nbytes > 0) {
			err = pfs_get_meta_item(p, ctx, 3, data, nbytes, pret);
			if (err != 0)
				err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc46);
		}
		break;
	case 0x40010e67:
		TRACE((p->name, 5, "case DCMD_MEDIA_GENRE:"));
		if (nbytes > 0) {
			err = pfs_get_meta_item(p, ctx, 5, data, nbytes, pret);
			if (err != 0)
				err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc8c);
		}
		break;
	case 0x40010e68:
		TRACE((p->name, 5, "case DCMD_MEDIA_COMPOSER:"));
		if (nbytes > 0)
			err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc96);
		break;
	case 0x40010e6a:
		TRACE((p->name, 5, "case DCMD_MEDIA_TRACK_NUM:"));
		if (nbytes > 0) {
			char buf[32];

			err = pfs_get_meta_item(p, ctx, 0, &value, sizeof value, pret);
			if (err != 0)
				err = pfs_get_int_prop(p, handle, &value, 0xdc8b);
			if (err == 0) {
				itoa(value, buf, 10);
				*pret = strlen(buf) + 1;
				if (nbytes < *pret) {
					*pret = nbytes;
					buf[nbytes - 1] = '\0';
				}
				memcpy(data, buf, *pret);
			}
		}
		break;
	case 0x40010e6b:
		TRACE((p->name, 5, "case DCMD_MEDIA_PUBLISHER:"));
		if (nbytes > 0)
			err = pfs_get_prop_string(p, handle, data, nbytes, pret, 0xdc90);
		break;
	case 0x40300e69:
		TRACE((p->name, 5, "case DCMD_MEDIA_RELEASE_DATE:"));
		if (nbytes >= sizeof(struct pfs_date)) {
			struct pfs_date *d = (struct pfs_date *)data;

			memset(d->text, '0', 8);
			d->text[8] = '\0';
			err = pfs_get_meta_item(p, ctx, 7, d->text, nbytes, pret);
			if (err != 0)
				err = pfs_get_prop_string(p, handle, d->text, sizeof d->text, pret, 0xdc99);
			if (err == 0)
				*pret = sizeof(struct pfs_date);
#define DATE	((struct pfs_date *)data)
			DATE->year = (DATE->text[0] - '0') * 1000 + (DATE->text[1] - '0') * 100 + (DATE->text[2] - '0') * 10 +
			    (DATE->text[3] - '0');
			DATE->month = (DATE->text[4] - '0') * 10 + (DATE->text[5] - '0');
			DATE->day = (DATE->text[6] - '0') * 10 + (DATE->text[7] - '0');
			DATE->x04 = 0;
			DATE->x03 = 0;
			DATE->x02 = 0;
			DATE->x07 = 0;
		}
		break;
	case 0xe6b:
		TRACE((p->name, 5, "case DCMD_MEDIA_DURATION:"));
		err = pfs_get_meta_item(p, ctx, 1, &value, sizeof value, pret);
		if (err != 0)
			err = pfs_get_int_prop(p, handle, &value, 0xdc89);
		*pret = value;
		break;
	case 0x80040ec8:
	case 0x80040ec9:
	case 0x80040eca:
	case 0x80040ecb:
	case 0x80040ecc:
	case 0x80040ecd:
		p->flags &= 0xfff0;
		pfs_set_debug(drv, dcmd - 0x80040ec8);
		err = 0;
		break;
	case 0x40100e72:
		TRACE((p->name, 5, "DCMD_MEDIA_INFO_SESSION: num_sessions=%d", p->nsessions));
		if (!(ioflag & 1)) {
			err = EBADF;
			break;
		}
		if (p->nsessions == 0)
			break;
		for (i = p->nsessions - 1; i >= 0; i--)
			if (p->sessions[i].handle == handle)
				break;
		if (i < 0)
			break;
		((struct pfs_drminfo *)data)->drm = p->sessions[i].drm != NULL;
		((struct pfs_drminfo *)data)->flag = ((short)p->flags >> 9) & 1;
		((struct pfs_drminfo *)data)->x08 = -1;
		err = 0;
		break;
	case 0xe73:
		TRACE((p->name, 5, "DCMD_MEDIA_OPEN_SESSION: num_sessions=%d", p->nsessions));
		if (!(ioflag & 1)) {
			err = EBADF;
			break;
		}
		if (!(p->flags & 0x4000)) {
			err = ENOTSUP;
			break;
		}
		err = pfs_open_session(p, handle);
		break;
	case 0xe74:
		TRACE((p->name, 5, "DCMD_MEDIA_CLOSE_SESSION: num_sessions=%d", p->nsessions));
		if (!(p->flags & 0x4000)) {
			err = ENOTSUP;
			break;
		}
		err = pfs_close_session(p, handle);
		break;
	case 0x80040e75:
		TRACE((p->name, 5, "DCMD_MEDIA_SET_STREAM: num_sessions=%d, seek to msec=%d", p->nsessions, *(unsigned *)data));
		if (!(ioflag & 1)) {
			err = EBADF;
			break;
		}
		if (!(p->flags & 0x4000)) {
			err = ENOTSUP;
			break;
		}
		err = pfs_media_seek(p, handle, *(unsigned *)data);
		break;
	case 0x7fff0e76:
		TRACE((p->name, 5, "DCMD_MEDIA_READ_STREAM: num_sessions=%d", p->nsessions));
		if (!(ioflag & 1)) {
			err = EBADF;
			break;
		}
		if (!(p->flags & 0x4000)) {
			err = ENOTSUP;
			break;
		}
		err = pfs_media_read(p, handle, arg, nbytes, pret);
		break;
	case 0xe0a:
	case 0xe0c:
	case 0xe0d:
	case 0xe0e:
	case 0xe0f:
	case 0x80040e0b:
	case 0x80040e10:
	case 0x80040e11:
		err = ENOTSUP;
		break;
	case 0x60000e77:
		if (!(ioflag & 1)) {
			err = EBADF;
			break;
		}
		if (nbytes > 0) {
			struct pfs_xmlbuf xml;

			if (p->remaining != 0)
				pfs_abort_transfer(p, 0);
			memset(&xml, 0, sizeof xml);
			err = pfs_info_xml(p, &xml, 0x80);
			if (err == 0) {
				if (xml.len < nbytes)
					nbytes = xml.len + 1;
				xml.data[nbytes - 1] = '\0';
				memcpy(arg, xml.data, *pret = nbytes);
				xmlbuf_free(&xml);
			}
		}
		break;
	default:
		TRACE((p->name, 5, "pfs_devctl: unknown dcmd: %04x", dcmd));
		err = 0x80000001;
		break;
	}
	if (drv->verbose > 1)
		fs_log(p->name, 5, "exit pfs_devctl, status=%d (%#x), retval=%p/%d", err, err, pret, *pret);
	return err;
}

int pfs_num_files(struct pfs_mtp *p, int *val)
{
	unsigned short rc;
	int hr;

	*val = 0;
	ptp_set_timeouts(p->ptp, 0, 90000);
	hr = p->mtp.ops[7](&p->mtp, -1, 0, 0, val, &rc);
	ptp_set_timeouts(p->ptp, 0, -1);
	TRACE(("PFS", 5, "pfs_num_files: NumObject=%u (hr=%d)", *val, hr));
	return pfs_hr_errno(hr);
}

struct pfs_mtp_msg {
	char					hdr[10];
	unsigned short			code;
	unsigned char			flags;
	unsigned char			nin;
	unsigned char			nout;
	unsigned char			hpos;
	unsigned				params[5];
	unsigned				datalen;
	char					data[1];
};

struct pfs_mtp_reply {
	int						hr;
	unsigned short			rc;
	unsigned char			nout;
	unsigned char			x07;
	unsigned				out[5];
	unsigned				datalen;
};

int pfs_io_msg(struct pfs_mtp *p, unsigned index, int rcvid, void *arg)
{
	unsigned nout;
	unsigned len;
	void *big = NULL;
	struct pfs_mtp_msg *msg = arg;
	struct pfs_mtp_reply *reply;
	char *recvbuf;
	char *sendbuf;
	unsigned sendlen;
	int err;

	nout = msg->nout;
	if (msg->hpos >= 1 && msg->hpos <= 5)
		msg->params[msg->hpos - 1] = index;
	len = msg->datalen;
	if (!(msg->flags & 1)) {
		sendlen = len;
		sendbuf = msg->data;
		recvbuf = NULL;
		len = 0;
		reply = alloca(sizeof *reply);
	} else {
		if (len <= 999)
			reply = alloca(len + sizeof *reply);
		else
			reply = big = malloc(len + sizeof *reply);
		recvbuf = (char *)(reply + 1);
		sendbuf = NULL;
		sendlen = 0;
	}
	reply->hr = mtp_command(&p->mtp, msg->code, msg->nin, msg->params, sendlen, sendbuf, &nout, reply->out, &len, recvbuf, &reply->rc);
	reply->x07 = 0;
	reply->nout = nout;
	reply->datalen = len;
	err = -MsgReply_r(rcvid, 0, reply, len + sizeof *reply);
	if (big != NULL)
		free(big);
	return err == 0 ? 0x80000000 : err;
}

static void pfs_destroy(struct pfs_mtp *p)
{
	struct pfs_drmlib *lib = p->dev.driver->drmlib;
	struct mtp_objprop *list;
	int i;

	TRACE(("PFS", 5, "enter pfs_destroy(dep=%p, ptp=%p): pid=%d, tid=%d", p, p->ptp, getpid(), pthread_self()));
	if (p->ptp != NULL) {
		if (p->flags & 0x4000) {
			for (i = p->nsessions - 1; i >= 0; i--)
				pfs_close_session(p, p->sessions[i].handle);
		} else {
			pfs_abort_transfer(p, p->handle);
		}
	}
	if ((list = p->plist) != NULL) {
		for (i = 0; i < p->plist_count; i++)
			mtp_propval_free(&list[i].val);
		free(list);
		p->plist_count = 0;
		p->plist = NULL;
	}
	if (p->map != NULL && p->dev.getbuf == NULL)
		munmap(p->map, p->mapsize);
	p->map = NULL;
	p->maphandle = 0;
	p->mtp.ops[1](&p->mtp);
	mtp_device_destroy(&p->mtp);
	ptp_free(p->ptp);
	if (lib != NULL && p->drm != NULL)
		lib->destroy(p->drm);
	pfs_free_strings(p);
	if (p->props != NULL) {
		for (i = 0; i < p->nformats; i++)
			free(p->props[i]);
		free(p->nprops);
		free(p->props);
		p->props = NULL;
	}
	fs_log(p->name, 5, "pfs_destroy: pSupportedObjectgFmts=%p", p->formats);
	free(p->formats);
	p->formats = NULL;
	p->x214 = 0;
}

struct pfs_drmfile {
	const char				*name;
	int						size;
	void					*buf;
};

static int pfs_read_drm_files(struct iofs_driver *drv, const char *cfile, const char *kfile, const char *sfile, int verbose)
{
	struct stat st;
	struct pfs_drmfile files[3];
	int fd;
	int err = 0;
	int nread;
	int i;

	files[0].name = kfile;
	files[0].buf = NULL;
	files[1].name = cfile;
	files[1].buf = NULL;
	files[2].name = sfile;
	files[2].buf = NULL;
	for (i = 0; i < 3; i++) {
		fd = open(files[i].name, O_RDONLY);
		if (fd < 0) {
			if (verbose || drv->verbose)
				fs_log("DRM", 2, "read_drm_files: open '%s' failed, i=%d, errno=%d", files[i].name, i, errno);
			err = -1;
			break;
		}
		if (fstat(fd, &st) < 0) {
			if (verbose || drv->verbose)
				fs_log("DRM", 2, "read_drm_files: fstat '%s' failed, i=%d, errno=%d", files[i].name, i, errno);
			err = -2;
			break;
		}
		if ((files[i].buf = malloc(files[i].size = st.st_size)) == NULL) {
			if (verbose || drv->verbose)
				fs_log("DRM", 2, "read_drm_files: malloc %d bytes failed, i=%d", st.st_size, i);
			err = -3;
			break;
		}
		if (files[i].size != (nread = read(fd, files[i].buf, files[i].size))) {
			if (verbose || drv->verbose)
				fs_log("DRM", 2, "read_drm_files: read '%s' failed, i=%d, errno=%d, nread=%d", files[i].name, i, errno, nread);
			err = -4;
			break;
		}
		TRACE(("DRM", 5, "read_drm_files: read '%s', i=%d, nread=%d OK", files[i].name, i, nread));
		close(fd);
	}
	if (err == 0) {
		if ((err = drv->drmlib->load(files[0].buf, files[0].size, files[1].buf, files[1].size, files[2].buf)) != 0)
			i = 0;
	} else if (fd >= 0)
		close(fd);
	for (i = 0; i < 3; i++)
		free(files[i].buf);
	return err;
}

static struct iofs_driver *pfs_driver;

static int pfs_init_dev(struct pfs_mtp *p, int force)
{
	struct iofs_driver *drv = p->dev.driver;
	wchar_t name[20];
	unsigned short rc[52];
	struct mtp_devinfo *info;
	unsigned mode;
	uint64_t size;
	int hr;

	p->name = drv->module->name;
	TRACE((p->name, 5, "pfs_init_dev: dep=%p, drp=%p, mtp=%p, ptp=%p, pid=%d", p, drv, &p->mtp, p->ptp, getpid()));
	if (drv->getsize > 0 && drv->getbuf == NULL) {
		void *buf = mmap(NULL, drv->getsize, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, NOFD, 0);

		if (buf == MAP_FAILED)
			return ENOMEM;
		drv->getbuf = buf;
	}
	pfs_driver = drv;
	p->dev.getbuf = drv->getbuf;
	p->dev.getsize = drv->getsize;
	p->dev.unique = drv->unique;
	mtp_device_create(&p->mtp);
	swprintf(name, 20, L"%p", p->ptp);
	hr = p->mtp.ops[0](&p->mtp, name, pfs_nop, 0);
	if (hr == 0) {
		info = NULL;
		hr = pfs_get_device_info(p, &info);
		if (hr != 0) {
			info = NULL;
			fs_log(p->name, 2, "Error reading device info: hr=%d", hr);
			if (!force)
				goto out;
			hr = 0;
		} else {
			hr = p->mtp.ops[3](&p->mtp, 1, rc);
		}
		p->plist = NULL;
		p->verbose = drv->verbose;
		pfs_device_info(p, info, NULL, 0);
		if (hr == 0) {
			if (p->unsupported == 0) {
				p->dir_off = -1;
				p->dir_last = 0;
				p->dir = -1;
				p->nrefs = pfs_get_handles(p, -1, &p->refs);
				if (p->nrefs <= 0 || (hr = pfs_get_object_info(p, p->refs[0], &mode, NULL, NULL, &size)) != 0) {
					pfs_free_handles(p);
					p->unsupported = 0xfff7;
					p->dir = 0;
				}
				hr = 0;
			}
			p->dev.bus = "usb";
			p->dev.version = ptp_get_version(p->ptp);
			p->dev.iface = ptp_get_iface(p->ptp);
			p->dev.x18 = p->dev.driver->_reserved4[1];
			if (PFS_TRACE)
				p->dev.module = "media-pfs";
			else
				p->dev.module = "media";
			p->dev.dflags |= 1;
			TRACE((p->name, 5, "PFS MOUNT: mnt=%s, device=%s, status=%d", p->dev.x18, p->dev.bus, pfs_dev_init(&p->dev)));
			pfs_dev_init(&p->dev);
			p->x214 = 1;
		} else {
			fs_log(p->name, 5, "pfs_init_dev: OpenSession: hr=%d, RC=%#x", hr, rc[0]);
		}
	}
out:
	if (hr != 0) {
		p->mtp.ops[1](&p->mtp);
		mtp_device_destroy(&p->mtp);
	}
	return pfs_hr_errno(hr);
}

int ptp_event_get(void *handle, int *type, usbd_device_instance_t *inst);
struct ptp *ptp_insert(void *handle, usbd_device_instance_t *inst);
void *ptp_user_handle(void *arg, usbd_device_instance_t *inst);
int ptp_usb_reset(int fd);
int ptp_free(struct ptp *ptp);
struct pfs_dev *pfs_dev_alloc();
int pfs_dev_destroy(struct pfs_dev *dev);

static int pfs_pulse(void *ctp, int code, unsigned flags, void *handle)
{
	struct iofs_driver *drv = handle;
	usbd_device_instance_t inst;
	int type;
	struct pfs_mtp *p;
	struct ptp *ptp;
	int fd;
	int i;

	while (ptp_event_get(drv->ptp, &type, &inst)) {
		TRACE(("PFS", 5, "enter pfs_pulse: value=%d, handle=%p, pid=%d, tid=%d", type, handle, getpid(), pthread_self()));
		if (type == 1) {
			p = (struct pfs_mtp *)pfs_dev_alloc(drv, 0);
			if (p == NULL)
				return EAGAIN;
			for (i = 0; i < 2; i++) {
				p->ptp = ptp = ptp_insert(p, &inst);
				if (ptp == NULL) {
					if (errno == ENODEV)
						break;
					continue;
				}
				p->dev.driver = drv;
				if (pfs_init_dev(p, i) == 0) {
					p->dev.readdir = pfs_readdir;
					p->dev.stat = pfs_getattr;
					p->dev.read = pfs_read;
					p->dev.devctl = pfs_devctl;
					p->dev.info = pfs_info;
					p->dev.unmount = pfs_destroy;
					p->dev.close = pfs_close;
					p->verbose = drv->verbose;
					return 0;
				}
				TRACE(("PFS", 5, "pfs_pulse: init error, reset device!"));
				fd = ptp_open((char *)ptp, -1);
				if (fd > 0) {
					ptp_usb_reset(fd);
					ptp_close(fd);
				}
				usleep(200000);
				ptp_free(ptp);
			}
			pfs_dev_destroy(&p->dev);
		} else if (type == 2) {
			p = ptp_user_handle(drv->ptp, &inst);
			if (p != NULL) {
				TRACE(("PFS", 5, "pfs_pulse: call media_devio_destroy, dep=%p, ptp=%p", p, p->ptp));
				ptp_free(p->ptp);
				p->ptp = NULL;
				pfs_dev_destroy(&p->dev);
			}
		}
	}
	return 0;
}

void ptp_set_force(struct ptp_driver *drv, int force);
int ptp_vend_prod_add(void *arg, int id, const char *str);
void subopthelp(struct subopt_ctx *ctx, char **opts, char **usage, int flags);
int strtosize(const char *s, char **end, int min, int max);
void *iface_find(void *globals, const char *name, const char *type);

enum {
	OPT_USE,
	OPT_DRM,
	OPT_DEBUG,
	OPT_FORCE,
	OPT_IGNORE,
	OPT_XGET,
	OPT_GETFIX,
	OPT_GETSIZE,
	OPT_NOPLIST,
	OPT_NOREFS,
	OPT_TEST,
	OPT_CFILE,
	OPT_KFILE,
	OPT_SFILE,
	OPT_MOUNT,
	OPT_BUFFER,
	OPT_DEVICE,
	OPT_RENAME
};

static int pfs_options(struct iofs_driver *drv, char *options, int arg)
{
	char *opt = "";
	char *value = NULL;
	int err = 0;
	int drm = 0;
	const char *kfile = "/etc/pfs/drm_private_key.bin";
	const char *cfile = "/etc/pfs/drm_certificate.bin";
	const char *sfile = "/etc/pfs/drm_serial_number.bin";
	static char *pfs_opts[] = {
		"use",
		"drm",
		"debug\0?=<level>",
		"force\0?[<VP>]",
		"ignore",
		"xget\0?[=<VP>]",
		"getfix\0?[=<VP>]",
		"getsize\0?={filesize}",
		"noplist\0?=<VP>",
		"norefs",
		"test",
		"cfile\0?={file}",
		"kfile\0?={file}",
		"sfile\0?={file}",
		"mount\0?={path}",
		"buffer\0?={buffer_size}",
		"device\0?={busno}:{devno}:{iface}",
		"rename",
		NULL
	};

	static char *pfs_usage[] = {
		"drm", "\tDRM required, fail if cannot initialize",
		"getsize", "\tSpecfies size of pre-allocated buffer to read entire file",
		"xget", "\tSpecfies devices that can used the extended duration get object mechanism",
		"getfix", "\tSpecfies devices that need to read entire file into memory at once",
		"force", "\tForce devices to be treated as MTP devices (known specifies known set of devices)",
		"noplist", "\tNo use of property lists to get metadata",
		"cfile", "\tName of file containing a certificate (for DRM)",
		"kfile", "\tName of file containing RSA private key (for DRM)",
		"sfile", "\tName of file containing serial number (for DRM)",
		"mount", "\tpath to mount file system on",
		"buffer", "\tUSB Buffer size",
		"device", "\tUSB device to attach to",
		"rename", "\trename play list directories and files to be unique",
		"", "\t",
		"\t<VP> is Vendor-Product: '=known' or '={VVVV[PPPP]}' hex values",
		"\t(unqualified option (no '=') means apply to all devices)",
		NULL
	};
	char flags[4];
	struct subopt_ctx ctx = { { drv->module->name, 0 }, arg };
	char *last;
	int idx;
	int force;
	int n;

	memset(flags, 0, sizeof flags);
	drv->unique = 0;
	drv->refs = 1;
	drv->bufsize = 0;
	drv->device[0] = -1;
	while (err == 0 && options != NULL && *options != '\0') {
		opt = options;
		if (ctx.log.any) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		value = NULL;
		switch (getsubopt(&options, pfs_opts, &value)) {
		case OPT_USE:
			subopthelp(&ctx, pfs_opts, pfs_usage, 0);
			return 44;
		case OPT_DEBUG:
			if (value != NULL)
				drv->verbose = strtoul(value, NULL, 0);
			else
				drv->verbose++;
			pfs_set_debug(drv, drv->verbose);
			break;
		case OPT_DRM:
			drm = 1;
			break;
		case OPT_FORCE:
			idx = 0;
			goto vp;
		case OPT_NOPLIST:
			idx = 3;
			if (value != NULL) {
known:
				flags[idx] |= 1;
				if (strcmp(value, "known") == 0) {
					flags[idx] |= 2;
				} else {
					n = strlen(value);
					if ((n != 4 && n != 8) || ptp_vend_prod_add(drv->ptp, idx, value) < 0)
						err = EINVAL;
				}
			} else {
null:
				flags[idx] = -1;
			}
			break;
		case OPT_XGET:
			idx = 1;
			goto vp;
		case OPT_GETFIX:
			idx = 2;
vp:
			if (value != NULL)
				goto known;
			goto null;
		case OPT_GETSIZE:
			if (value == NULL) {
				drv->getsize = 0xa00000;
			} else if (strcmp(value, "0") == 0) {
				drv->getsize = 0;
			} else {
				drv->getsize = strtosize(value, NULL, 0x100000, 0x10000000);
				if (drv->getsize <= 0)
					err = EINVAL;
			}
			break;
		case OPT_NOREFS:
			drv->refs = 0;
			break;
		case OPT_TEST:
			if (value != NULL)
				drv->x54 = strtoul(value, NULL, 0);
			else
				drv->x54++;
			break;
		case OPT_CFILE:
			if (value != NULL)
				cfile = value;
			break;
		case OPT_KFILE:
			if (value != NULL)
				kfile = value;
			break;
		case OPT_SFILE:
			if (value != NULL)
				sfile = value;
			break;
		case OPT_MOUNT:
			if (value != NULL)
				drv->_reserved4[1] = strdup(value);
			break;
		case OPT_BUFFER:
			if (value == NULL || (drv->bufsize = strtosize(value, NULL, 0x400, 0x10000)) <= 0)
				err = EINVAL;
			else
				drv->bufsize = (drv->bufsize + 0x3ff) & ~0x3ff;
			break;
		case OPT_DEVICE:
			if (value != NULL && (value = strtok_r(value, ":", &last)) != NULL &&
			    (drv->device[0] = strtoul(value, NULL, 16)) != -1 && (value = strtok_r(NULL, ":", &last)) != NULL) {
				drv->device[1] = strtoul(value, NULL, 16);
				if ((value = strtok_r(NULL, ":", &last)) != NULL)
					drv->device[2] = strtoul(value, NULL, 16);
			}
			if (value == NULL) {
				fs_log(ctx.log.name, 5, "invalid device option.");
				err = EINVAL;
			}
			break;
		case OPT_RENAME:
			drv->unique = 1;
			break;
		case OPT_IGNORE:
			break;
		default:
			err = suboptif(&ctx, &value);
			break;
		}
	}
	if (drv->_reserved4[1] == NULL)
		drv->_reserved4[1] = "/fs/pfs%#";
	if (err != 0) {
		fs_log(ctx.log.name, 2, "PFS invalid option: %s", opt);
	} else {
		if (flags[1] == -1)
			ptp_vend_prod_add(drv->ptp, 1, "");
		else if (flags[1] & 2)
			ptp_vend_prod_add(drv->ptp, 1, "041e413c");
		if (flags[2] == -1) {
			ptp_vend_prod_add(drv->ptp, 2, "");
		} else if (flags[2] != 1) {
			ptp_vend_prod_add(drv->ptp, 2, "0e791129");
			ptp_vend_prod_add(drv->ptp, 2, "0e791141");
			ptp_vend_prod_add(drv->ptp, 2, "0930000c");
		}
		ptp_set_force(drv->ptp, 1);
		ptp_vend_prod_add(drv->ptp, 0, "045e0710");
		force = flags[0];
		if (force != 0) {
			ptp_set_force(drv->ptp, force);
			if (force != -1 && (force & 2)) {
				ptp_vend_prod_add(drv->ptp, 0, "04e8503c");
				ptp_vend_prod_add(drv->ptp, 0, "069b0764");
			}
		}
		if (flags[3] == -1) {
			ptp_vend_prod_add(drv->ptp, 3, "");
		} else if (flags[3] != 1) {
			ptp_vend_prod_add(drv->ptp, 3, "0e791129");
			ptp_vend_prod_add(drv->ptp, 3, "0e791141");
		}
		drv->drmlib = iface_find(drv->globals, "msdrm10", "msdrm10");
		if (drv->drmlib != NULL && (pfs_read_drm_files(drv, cfile, kfile, sfile, drm) != 0 || drv->drmlib->x14() != 0))
			drv->drmlib = NULL;
		if (drv->drmlib == NULL && drm) {
			fs_log(ctx.log.name, 2, "PFS could not init DRM");
			return EINVAL;
		}
	}
	return err;
}

extern struct iofs_fsys pfs_fsys;
void ptp_alloc_driver(struct ptp_driver **pdrv);
int ptp_start_driver(int coid, int code, unsigned bufopt, int path, int devno, int iface);
void ptp_free_driver(void);

struct iofs_globals {
	char					x00[0x18];
	dispatch_t				*dpp;
	char					x1c[0x3bc - 0x1c];
	int						coid;
};

static void pfs_destroy_driver(struct iofs_driver *drv)
{
	TRACE(("PFS", 5, "pfs_destroy_driver: ifp=%p, static_pfs_drp=%p", drv, pfs_driver));
	if (drv == pfs_driver && drv->getbuf != NULL) {
		TRACE(("PFS", 5, "pfs_destroy_driver: UNMAP getbuffer=%p, getsize=%d", drv->getbuf, drv->getsize));
		munmap(drv->getbuf, drv->getsize);
		drv->getbuf = NULL;
	}
	ptp_free_driver();
}

static int pfs_init(struct iofs_driver *drv, void *unused, char *options);

static struct iofs_driver pfs_drvr = {
	"drvr", NULL, NULL, NULL, NULL, sizeof(struct pfs_mtp), pfs_init
};

static struct iofs_size pfs_sizes[] = {
	{ "=Sglobals", 0x584 },
	{ "=Shier_dir", 0x10 },
	{ "=Spathnode", 0x14 },
	{ "=Scachenode", 0x38 },
	{ "=Sfsys", 0x30 },
	{ "=Sfsocb", 0x18 },
	{ "=Sfsinode", 0x46 },
	{ "=Sfsattr", 0xe8 },
	{ "=Sfsmount", 0x7f0 },
	{ "=Sblkfsattr", 0x190 },
	{ "=Sdriver", 0x44 },
	{ "=Sdevice", 0x3c },
	{ "=Sdrm10", 0x4c },
	{ "=Tdrm_state_t", 0x94 },
	{ "=TDRM_ID", 0x10 },
	{ "=TWMDRMNET_PROXIMITY_CONTEXT", 0x48 },
	{ NULL, 0 }
};

static int pfs_init(struct iofs_driver *drv, void *unused, char *options)
{
	char *opts;
	int err;
	int code;

	if (drv->x5c == 0) {
		drv->getsize = -1;
		drv->getbuf = NULL;
		ptp_alloc_driver(&drv->ptp);
	}
	if (options != NULL && *options != '\0')
		opts = strcpy(__builtin_alloca(strlen(options) + 1), options);
	else
		opts = "";
	err = pfs_options(drv, opts, 0);
	if (err != 0)
		return err;
	if (++drv->x5c == 1) {
		code = pulse_attach(((struct iofs_globals *)drv->globals)->dpp, MSG_FLAG_ALLOC_PULSE, 0, pfs_pulse, drv);
		if (code == -1)
			return -1;
		err = ptp_start_driver(((struct iofs_globals *)drv->globals)->coid, code, drv->bufsize, drv->device[0], drv->device[1],
		    drv->device[2]);
	}
	return err;
}

struct iofs_module_hdr iofs_module = {
	"pfs", 0x100, pfs_sizes, NULL, pfs_destroy_driver, { NULL }, &pfs_drvr, &pfs_fsys
};
