typedef struct SRCG {
    int w0[7];
    int f28, f32;
} SRCG;

int src_get_f(SRCG *h, int sel, int *out) __asm__("FUN_00025358");

int src_get_f(SRCG *h, int sel, int *out)
{
    int rc = 0x38003;

    if ((unsigned int)(sel - 1) <= 1) {
        rc = 0x38001;
        if (h != 0) {
            if (sel == 1)
                *out = h->f28;
            else
                *out = h->f32;
            rc = 0;
        }
    }
    return rc;
}
