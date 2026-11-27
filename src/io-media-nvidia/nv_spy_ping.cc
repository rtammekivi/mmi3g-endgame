/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSpyHandler {
    char x0[0xc4];
    int err;
};

bool nv_spy_ping(NvSpyHandler *s)
{
    s->err = 0;
    return true;
}
