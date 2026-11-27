/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

struct CNvAsfParser {
    void *io;
    int state;
    unsigned long long pos;
    void *cb;
    void *cb_ctx;

    int SetCallback(void *f, void *ctx);
};

int CNvAsfParser::SetCallback(void *f, void *ctx)
{
    cb = f;
    cb_ctx = ctx;
    return 0;
}

__asm__(".global FUN_081176a0\n.set FUN_081176a0, _ZN12CNvAsfParser11SetCallbackEPvS0_");
