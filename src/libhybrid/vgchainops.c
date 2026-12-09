extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");
extern const char vgiTable[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern void vgiFreeObj(void *p) __attribute__((visibility("hidden")));
extern void vgiFn1(void) __asm__("FUN_00043cec") __attribute__((visibility("hidden")));
extern void vgiFn2(void) __asm__("FUN_00044100") __attribute__((visibility("hidden")));
extern void vgiFn3(void) __asm__("FUN_000448d0") __attribute__((visibility("hidden")));
extern void vgiFn4(void) __asm__("FUN_0004499c") __attribute__((visibility("hidden")));
extern void vgiFn5(void) __asm__("FUN_00044b70") __attribute__((visibility("hidden")));

typedef struct VGIOps {
    const void *table;
    int unk04[5];
    void (*fn[6])(void);
} VGIOps;

VGIOps *vgiChainOpsCreate(void)
{
    VGIOps *r;
    VGIOps *p = vgiAllocTagged(0xdefa110cu, 48);
    if (p == 0) {
        r = 0;
    } else {
        int i;
        p->table = vgiTable;
        for (i = 0; i <= 4; i++)
            p->unk04[i] = 0;
        p->fn[0] = (void (*)(void))vgiFreeObj;
        p->fn[1] = vgiFn1;
        p->fn[2] = vgiFn2;
        p->fn[3] = vgiFn3;
        p->fn[4] = vgiFn4;
        p->fn[5] = vgiFn5;
        r = p;
    }
    return r;
}
