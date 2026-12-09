typedef struct SRCQ {
    int f0, f4, f8;
    void *q12;
    void *p16, *p20, *p24;
} SRCQ;

typedef struct SRC {
    int w0[12];
    void *p48;
    int w52;
    void *p56;
    int f60;
    SRCQ q;
} SRC;

extern void internStarRec_PAL_free(void *p);
extern void q_free24(void *p) __asm__("FUN_00025b58");
extern void q_free16(void *p) __asm__("FUN_000253d4");
extern int q_delete(void **p);
extern void src_free(SRC **ph) __asm__("FUN_00024148");
static int src_close(SRC **ph) __asm__("FUN_000241dc");

void src_free(SRC **ph)
{
    if ((*ph)->q.p16 != 0) {
        if ((*ph)->q.p24 != 0)
            q_free24(&(*ph)->q.p24);
        q_free16(&(*ph)->q.p16);
    }
    if ((*ph)->q.q12 != 0)
        q_delete(&(*ph)->q.q12);
    if ((*ph)->p56 != 0)
        internStarRec_PAL_free((*ph)->p56);
    if ((*ph)->p48 != 0)
        internStarRec_PAL_free((*ph)->p48);
    internStarRec_PAL_free(*ph);
    *ph = 0;
}

static int src_close(SRC **ph)
{
    int rc = 0x10003;
    if (ph != 0) {
        rc = 0x18002;
        if (*ph != 0) {
            src_free(ph);
            rc = 0;
        }
    }
    return rc;
}

int StarRec_SRC_Write_close(SRC **ph)
{
    return src_close(ph);
}

int StarRec_SRC_Read_close(SRC **ph)
{
    return src_close(ph);
}
