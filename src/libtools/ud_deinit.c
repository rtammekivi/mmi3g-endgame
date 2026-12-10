typedef struct UniData {
    int w0;
    void *table;
} UniData;

extern void internStarRec_PAL_free(void *p);

int Unicode_Data_Deinit(UniData *h)
{
    if (h == 0)
        return 0x501;
    internStarRec_PAL_free(h->table);
    h->table = 0;
    internStarRec_PAL_free(h);
    return 0;
}
