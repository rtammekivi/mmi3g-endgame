typedef struct IoFile {
    char w[188];
    void *fp;
    int fd;
} IoFile;

extern int StarRec_PAL_fseek(void *fp, int off, unsigned int whence);
extern int StarRec_PAL_seek(int fd, int off, unsigned int whence);
extern int StarRec_PAL_ftell(void *fp);
extern int StarRec_PAL_tell(int fd);

int io_file_fseek(IoFile *h, int off, unsigned int whence) __asm__("FUN_0001ccc0");
int io_file_seek(IoFile *h, int off, unsigned int whence) __asm__("FUN_0001cd40");
int io_file_ftell(IoFile *h, int *out) __asm__("FUN_0001cdc0");
int io_file_tell(IoFile *h, int *out) __asm__("FUN_0001ce14");
int io_unsupported(void *h, void *p) __asm__("FUN_0001ce68");

int io_file_fseek(IoFile *h, int off, unsigned int whence)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else {
        switch (whence) {
        case 0:
            if (StarRec_PAL_fseek(h->fp, off, 0) != 0)
                rc = 10;
            break;
        case 1:
            if (StarRec_PAL_fseek(h->fp, off, 1) != 0)
                rc = 10;
            break;
        case 2:
            if (StarRec_PAL_fseek(h->fp, off, 2) != 0)
                rc = 10;
            break;
        default:
            rc = 2;
        }
    }
    return rc;
}

int io_file_seek(IoFile *h, int off, unsigned int whence)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else {
        switch (whence) {
        case 0:
            if (StarRec_PAL_seek(h->fd, off, 0) < 0)
                rc = 10;
            break;
        case 1:
            if (StarRec_PAL_seek(h->fd, off, 1) < 0)
                rc = 10;
            break;
        case 2:
            if (StarRec_PAL_seek(h->fd, off, 2) < 0)
                rc = 10;
            break;
        default:
            rc = 2;
        }
    }
    return rc;
}

int io_file_ftell(IoFile *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        *out = StarRec_PAL_ftell(h->fp);
        if (*out == -1)
            rc = 10;
    }
    return rc;
}

int io_file_tell(IoFile *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        *out = StarRec_PAL_tell(h->fd);
        if (*out == -1)
            rc = 10;
    }
    return rc;
}

int io_unsupported(void *h, void *p)
{
    int rc = 1;
    if (h != 0) {
        if (p == 0)
            rc = 2;
        else
            rc = 7;
    }
    return rc;
}
