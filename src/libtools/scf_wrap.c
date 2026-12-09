typedef struct SCF {
    int w[24];
    void *p96;
} SCF;

extern int scf_free_p96(void *p) __asm__("FUN_00017184");

int scf_wrap(SCF *h) __asm__("FUN_00012be8");

int scf_wrap(SCF *h)
{
    return scf_free_p96(h->p96);
}
