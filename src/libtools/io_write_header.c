typedef struct IoState { int p[15]; int w60; } IoState;
typedef struct IoHeader { char name[20]; int major, minor; char s1[50]; char s2[50]; } IoHeader;
typedef struct Io {
    void *f0;
    int (*write)(struct Io *h, const char *p, unsigned n, unsigned *out);
    int w8[4];
    int nl;
    int w28[4];
    unsigned csize;
    int w48[2];
    IoHeader hd;
} Io;
extern int io_encode(Io *h, unsigned c, char *p) __asm__("FUN_0001a1a4") __attribute__((visibility("hidden")));
extern int StarRec_PAL_sprintf(char *d, const char *f, ...);

static inline int io_write_char(Io *h, unsigned c)
{
    int rc = 0;
    register unsigned n __asm__("r13") = 0;
    unsigned out = 0;
    char tmp[4] = {0};

    if (h == 0)
        rc = 1;
    else {
        switch (h->csize) {
        default:
            rc = 10;
            break;
        case 0:
            n = 1;
            break;
        case 2:
            n = 4;
            break;
        case 1:
            n = 2;
            break;
        }
    }
    if (rc == 0) {
        if (h == 0)
            rc = 1;
        else if (c == '\n') {
            if (h->nl == 1 || h->nl == 2) {
                rc = io_encode(h, '\r', tmp);
                if (rc == 0) {
                    rc = h->write(h, tmp, n, &out);
                    if (rc == 0 && out != n)
                        rc = 10;
                }
            }
            if (rc == 0) {
                if (h->nl == 0 || h->nl == 2) {
                    rc = io_encode(h, '\n', tmp);
                    if (rc == 0) {
                        rc = h->write(h, tmp, n, &out);
                        if (rc == 0 && out != n)
                            rc = 10;
                    }
                }
            }
        } else {
            rc = io_encode(h, c, tmp);
            if (rc == 0) {
                rc = h->write(h, tmp, n, &out);
                if (rc != 0 && out != n)
                    rc = 10;
            }
        }
    }
    return rc;
}

int io_write_header(Io *h) __asm__("FUN_0001ab94");

int io_write_header(Io *h)
{
    int rc = 0;
    int done = 0;
    unsigned i;
    char *p;
    char c;
    register int len __asm__("r8");
    char line[200];
    register IoHeader *hd __asm__("r9");

    if (h == 0)
        rc = 1;
    else {
        switch ((unsigned)((IoState *)((char *)h + 124))->w60) {
        case 0:
            ((IoState *)((char *)h + 124))->w60 = 1;
            break;
        case 4:
            hd = &h->hd;
            len = StarRec_PAL_sprintf(line, "#%s V%d.%d", hd->name, hd->major, hd->minor);
            p = line + len;
            if (h->hd.s1[0] != 0)
                p += StarRec_PAL_sprintf(p, " %s", h->hd.s1);
            {
                char *s2 = hd->s2;

                if (s2[0] != 0)
                    p += StarRec_PAL_sprintf(p, " %s", s2);
            }
            StarRec_PAL_sprintf(p, ";");
            i = 0;
            do {
                c = line[i];
                if (c == 0) {
                    done = 1;
                    c = '\n';
                }
                rc = io_write_char(h, c);
                i++;
            } while (rc == 0 && done != 1);
            if (rc == 0)
                ((IoState *)((char *)h + 124))->w60 = 5;
            break;
        case 1:
        case 5:
            break;
        default:
            rc = 10;
            break;
        }
    }
    return rc;
}
