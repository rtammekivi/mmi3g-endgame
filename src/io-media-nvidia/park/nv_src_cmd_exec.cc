/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion -fno-if-conversion2 */
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvSrcCmd {
    int cmd;
    int x4;
    int *result;
    void *done;
};

struct NvCmdSrc;
struct NvCmdSrcVt {
    void *v[19];
    int (*start)(NvCmdSrc *s);
    int (*stop)(NvCmdSrc *s);
};

struct NvCmdSrc {
    NvCmdSrcVt *vt;
    char pad4[0x48];
    int state;
};

int nv_src_exec(NvCmdSrc *s, NvSrcCmd *c) __asm__("FUN_080f79a0");
int nv_src_exec(NvCmdSrc *s, NvSrcCmd *c)
{
    int cmd = c->cmd;
    if (__builtin_expect(cmd == 0, 0)) {
        if (s->state == 1)
            return 0;
        {
            int r = s->vt->start(s);
            if (NV_SUCCEEDED(r))
                s->state = 1;
            return r;
        }
    } else if (__builtin_expect(cmd == 1, 1)) {
        if (s->state == 0)
            return 0;
        {
            int r = s->vt->stop(s);
            if (NV_SUCCEEDED(r))
                s->state = 0;
            return r;
        }
    }
    return 0x8000000c;
}
