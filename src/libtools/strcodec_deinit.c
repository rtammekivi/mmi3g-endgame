extern void internStarRec_PAL_free(void *p);

int StarRec_StrCodecMgrDeInit(void **h)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (*h == 0)
        rc = 1;
    else {
        internStarRec_PAL_free(*h);
        *h = (void *)rc;
    }
    return rc;
}
