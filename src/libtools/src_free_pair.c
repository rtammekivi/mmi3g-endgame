typedef struct SrcInner {
    char w[64];
    void *extra;
} SrcInner;

extern void internStarRec_PAL_free(void *p);

void src_free_inner(SrcInner **h) __asm__("FUN_00025390");
int src_free_checked(SrcInner **h) __asm__("FUN_000253d4");

void src_free_inner(SrcInner **h)
{
    SrcInner *s = *h;

    if (s->extra != 0)
        internStarRec_PAL_free(s->extra);
    internStarRec_PAL_free(*h);
    *h = 0;
}

int src_free_checked(SrcInner **h)
{
    if (h == 0)
        return 0x30003;
    if (*h == 0)
        return 0x38001;
    src_free_inner(h);
    return 0;
}
