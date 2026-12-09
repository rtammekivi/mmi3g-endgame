typedef struct IoPipe {
    char w[188];
    int pipe;
} IoPipe;

extern int StarRec_PAL_PipeConnect(int pipe);

int io_pipe_connect(IoPipe *h) __asm__("FUN_0001d69c");

int io_pipe_connect(IoPipe *h)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else {
        if (StarRec_PAL_PipeConnect(h->pipe) != 0)
            rc = 10;
    }
    return rc;
}
