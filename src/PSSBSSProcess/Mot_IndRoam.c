/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x750];
    char creg[4];
};

int FUN_081a34c0(void *t) __asm__("FUN_081a34c0");

void Mot_IndRoam(struct Mot *h, unsigned int n, int a, int v) __asm__("FUN_08190914");

void Mot_IndRoam(struct Mot *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
}
