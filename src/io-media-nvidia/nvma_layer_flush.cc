/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_disp {
    char pad0[76];
    unsigned int caps;
};

struct nvma_stamp {
    unsigned long long done;
    unsigned long long queued;
};

struct nvma_slot {
    void *owner[2];
    nvma_stamp rec[2];
};

struct nvma_surf {
    char pad0[44];
    nvma_slot slots[2];
};

struct nvma_frame {
    unsigned int lo;
    unsigned int hi;
    char pad8[6];
    short busy;
};

struct nvma_layer {
    char pad0[32];
    nvma_disp *disp;
    unsigned char head;
    unsigned char port;
    unsigned char cur;
    char pad27[13];
    int chan;
    char pad38[28];
    nvma_frame *frames[2];
    nvma_surf *bound[2];
    nvma_surf *queued[2];
    int ids[2];
};

struct nvma_ops {
    void *pad0[29];
    void (*poll)(nvma_disp *d, int chan, int *id, int *more);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

int nvma_chan_wait(int chan, long long timeout) __asm__("FUN_08151e60");
unsigned long long nvma_time_conv(unsigned long long t) __asm__("FUN_0814bde0");

void nvma_layer_flush(nvma_layer *l) __asm__("FUN_0814cd80");
void nvma_layer_flush(nvma_layer *l)
{
    nvma_disp *disp = l->disp;
    int port = l->port;
    int id, more;
    nvma_chan_wait(l->chan, -1);
    do {
        nvma_ops_obj.poll(disp, l->chan, &id, &more);
        for (int i = 0; i < 2; i++) {
            if (id == l->ids[i]) {
                unsigned long long t = l->frames[i]->hi;
                t <<= 32;
                unsigned lo = l->frames[i]->lo;
                __asm__ ("" : "+r" (lo));
                t |= lo;
                if (disp->caps & 2)
                    t = nvma_time_conv(t);
                int o = i ^ 1;
                if (l->bound[i]) {
                    l->bound[i]->slots[port].rec[i].done = t;
                    l->queued[i] = l->bound[i];
                    l->bound[i] = 0;
                }
                if (l->queued[o]) {
                    l->queued[o]->slots[port].rec[o].queued = t;
                    l->queued[o]->slots[port].owner[o] = 0;
                    l->queued[o] = 0;
                }
            }
        }
    } while (more);
}
