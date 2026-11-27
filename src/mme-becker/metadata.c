#include <devctl.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#include "explore.h"

struct md_entry {
    const char *name;
    void (*get)(struct md_buf *md, const struct md_entry *e, void *fd, const char *arg);
    int dcmd;
};

struct md_date {
    unsigned short year;
    unsigned char sec;
    unsigned char min;
    unsigned char hour;
    unsigned char day;
    unsigned char mon;
    unsigned char wday;
    char pad[40];
};

struct md_hdl {
    int pad[4];
    struct md_buf md;
};

int metadata_add(struct md_buf *md, int type, const char *name, const void *data, int len);

static void md_string_get(struct md_buf *md, const struct md_entry *e, void *fdp, const char *arg)
{
    char buf[0x401];
    int len;
    int *fd = fdp;
    int max = 0x400;

    if (arg != NULL && strncmp(arg, "max=", 4) == 0)
        max = strtol(arg + 4, NULL, 10);
    if ((unsigned)max > 0x400)
        max = 0x400;
    switch (devctl(*fd, e->dcmd, buf, sizeof buf, &len)) {
    case EOK:
        if ((unsigned)len > 0x3ff)
            break;
        len = len > max ? max : len;
        buf[len] = '\0';
        metadata_add(md, 2, e->name, buf, len + 1);
        break;
    case ENOTTY:
    case ENOTSUP:
    case ENOSYS:
        break;
    default:
        metadata_add(md, 0, e->name, NULL, 0);
        break;
    }
}

static void md_date_get(struct md_buf *md, const struct md_entry *e, void *fdp, const char *arg)
{
    struct md_date d;
    struct tm tm;

    if (devctl(*(int *)fdp, e->dcmd, &d, sizeof d, NULL) == EOK) {
        tm.tm_sec = d.sec;
        tm.tm_min = d.min;
        tm.tm_hour = d.hour;
        tm.tm_mday = d.day;
        tm.tm_mon = d.mon - 1;
        tm.tm_year = d.year - 1900;
        tm.tm_wday = d.wday;
        tm.tm_yday = -1;
        tm.tm_isdst = -1;
        tm.tm_gmtoff = 0;
        tm.tm_zone = NULL;
        metadata_add(md, 3, e->name, &tm, sizeof tm);
    }
}

static const struct md_entry md_table[] = {
    { "title", md_string_get, 0x40010e64 },
    { "album", md_string_get, 0x40010e65 },
    { "artist", md_string_get, 0x40010e66 },
    { "genre", md_string_get, 0x40010e67 },
    { "composer", md_string_get, 0x40010e68 },
    { "publisher", md_string_get, 0x40010e6b },
    { "name", md_string_get, 0x40010e6c },
    { "release_date", md_date_get, 0x40300e69 },
    { NULL, NULL, 0 }
};

int metadata_parse(struct md_buf *md, int *fd, const char *types)
{
    const struct md_entry *e = md_table;
    const struct md_entry *m;
    char *p;
    char *name;
    char *arg;

    if (strcmp(types, "*") == 0) {
        for (; e->name != NULL; e++)
            e->get(md, e, fd, NULL);
        return 0;
    }
    if (types != NULL && *types != '\0')
        p = strcpy(__builtin_alloca(strlen(types) + 1), types);
    else
        p = "";
    while (p != NULL && *p != '\0') {
        arg = NULL;
        name = p;
        while (*p != '\0' && *p != ',') {
            if (*p == ':') {
                *p++ = '\0';
                arg = p;
                while (*p != '\0' && *p != ',')
                    p++;
                break;
            }
            p++;
        }
        if (*p != '\0')
            *p++ = '\0';
        for (m = e; m->name != NULL; m++) {
            if (strcmp(name, m->name) == 0) {
                m->get(md, m, fd, arg);
                break;
            }
        }
    }
    return 0;
}

int metadata_add(struct md_buf *md, int type, const char *name, const void *data, int len)
{
    unsigned char nlen;
    int hdr;
    int size;
    unsigned off;
    unsigned nsize;
    char *rec;
    void *p;

    nlen = strlen(name);
    hdr = (nlen + 14) & ~7;
    size = hdr + len;
    off = md->len != 0 ? md->len - 4 : 0;
    if (((size + 7) & ~7) + off + 4 > md->size) {
        nsize = (off + size + 0x203) & ~0x1ff;
        if ((p = realloc(md->data, nsize)) == NULL)
            return -1;
        md->data = p;
        md->size = nsize;
    }
    rec = (char *)md->data + off;
    *(int *)rec = size;
    rec[4] = type;
    rec[5] = nlen;
    strcpy(rec + 6, name);
    memcpy(rec + hdr, data, len);
    size = (size + 7) & ~7;
    *(int *)(rec + size) = 0;
    md->len = off + size + 4;
    return 0;
}

int metadata_ms_get(struct md_hdl *hdl, int flags, uint64_t msid, const char *file, const char *types, unsigned *len)
{
    char path[4000];
    int fd;
    int n;

    if (file == NULL || *file != '/') {
        errno = EINVAL;
        return -1;
    }
    n = mme_ms_mountpath_get(msid, path, sizeof path);
    if (n == -1 || n == 0)
        return -1;
    snprintf(path + n - 1, sizeof path - 1 - n, "%s", file);
    if ((fd = open64(path, O_RDONLY)) == -1)
        return -1;
    hdl->md.len = 0;
    metadata_parse(&hdl->md, &fd, types);
    close(fd);
    *len = hdl->md.len;
    return 0;
}
