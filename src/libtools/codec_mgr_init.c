typedef struct StrCodec {
    const char *name;
    void *enc;
    void *dec;
} StrCodec;

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern int StarRec_StrCodecMgrDeInit(StrCodec ***h);

int StarRec_StrCodecMgrInit(StrCodec ***h, StrCodec *recs)
{
    int rc = 0;
    unsigned int n = 0;
    int more = 1;
    StrCodec **m;
    if (h == 0)
        rc = 1;
    else if (*h != 0)
        rc = 1;
    else if (recs == 0)
        rc = 1;
    else {
        m = internStarRec_PAL_malloc(4);
        if (m == 0)
            rc = 4;
        else {
            *m = 0;
            do {
                if (recs[n].name != 0) {
                    if (recs[n].enc != 0 && recs[n].dec != 0) {
                        unsigned int i;
                        for (i = 0; i < n; i++) {
                            if (StarRec_PAL_strcmp(recs[n].name, recs[i].name) == 0) {
                                more = 0;
                                rc = 1;
                            }
                        }
                        n++;
                    } else {
                        more = 0;
                        rc = 1;
                    }
                } else
                    more = 0;
            } while (more == 1);
            if (rc == 0)
                *m = recs;
        }
        *h = m;
        if (rc != 0)
            StarRec_StrCodecMgrDeInit(h);
    }
    return rc;
}
