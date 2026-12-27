/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: strdup=0x080458d0 sprintf=0x08045aec memset=0x08045954 */
extern "C" char *strdup(const char *s);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void *memset(void *p, int c, unsigned int n);

extern const char s_bus_fmt[] __asm__("s_082b43c0");
extern const char s_arch_fmt[] __asm__("s_082b43c8");
extern const char s_bios_fmt[] __asm__("s_082b43d0");
extern int nvma_error __asm__("d_0838215c");

struct nvma_dev {
    char pad0[36];
    int client;
    int handle;
    int arch;
    char *arch_name;
    char *bios;
    int x56;
    char pad3c[4];
    int caps;
    int x68;
    int x72;
    char pad4c[720 - 76];
    unsigned short pitch_align;
    unsigned short height_align;
    char pad2d4[732 - 724];
    char *base;
    int used;
    char *lut[2];
    int notifier[2];
    char *bufs;
    char *ctl[2];
    int x768;
    char pad304[1040 - 772];
    int regs;
};
struct nvma_ops {
    void *pad0;
    int (*close)(nvma_dev *dev);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_open_msg {
    int size;
    int client;
};
struct nvma_alloc_msg {
    int client;
    int handle;
    int cls;
    unsigned long long name __attribute__((aligned(8)));
};
struct nvma_free_msg {
    int client;
    int handle;
    int object;
};
struct nvma_info_msg {
    int size;
    int arch;
    int x8;
    int impl;
    unsigned int bios;
    int bios_oem;
    char pad18[44 - 24];
    int x44;
    char pad30[124 - 48];
    int pitch_align;
    int x128;
    int height_align;
    char pad88[168 - 136];
};
struct nvma_card {
    int x0;
    int bus;
    int slot;
    int x12;
};
struct nvma_ctxdma_msg {
    int client;
    int parent;
    int handle;
    int cls;
    int flags;
    int memory;
    int offset;
    int limit;
    int status;
};
struct nvma_mem_msg {
    int client;
    int parent;
    int handle;
    int flags;
    char *addr;
    int x20;
    int limit;
    int x28;
};
struct nvma_event_msg {
    int client;
    int parent;
    int handle;
    int x12;
};
struct nvma_chan_msg {
    int client;
    int parent;
    int type;
    int x12[3];
    int x24;
    int x28;
    int x32;
    int x36;
    int x40;
    int x44;
    int x48;
    int x52;
    int x56[2];
    int regs;
    int x68[7];
};

int nvma_send(int op, void *msg, int size) __asm__("FUN_0815a4a0");
int nvrm_card_info_get(nvma_card *c) __asm__("FUN_0815bca0");
int nvma_rm_free(int client, nvma_free_msg *m) __asm__("FUN_0815b060");
int nvrm_query_client(int client, int handle, int op) __asm__("FUN_0815bc20");
int nvma_rm_get(int client, int handle, int op, void *out) __asm__("FUN_0815b5a0");
void nvma_recs_init(nvma_dev *dev) __asm__("FUN_08150340");
int nvma_outputs_init(nvma_dev *dev) __asm__("FUN_081504e0");

int nvma_dev_open(nvma_dev *dev) __asm__("FUN_0814e040");
int nvma_dev_open(nvma_dev *dev)
{
    nvma_alloc_msg m;
    nvma_free_msg fr;
    nvma_info_msg info;
    nvma_card card;
    nvma_ctxdma_msg s;
    nvma_mem_msg e;
    nvma_event_msg v;
    nvma_chan_msg c;
    char buf[16];
    nvma_open_msg o;
    o.size = 65;
    if (nvma_send(1, &o, sizeof(o))) {
        nvma_error = 3;
        return 0;
    }
    dev->client = o.client;
    dev->handle = 0xbeef0000;
    card.x0 = 0;
    if (nvrm_card_info_get(&card)) {
        nvma_error = 3;
        return 0;
    }
    sprintf(buf, s_bus_fmt, card.bus, card.slot);
    m.client = dev->client;
    m.handle = dev->handle;
    m.cls = 0xff;
    m.name = (unsigned int)buf;
    if (nvma_send(2, &m, sizeof(m))) {
        fr.client = 1;
        fr.handle = 0;
        fr.object = 1;
        nvma_rm_free(1, &fr);
        nvma_error = 3;
        return 0;
    }
    if (nvrm_query_client(dev->client, dev->handle, 1)) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    info.size = sizeof(info);
    if (nvma_rm_get(dev->client, dev->handle, 1, &info)) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->arch = info.arch | info.impl;
    sprintf(buf, s_arch_fmt, dev->arch);
    dev->arch_name = strdup(buf);
    dev->x768 = 0;
    unsigned int bios = info.bios;
    sprintf(buf, s_bios_fmt, bios >> 24, (bios >> 16) & 0xff, (bios >> 8) & 0xff, bios & 0xff,
            info.bios_oem & 0xff);
    buf[14] = 0;
    dev->bios = strdup(buf);
    dev->pitch_align = info.pitch_align;
    dev->height_align = info.height_align;
    dev->x56 = info.x44;
    nvma_recs_init(dev);
    if (!nvma_outputs_init(dev)) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    memset(&c, 0, sizeof(c));
    c.client = dev->client;
    c.parent = dev->handle;
    c.type = 2;
    c.x24 = 0xf00;
    c.x28 = 3;
    c.x32 = 0;
    c.x52 = 0x1000;
    c.x36 = 0x4100;
    c.x44 = 0x1000;
    if (nvma_send(13, &c, sizeof(c))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->regs = c.regs;
    memset(&s, 0, sizeof(s));
    s.client = dev->client;
    s.parent = dev->handle;
    s.handle = 4;
    s.cls = 2;
    s.flags = 1;
    s.memory = 3;
    s.offset = 0;
    s.limit = 0xfff;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    s.client = dev->client;
    s.parent = dev->handle;
    s.handle = 5;
    s.cls = 2;
    s.flags = 1;
    s.memory = 3;
    s.offset = 0;
    s.limit = 0xfff;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    e.client = dev->client;
    e.parent = dev->handle;
    e.handle = 128;
    e.flags = 0x1010;
    e.limit = 0xfff;
    if (nvma_send(10, &e, sizeof(e))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->base = e.addr;
    dev->used = 0;
    memset(e.addr, 0, 0x1000);
    dev->lut[0] = dev->base;
    dev->lut[1] = dev->base + 0x400;
    dev->used = 0x800;
    memset(&s, 0, sizeof(s));
    s.client = dev->client;
    s.parent = dev->handle;
    s.handle = 129;
    s.cls = 2;
    s.flags = 0;
    s.memory = 128;
    s.offset = 0;
    s.limit = 0x7ff;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->bufs = dev->base + dev->used;
    s.handle = 130;
    s.cls = 2;
    s.flags = 0;
    s.offset = dev->used;
    s.limit = 95;
    dev->used += 96;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->ctl[0] = dev->base + dev->used;
    s.handle = 131;
    s.cls = 2;
    s.offset = dev->used;
    s.flags = 0;
    s.limit = 27;
    dev->used += 28;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->ctl[1] = dev->base + dev->used;
    s.handle = 132;
    s.cls = 2;
    s.flags = 0;
    s.offset = dev->used;
    s.limit = 27;
    dev->used += 28;
    if (nvma_send(15, &s, sizeof(s))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    v.client = dev->client;
    v.parent = dev->handle;
    if (nvma_send(14, &v, sizeof(v))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->notifier[0] = v.handle;
    if (nvma_send(14, &v, sizeof(v))) {
        nvma_ops_obj.close(dev);
        nvma_error = 3;
        return 0;
    }
    dev->notifier[1] = v.handle;
    dev->x72 = 0;
    dev->x68 = 3;
    return 1;
}
