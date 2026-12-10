typedef struct MemSeek {
    char w0[0xc4];
    unsigned int end;
    int pos;
} MemSeek;

int io_mem_seek(MemSeek *h, int off, unsigned int whence) __asm__("FUN_0001d2ac");

int io_mem_seek(MemSeek *h, int off, unsigned int whence)
{
    int rc = 0;
    int t = 0;

    if (h == 0)
        rc = 1;
    else {
        switch (whence) {
        case 0:
            t = off;
            break;
        case 1:
            t = h->pos + off;
            break;
        case 2:
            t = h->end + off;
            break;
        default:
            rc = 2;
            break;
        }
        if ((unsigned int)t > h->end)
            rc = 5;
        else if (t < 0)
            rc = 5;
        else
            h->pos = t;
    }
    return rc;
}
