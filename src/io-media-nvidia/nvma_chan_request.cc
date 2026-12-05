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
    int x10;
    int x14;
};

int nvma_next_seq(nvma_chan *c) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");

int nvma_chan_request(nvma_chan *c, int a, int b, int *seq) __asm__("FUN_0814dfa0");
int nvma_chan_request(nvma_chan *c, int a, int b, int *seq)
{
    nvma_req r;
    *seq = nvma_next_seq(c);
    register int z2 __asm__("r4") = 0;
    register int z1 __asm__("r1") = 0;
    register int id __asm__("r3") = c->id;
    r.chan = id;
    r.x14 = z1;
    r.a = a;
    r.seq = *seq;
    r.b = b;
    r.x10 = z2;
    if (nvma_send(5, &r, 24)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}
