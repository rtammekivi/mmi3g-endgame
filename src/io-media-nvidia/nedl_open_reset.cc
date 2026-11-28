/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_req {
    int x0;
    int x4;
    int x8;
    int mode;
};

struct nedl {
    char pad0[0x220];
    long x220;
    int x224;
    int x228;
    char pad22c[0x308 - 0x22c];
    float x308;
    int x30c;
    char pad310[0x394 - 0x310];
    char reset[0x4f4 - 0x394];
    int x4f4;
    int x4f8;
    char pad4fc[0x52c - 0x4fc];
    int x52c;
};

void nedl_reset_a(void *p, int v) __asm__("FUN_080a0b20");
void nedl_free_bufs(nedl *self) __asm__("FUN_0809bf80");

int nedl_open_x(nedl *self, nedl_req *a) __asm__("FUN_0809bf00");

int nedl_open_x(nedl *self, nedl_req *a)
{
    self->x308 = 0.0f;
    nedl_reset_a(self->reset, 1);
    self->x30c = 0;
    self->x52c = a->mode;
    self->x228 = 0;
    self->x224 = 0;
    self->x220 = 0;
    self->x4f8 = 0;
    self->x4f4 = 1;
    nedl_free_bufs(self);
    return 0;
}
