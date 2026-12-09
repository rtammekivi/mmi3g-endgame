typedef struct IoFile {
    char w[188];
    void *fp;
    int fd;
} IoFile;

extern int StarRec_PAL_fread(void *p, int size, int n, void *fp);
extern int StarRec_PAL_fwrite(void *p, int size, int n, void *fp);
extern int StarRec_PAL_ferror(void *fp);
extern int StarRec_PAL_feof(void *fp);
extern int StarRec_PAL_read(int fd, void *p, int n);

int io_file_fread(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cb68");
int io_file_read(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cbf0");
int io_file_fwrite(IoFile *h, void *p, int n, int *out) __asm__("FUN_0001cc54");

int io_file_fread(IoFile *h, void *p, int n, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        *out = StarRec_PAL_fread(p, 1, n, h->fp);
        if (StarRec_PAL_ferror(h->fp))
            rc = 10;
        else if (*out == 0) {
            if (StarRec_PAL_feof(h->fp))
                rc = 5;
        }
    }
    return rc;
}

int io_file_read(IoFile *h, void *p, int n, int *out)
{
    int rc = 0;
    int r;
    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        *out = 0;
        r = StarRec_PAL_read(h->fd, p, n);
        if (r > 0)
            *out = r;
        else if (r == 0)
            rc = 5;
        else
            rc = 10;
    }
    return rc;
}

int io_file_fwrite(IoFile *h, void *p, int n, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        *out = StarRec_PAL_fwrite(p, 1, n, h->fp);
        if (StarRec_PAL_ferror(h->fp))
            rc = 10;
    }
    return rc;
}
