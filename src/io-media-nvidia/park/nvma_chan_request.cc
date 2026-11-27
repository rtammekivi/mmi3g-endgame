/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern int nvma_error __asm__("d_0838215c");

struct nvma_chan {
    char pad0[36];
    int id;
};

struct nvma_req {
    int chan;
    int a;
    int seq;
    int b;
    long long x10;
};

int nvma_next_seq(nvma_chan *c) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");

int nvma_chan_request(nvma_chan *c, int a, int b, int *seq) __asm__("FUN_0814dfa0");
int nvma_chan_request(nvma_chan *c, int a, int b, int *seq)
{
    nvma_req r;
    *seq = nvma_next_seq(c);
    r.chan = c->id;
    r.a = a;
    r.seq = *seq;
    r.b = b;
    r.x10 = 0;
    if (nvma_send(5, &r, 24)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}
