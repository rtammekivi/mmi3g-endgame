typedef struct IoFile {
    void *read, *write, *seek, *tell, *close;
    int w20[42];
    void *fp;
    int fd;
} IoFile;
extern void *internStarRec_PAL_calloc(unsigned n, unsigned size);
extern void internStarRec_PAL_free(void *p);
extern int StarRec_PAL_open(const char *name, int mode);
extern void *StarRec_PAL_fopen(const char *name, const char *mode);
extern int io_init(IoFile *h, int mode, int e) __asm__("FUN_0001adcc");
extern int io_file_read(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cbf0") __attribute__((visibility("hidden")));
extern int io_file_fread(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cb68") __attribute__((visibility("hidden")));
extern int io_file_fwrite(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cc54") __attribute__((visibility("hidden")));
extern int io_file_lseek(IoFile *h, int off, int whence) __asm__("FUN_0001cd40") __attribute__((visibility("hidden")));
extern int io_file_fseek(IoFile *h, int off, int whence) __asm__("FUN_0001ccc0") __attribute__((visibility("hidden")));
extern int io_file_tell(IoFile *h, int *pos) __asm__("FUN_0001ce14") __attribute__((visibility("hidden")));
extern int io_file_ftell(IoFile *h, int *pos) __asm__("FUN_0001cdc0") __attribute__((visibility("hidden")));
extern int io_file_close(IoFile *h) __asm__("FUN_0001ce68") __attribute__((visibility("hidden")));

static inline int io_file_mode(unsigned mode, int cached, const char **s)
{
    int rc = 0;

    switch (mode) {
    case 0:
    case 1:
        if (cached == 1)
            *s = "crb";
        else
            *s = "rb";
        break;
    case 3:
    case 4:
        if (cached == 1)
            *s = "cwb";
        else
            *s = "wb";
        break;
    case 5:
        if (cached == 1)
            *s = "cwb+";
        else
            *s = "wb+";
        break;
    case 6:
        if (cached == 1)
            *s = "crb+";
        else
            *s = "rb+";
        break;
    default:
        rc = 2;
        *s = "";
        break;
    }
    return rc;
}

int FUN_0001ce84(IoFile **out, const char *name, int mode, int e, int cached)
{
    int rc = 2;
    const char *fmt = "";
    IoFile *h;

    if (out == 0)
        rc = 2;
    else if (name == 0)
        rc = 2;
    else {
        rc = 10;
        h = internStarRec_PAL_calloc(sizeof(IoFile), 1);
        if (h != 0) {
            if (mode == 2) {
                h->fd = StarRec_PAL_open(name, 0);
                if (h->fd == -1) {
                    internStarRec_PAL_free(h);
                    rc = 3;
                } else {
                    *out = h;
                    h->read = io_file_read;
                    h->write = io_file_fwrite;
                    h->seek = io_file_lseek;
                    h->tell = io_file_tell;
                    h->close = io_file_close;
                    rc = io_init(h, 2, e);
                    if (rc != 0) {
                        internStarRec_PAL_free(h);
                        *out = 0;
                    }
                }
            } else {
                rc = io_file_mode(mode, cached, &fmt);
                if (rc != 0) {
                    internStarRec_PAL_free(h);
                } else {
                    h->fp = StarRec_PAL_fopen(name, fmt);
                    if (h->fp == 0) {
                        internStarRec_PAL_free(h);
                        rc = 3;
                    } else {
                        *out = h;
                        h->read = io_file_fread;
                        h->write = io_file_fwrite;
                        h->seek = io_file_fseek;
                        h->tell = io_file_ftell;
                        h->close = io_file_close;
                        rc = io_init(h, mode, e);
                        if (rc != 0) {
                            internStarRec_PAL_free(h);
                            *out = 0;
                        }
                    }
                }
            }
        }
    }
    return rc;
}
