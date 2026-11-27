/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x25c];
    unsigned int smsFull;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");

void AC75_UrcSMGO(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816dc28");

void AC75_UrcSMGO(struct AC75 *d, char **line, int *status, int idx)
{
    unsigned int v = 0;
    unsigned int mode = 0;

    if (GPhoneParse_UInt(line, status, &v, ',') != 0)
        GPhoneParse_UInt(line, status, &v, 0);
    if (*status == 1) {
        switch (v) {
        case 0:
            mode = 1;
            break;
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        if (d->smsFull != mode) {
            d->smsFull = mode;
            AC75_SendParam(d, 19);
        }
    }
}
