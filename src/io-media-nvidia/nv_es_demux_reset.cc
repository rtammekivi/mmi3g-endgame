/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvEsDmx {
    char info[88];
    char *name;
    int arg;
    void *obj60;
    void *obj64;
    char single;
    int x6c;
    int need_hdr;
    int need_audio;
    int seeked;
    int x7c;
    int x80;
    int mode;
    unsigned char *hdr;
    unsigned hdr_len;
    void *obj[2];
    int x98[2];
    float rate[2];
    int type[2];
    long long xb0[2];
    int eos[2];
    int xc8[2];
    long long pos[2];
    long long xe0[2];
};

void nv_es_reset(NvEsDmx *d) __asm__("FUN_08121260");
void nv_es_reset(NvEsDmx *d)
{
    for (int i = 0; i < 2; i++) {
        d->obj[i] = 0;
        d->x98[i] = 0;
        d->rate[i] = 0.0f;
        d->type[i] = 5;
        d->xb0[i] = 0;
        d->eos[i] = 0;
        d->xc8[i] = 0;
        d->pos[i] = 0;
        d->xe0[i] = 0;
    }
}
