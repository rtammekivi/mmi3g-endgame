typedef struct IoPipe {
    char w[188];
    int pipe;
} IoPipe;

extern int io_buf_free(IoPipe *h) __asm__("FUN_0001ae9c");
extern int StarRec_PAL_PipeClose(int *pipe);
extern void internStarRec_PAL_free(void *p);

int io_pipe_close(IoPipe **h) __asm__("FUN_0001d6dc");

int io_pipe_close(IoPipe **h)
{
    int rc = 1;
    char *t;

    if (h != 0 && *h != 0) {
        IoPipe *p;
        int err;

        rc = io_buf_free(*h);
        p = *h;
        t = (char *)StarRec_PAL_PipeClose(&p->pipe);
        err = (int)t;
        if (err != 0) {
            rc = 10;
        } else {
            internStarRec_PAL_free(p);
            *h = (IoPipe *)err;
        }
    }
    return rc;
}
