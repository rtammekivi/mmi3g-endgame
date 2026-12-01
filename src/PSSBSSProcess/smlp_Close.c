/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int f36;
    int f40;
    int f44;
    char lock[0x1548 - 48];
    int fd;
    char msgq[1];
};

int _dss_io_close(int fd) __asm__("FUN_080bd198");
int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");
int smlp_Close(struct smlp *h) __asm__("FUN_080b1d84");

int smlp_Close(struct smlp *h)
{
    if (!h)
        return 4;
    {
        register struct smlp *s __asm__ ("r8") = h;

        if (h != h->self)
            return 3;
        if (_dss_io_close(s->fd) < 0)
            return 3;
        smlp_SetMode(s, 2);
    }

    return 0;
}
