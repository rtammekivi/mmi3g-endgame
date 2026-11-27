/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x18];
    unsigned int mute;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void Mds_UrcCmut(struct Mds *h, char **line, int *status) __asm__("FUN_0817b8ac");

void Mds_UrcCmut(struct Mds *h, char **line, int *status)
{
    unsigned int v;

    if (**line == '(')
        *status = 2;
    else {
        GPhoneParse_UInt(line, status, &v, 0);
        if (v > 1)
            *status = 2;
        if (*status == 1)
            h->mute = v;
    }
}
