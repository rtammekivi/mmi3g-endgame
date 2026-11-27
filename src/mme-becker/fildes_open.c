#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>

void AoLog(int level, const char *fmt, ...);
int AoIterateHoldGet(const char *name, int version, int *idx, void *iface);
void AoRelease(int h);

struct stream {
    char *name;
    void *ops;
    int hold;
    void *priv;
};

struct fdopen_if {
    struct stream *(*open)(const char *path, const char *mode, int fd);
};

struct fildes {
    int fd;
    int pos;
    struct stream s;
};

extern char fildes_ops[] __asm__("d_08224b7c");

struct stream *fildes_open(const char *url, const char *mode)
{
    char m[4];
    int idx;
    struct fdopen_if *iface;
    int fd;
    const unsigned char *p;
    const char *q;
    int c;
    int h;
    struct stream *s;
    struct fildes *f;

    memset(m, 0, 4);
    fd = -1;
    idx = 0;
    p = (const unsigned char *)url;
    c = *p++;
    q = "file";
    while (c != 0 && tolower(c) == *q) {
        c = *p++;
        q++;
    }
    if (c != ':' || *q != 0) {
        while (isalnum(c) || c == '+' || c == '-' || c == '.')
            c = *p++;
        if (c == ':')
            goto fail;
        p = (const unsigned char *)url;
    }
    strncpy(m, mode, 3);
    if (m[2] == ',')
        m[2] = 0;
    if (strcmp(m, "rb") == 0)
        fd = open((const char *)p, O_RDONLY);
    else if (strcmp(m, "wb") == 0)
        fd = open((const char *)p, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) {
        AoLog(2, "filedes Couldn't open '%s' for '%s'.\n", p, m);
    } else {
        while ((h = AoIterateHoldGet("AOStreamerFdOpen", 100, &idx, &iface)) != 0) {
            if ((s = iface->open((const char *)p, mode, fd)) != NULL) {
                if (s->hold == 0)
                    s->hold = h;
                else
                    AoRelease(h);
                return s;
            }
            AoRelease(h);
        }
        if ((f = calloc(1, sizeof *f)) == NULL) {
            close(fd);
        } else {
            f->fd = fd;
            f->s.ops = fildes_ops;
            f->s.priv = f;
            if ((f->s.name = strdup(url)) != NULL)
                return &f->s;
            close(fd);
            free(f);
        }
    }
fail:
    return NULL;
}
