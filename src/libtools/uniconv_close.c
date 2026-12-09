typedef struct UC {
    void *buf;
    int w4, w8, w12, w16, w20;
    void *obj;
    int w28;
    int (*close)(void *);
} UC;

extern void internStarRec_PAL_free(void *p);

int StarRecUniConv_Deinit(UC **h)
{
    int rc = 0x596;
    if (h != 0 && *h != 0) {
        UC *c = *h;
        if (c->obj != 0) {
            if (c->close(c->obj) != 0)
                return 0x8500;
        }
        internStarRec_PAL_free((*h)->buf);
        internStarRec_PAL_free(*h);
        *h = 0;
        rc = 0;
    }
    return rc;
}
