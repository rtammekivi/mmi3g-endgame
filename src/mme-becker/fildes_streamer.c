#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

struct fildes {
    int fd;
    int pos;
};

struct stream {
    void *buf;
    int pad[2];
    struct fildes *priv;
};

int fildes_close(struct stream *s)
{
    struct fildes *f = s->priv;
    close(f->fd);
    free(s->buf);
    free(f);
    return 0;
}

int64_t fildes_size(struct fildes *f)
{
    struct stat st;
    if (fstat(f->fd, &st) != 0)
        return -1;
    return st.st_size;
}

int64_t fildes_peek(struct fildes *f, void *buf, size_t n)
{
    int fd = f->fd;
    int r = read(fd, buf, n);
    if (r > 0 && lseek(fd, -r, SEEK_CUR) < 0)
        r = -1;
    return r;
}

int64_t fildes_read(struct fildes *f, void *buf, size_t n)
{
    int r = read(f->fd, buf, n);
    if (r > 0)
        f->pos += r;
    return r;
}

int64_t fildes_seek(struct fildes *f, int64_t off, int whence)
{
    int r = lseek(f->fd, off, whence);
    if (r >= 0)
        f->pos = r;
    return r;
}

int64_t fildes_write(struct fildes *f, const char *buf, int64_t n)
{
    int64_t total = 0;
    int64_t r;

    if (n > 0) {
        do {
            int64_t chunk = n > 0x7fffffff ? 0x7fffffff : n;
            int w = write(f->fd, buf, chunk);
            if (w < 0) {
                r = total;
                if (r == 0)
                    r = -1;
                return r;
            }
            buf += w;
            f->pos += w;
            total += w;
            n -= w;
        } while (n > 0);
    }
    return total;
}

int64_t fildes_tell(struct fildes *f)
{
    return f->pos;
}

int fildes_unsupported(void)
{
    return -1;
}

struct caps_pad {
    char pad[0x408];
    int f408;
    int f40c;
    int f410;
    int f414;
    int f418;
    char pad2[0x448 - 0x41c];
    int f448;
};

int fildes_set_caps(void *o, struct caps_pad *p)
{
    if (o == 0 || p == 0)
        return 22;
    p->f408 = 0x8000;
    p->f40c = 1;
    p->f414 = 0x300;
    p->f410 = 1;
    p->f418 = 0x80000;
    p->f448 = 8;
    return 0;
}
