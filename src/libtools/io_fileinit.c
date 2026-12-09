typedef struct IoFile {
    char w[188];
    void *fp;
    int fd;
} IoFile;

extern int io_file_open(void *a, void *b, int c, int d, int crc) __asm__("FUN_0001ce84");
extern int io_flush(IoFile *f) __asm__("FUN_0001ae9c");
extern int StarRec_PAL_fclose(void *fp);
extern int StarRec_PAL_close(int fd);
extern void internStarRec_PAL_free(void *p);

int StarRec_IoFileInit(void *a, void *b, int c, int d)
{
    int rc = 0;
    if (a == 0)
        rc = 2;
    else if (b == 0)
        rc = 2;
    else
        rc = io_file_open(a, b, c, d, 0);
    return rc;
}

int StarRec_IoFileCRCInit(void *a, void *b, int c, int d)
{
    int rc = 2;
    if (a != 0) {
        if (b != 0)
            rc = io_file_open(a, b, c, d, 1);
    }
    return rc;
}

int StarRec_IoFileClose(IoFile **h)
{
    int rc = 1;
    IoFile *f;
    if (h != 0) {
        if (*h != 0) {
            rc = io_flush(*h);
            f = *h;
            if (f->fp != 0) {
                if (StarRec_PAL_fclose(f->fp) != 0)
                    rc = 10;
            }
            if (f->fd != 0) {
                if (StarRec_PAL_close(f->fd) != 0)
                    rc = 10;
            }
            if (rc == 0) {
                internStarRec_PAL_free(f);
                *h = (IoFile *)rc;
            }
        }
    }
    return rc;
}
