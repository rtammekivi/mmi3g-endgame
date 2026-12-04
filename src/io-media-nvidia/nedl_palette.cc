/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ycc {
    unsigned char y;
    unsigned char cb;
    unsigned char cr;
};

struct ycc_msg {
    int cmd;
    int x4;
    ycc c[16];
};

struct nedl {
    char pad0[0x244];
    int x244;
    unsigned int pal[16];
    char pad288[0x2bc - 0x288];
    void *port;
};

int nv_port_set_palette(void *p, unsigned int *pal) __asm__("FUN_08149d40");

int nedl_cmd_set_palette(nedl *self, ycc_msg *m) __asm__("FUN_0809c460");

int nedl_cmd_set_palette(nedl *const self, ycc_msg *m)
{
    for (unsigned int i = 0; i < 16; i++)
        self->pal[i] = 0xff000000 | m->c[i].y << 16 | m->c[i].cr << 8 | m->c[i].cb;
    if (self->x244)
        nv_port_set_palette(self->port, self->pal);
    return 0;
}
