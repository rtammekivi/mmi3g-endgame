/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_sem {
    char pad[0x30];
};

struct nedl_slot {
    int a;
    int b;
};

struct nedl {
    char pad0[0x28c];
    void *bufs[4];
    char pad29c[0x2a4 - 0x29c];
    void *items[5];
    char pad2b8[0x2c0 - 0x2b8];
    nedl_slot slots[4];
    char pad2e0[0x310 - 0x2e0];
    nv_sem sem0;
    nv_sem sem1;
};

int nv_sem_reset(nv_sem *p) __asm__("FUN_080a31a0");
int nedl_reset_b(nedl *self) __asm__("FUN_0809d280");
int nv_sem_post(nv_sem *p, void *v, int t) __asm__("FUN_080a2160");

int nv_stop_all(nedl *self) __asm__("FUN_0809d420");

int nv_stop_all(nedl *self)
{
    unsigned int i;
    nv_sem_reset(&self->sem0);
    nv_sem_reset(&self->sem1);
    nedl_reset_b(self);
    for (i = 0; i < 5; i++)
        nv_sem_post(&self->sem1, &self->items[i], -1);
    for (i = 0; i < 4; i++) {
        if (self->bufs[i]) {
            self->slots[i].a = 0;
            self->slots[i].b = 0;
        }
    }
    return 0;
}
