extern void internStarRec_PAL_free(void *p);

typedef struct Rec24 {
    int w[6];
    void *p24;
} Rec24;

void free_rec24(Rec24 **h) __asm__("FUN_00025878");

void free_rec24(Rec24 **h)
{
    if (h != 0 && *h != 0) {
        internStarRec_PAL_free((*h)->p24);
        internStarRec_PAL_free(*h);
        *h = 0;
    }
}
