typedef struct UDHash {
    void *f0;
    void *f4;
    void *f8;
} UDHash;

extern void internStarRec_PAL_free(void *ptr);

int UD_Hash_Deinit(UDHash *h)
{
    if (h == 0)
        return 0x501;
    internStarRec_PAL_free(h->f8);
    h->f8 = 0;
    internStarRec_PAL_free(h->f0);
    h->f0 = 0;
    internStarRec_PAL_free(h);
    return 0;
}
