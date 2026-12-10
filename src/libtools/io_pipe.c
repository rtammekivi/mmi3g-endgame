typedef struct IoPipe {
    char w[188];
    int pipe;
} IoPipe;

extern int StarRec_PAL_PipeRead(int pipe, void *p, int n);
extern int StarRec_PAL_PipeWrite(int pipe, void *p, int n);

int io_pipe_read(IoPipe *h, void *p, int n, int *out) __asm__("FUN_0001d4ac");
int io_pipe_write(IoPipe *h, void *p, int n, int *out) __asm__("FUN_0001d504");

int io_pipe_read(IoPipe *h, void *p, int n, int *out)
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
        r = StarRec_PAL_PipeRead(h->pipe, p, n);
        if (r != 0) {
            if (r == 3)
                rc = 5;
            else
                rc = 10;
        }
    }
    return rc;
}

int io_pipe_write(IoPipe *h, void *p, int n, int *out)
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
        r = StarRec_PAL_PipeWrite(h->pipe, p, n);
        if (r != 0) {
            if (r == 3)
                rc = 5;
            else
                rc = 10;
        }
    }
    return rc;
}
