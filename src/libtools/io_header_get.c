typedef struct IoHeader {
    char name[20];
    int major;
    int minor;
    char s1[50];
    char s2[50];
} IoHeader;

typedef struct IoBuf {
    unsigned char *base;
    unsigned char *ptr;
    unsigned int cap;
    unsigned int len;
    int w16;
} IoBuf;

typedef struct Io {
    int w0[5];
    int mode;
    int w24;
    IoBuf *buf;
    int w32[4];
    int bom;
    int w52;
    IoHeader hd;
} Io;

typedef struct IoState {
    int w0[15];
    int state;
} IoState;

#define IO_STATE(h) (((IoState *)((char *)(h) + 124))->state)

#define IO_HEADER_COPY(h, name, major, minor, s1, s2, rc) \
    do { \
        if (IO_STATE(h) == 2) { \
            hd = &(h)->hd; \
            *(name) = hd->name; \
            *(major) = hd->major; \
            *(minor) = hd->minor; \
            *(s1) = (h)->hd.s1; \
            *(s2) = hd->s2; \
        } else \
            rc = 9; \
    } while (0)

extern int io_fmt_default(Io *h) __asm__("FUN_0001ab38");
extern int io_bom_detect(Io *h, int flag) __asm__("FUN_0001a8d4");
extern int io_get_char(Io *h, int *c) __asm__("FUN_0001a5b0");
extern void *StarRec_PAL_memset(void *p, int c, unsigned n);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);
extern int StarRec_PAL_atoi32(const char *s);

static inline int io_parse_header(Io *h, const char *line, unsigned n)
{
    int rc = 0;
    IoHeader *hd = 0;
    unsigned pos = 0;
    int state = 0;
    int k = 0;
    char major[20] = {0};
    char minor[20] = {0};

    if (h == 0)
        rc = 10;
    else if (n == 0)
        rc = 10;
    else {
        hd = &h->hd;
        StarRec_PAL_memset(hd->name, 0, 20);
        StarRec_PAL_memset(h->hd.s1, 0, 50);
        StarRec_PAL_memset(hd->s2, 0, 50);
        StarRec_PAL_memset(major, 0, 20);
        StarRec_PAL_memset(minor, 0, 20);
        hd->major = 0;
        hd->minor = 0;
        while (state != 5 && rc == 0 && pos < n) {
            if (line[pos] == ' ' || line[pos] == '\t') {
                if (k != 0) {
                    state++;
                    k = 0;
                }
            } else {
                switch (state) {
                case 0:
                    if (k < 19) {
                        hd->name[k] = line[pos];
                        k++;
                    } else
                        rc = 10;
                    break;
                case 1:
                    if (line[pos] == '.') {
                        state++;
                        k = 0;
                    } else if (line[pos] != 'V') {
                        if (k < 19) {
                            major[k] = line[pos];
                            k++;
                        } else
                            rc = 10;
                    }
                    break;
                case 2:
                    if (k < 19) {
                        minor[k] = line[pos];
                        k++;
                    } else
                        rc = 10;
                    break;
                case 3:
                    if (k < 49)
                        hd->s1[k++] = line[pos];
                    else
                        rc = 10;
                    break;
                case 4:
                    k = n - pos - 1;
                    state++;
                    if (k < 49) {
                        if (k != 0 && StarRec_PAL_memcpy(hd->s2, line + pos, k) == 0)
                            rc = 10;
                    } else
                        rc = 10;
                    break;
                }
            }
            pos++;
        }
    }
    if (rc == 0) {
        if (hd != 0) {
            hd->major = StarRec_PAL_atoi32(major);
            hd->minor = StarRec_PAL_atoi32(minor);
        }
    }
    return rc;
}

int StarRec_IoHeaderGet(Io *h, char **name, int *major, int *minor, char **s1, char **s2)
{
    int rc = 0;
    IoHeader *hd;

    if (h == 0)
        rc = 1;
    else if (name == 0)
        rc = 2;
    else if (major == 0)
        rc = 2;
    else if (minor == 0)
        rc = 2;
    else if (s1 == 0)
        rc = 2;
    else if (s2 == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 4;
    else {
        int r = 0;

        if (IO_STATE(h) == 0) {
            int fill = h->buf->w16;
            Io *p = h;
            int c = 0;
            char line[200];
            unsigned n;
            _Bool done;

            if (fill != 0)
                r = io_fmt_default(h);
            if (r == 0 && h->bom == 0)
                r = io_bom_detect(h, 1);
            if ((r == 0) & (p != 0)) {
                r = io_get_char(p, &c);
                if (r == 0) {
                    if (c != '#')
                        IO_STATE(p) = 1;
                    else {
                        StarRec_PAL_memset(line, 0, 200);
                        n = 0;
                        done = 0;
                        do {
                            r = io_get_char(p, &c);
                            if (r == 0) {
                                if (c == ';') {
                                    line[n] = 0;
                                    done = 1;
                                } else if ((c == '\n') & !done)
                                    r = 11;
                                else
                                    line[n] = c;
                                n++;
                                if (n > 199)
                                    r = 10;
                            }
                        } while ((r == 0) & !done);
                        if (r == 0) {
                            r = io_get_char(p, &c);
                            if (r == 0) {
                                if (c != '\n')
                                    r = 11;
                                else {
                                    r = io_parse_header(p, line, n);
                                    if (r == 0)
                                        IO_STATE(p) = 2;
                                }
                            }
                        }
                    }
                }
            }
            rc = r;
            if (rc == 0)
                IO_HEADER_COPY(h, name, major, minor, s1, s2, rc);
        } else
            IO_HEADER_COPY(h, name, major, minor, s1, s2, rc);
    }
    return rc;
}
