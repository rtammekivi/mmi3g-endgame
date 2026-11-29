/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_mode {
    int key;
    int value;
};

struct smlp {
    int f00;
    int mode;
};

extern struct smlp_mode smlp_modes[] __asm__("d_0839fba0");

int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");

int smlp_SetMode(struct smlp *p, int mode)
{
    int i;
    int ret = 4;

    if (p != 0) {
        i = 0;
        while (smlp_modes[i].key != 1) {
            if (p->mode == smlp_modes[i].key) {
                p->mode = mode;
                return 0;
            }
            i++;
        }
        ret = 3;
    }
    return ret;
}
