/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct sml_inst {
    unsigned int flags;
    char pad004[0x828];
    char ctx[0x14];
    unsigned char state;
    unsigned char mode;
    char pad842[2];
    unsigned char x844;
};

extern struct sml_inst sml_inst __asm__("d_083d4550");

void *sml_Begin17(unsigned char x) __asm__("FUN_080d88a8");
void *sml_Begin17(unsigned char x)
{
    if (sml_inst.mode & 4)
        return 0;
    sml_inst.state = 17;
    sml_inst.mode = x | 4;
    return sml_inst.ctx;
}

void *sml_Begin15(unsigned char x) __asm__("FUN_080d88e0");
void *sml_Begin15(unsigned char x)
{
    if (sml_inst.mode & 4)
        return 0;
    sml_inst.state = 15;
    sml_inst.mode = x | 4;
    if (x & 2) {
        sml_inst.flags |= 0x1000;
        if (sml_inst.flags & 2)
            sml_inst.x844 = 32;
    }
    return sml_inst.ctx;
}
