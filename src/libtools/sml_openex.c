typedef struct SMLh {
    void *scf;
    int w4;
    char **arr;
    int cap;
    int w16;
    int w20;
    int w24;
    int mode;
} SMLh;

typedef struct SMLloc {
    void *scf;
    int mode;
    int a8, a12, a16, a20, a24, a28;
} SMLloc;

extern int StarRecSCF_OpenEx(void *scf, void *io);
extern int StarRecSCF_Close(void *scf);
extern int StarRec_IoModeGet(void *io, int *mode);
extern int StarRecSCF_GetHeaderInformation(void *scf, int *a, int *b, int *c, int *d, int *e, int *f);
extern int sml_f1dff0(int a, int b, int c, int d, int e) __asm__("FUN_0001dff0");
extern int StarRecSCF_RegisterKey(void *scf, const void *key);
extern int sml_conv(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern void internStarRec_PAL_free(void *p);
extern const char sml_key[] __asm__("d_0003e9d0") __attribute__((visibility("hidden")));



int StarRecSML_OpenEx(SMLh **out, void *io)
{
    int rc = 0;
    SMLh *h = 0;
    SMLloc loc;

    loc.scf = 0;
    loc.a8 = 0;
    loc.a12 = 0;
    loc.a16 = 0;
    loc.a20 = 0;
    if ((out == 0) | (io == 0)) {
        rc = 2;
        goto end;
    }
    if (StarRecSCF_OpenEx(&loc.scf, io) != 0) {
        rc = 4;
        *out = h;
        goto end;
    }
    h = (SMLh *)internStarRec_PAL_calloc(1, 32);
    if (h == 0 || StarRec_IoModeGet(io, &loc.mode) != 0)
        rc = 4;
    else if (loc.mode == 1) {
        h->mode = loc.mode;
        int st = StarRecSCF_GetHeaderInformation(loc.scf, &loc.a20, &loc.a24, &loc.a28, &loc.a8, &loc.a12, &loc.a16);
        if (st != 0)
            rc = sml_conv(st);
        else if (sml_f1dff0(loc.a24, loc.a28, loc.a12, loc.a16, loc.a20) != 0)
            rc = 6;
        else {
            h->scf = loc.scf;
            h->w16 = 0;
            h->w4 = -1;
            h->w20 = 0;
            h->w24 = 0;
            h->arr = 0;
            h->cap = 0;
            h->arr = (char **)internStarRec_PAL_malloc(20);
            if (h->arr == 0)
                rc = 7;
            else {
                h->cap = 5;
                int st = StarRecSCF_RegisterKey(h->scf, sml_key);
                if (st != 0)
                    rc = sml_conv(st);
            }
        }
    } else if (loc.mode == 4) {
        h->mode = 1;
        h->scf = loc.scf;
        h->w16 = 0;
        h->w4 = -1;
        h->w20 = 0;
        h->w24 = 0;
        h->arr = 0;
        h->cap = 0;
        h->arr = (char **)internStarRec_PAL_malloc(20);
        if (h->arr == 0)
            rc = 7;
        else
            h->cap = 5;
    } else
        rc = 4;
    if (rc != 0) {
        StarRecSCF_Close(loc.scf);
        if (h != 0) {
            if (h->arr != 0) {
                internStarRec_PAL_free(h->arr);
                h->arr = 0;
            }
            internStarRec_PAL_free(h);
            h = 0;
        }
    }
    *out = h;
end:
    return rc;
}
