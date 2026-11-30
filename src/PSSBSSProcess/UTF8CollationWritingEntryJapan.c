/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_printf(const char *fmt, ...) __asm__("FUN_080471c8");
int Collation_JapanUtf8ToUcs4(const char *src, unsigned int len, unsigned int *dst, unsigned int *count,
                              unsigned int max) __asm__("FUN_080aaf8c");
int Collation_JapanClassify(unsigned int c, unsigned int *out) __asm__("FUN_080ab3cc");

extern const char msg_invalid2[] __asm__("s_082c7ae4");

int UTF8CollationWritingEntryJapan(void *pArg, int nKey1, const void *pKey1, int nKey2, const void *pKey2)
    __asm__("FUN_080ab428");

int UTF8CollationWritingEntryJapan(void *pArg, int nKey1, const void *pKey1, int nKey2, const void *pKey2)
{
    int ret = 0;
    unsigned int ucs1[64];
    unsigned int ucs2[64];
    unsigned int n1;
    unsigned int n2;
    unsigned int m1;
    unsigned int m2;
    unsigned int i;
    unsigned int min;
    int done;
    unsigned int t1;
    unsigned int t2;

    if (pKey1 == 0)
        ret = -1;
    else if (nKey1 < 0)
        ret = -1;
    else if (pKey2 == 0)
        ret = 1;
    else if (nKey2 < 0)
        ret = 1;
    else {
        n1 = 0;
        n2 = 0;
        m1 = 0;
        m2 = 0;
        done = 0;
        Collation_JapanUtf8ToUcs4(pKey1, nKey1, ucs1, &n1, 64);
        if (Collation_JapanUtf8ToUcs4(pKey2, nKey2, ucs2, &n2, 64) != 1)
            StarRec_PAL_printf(msg_invalid2, pKey2);
        if (n1 > n2)
            min = n2;
        else
            min = n1;
        for (i = 0; (min > i) & !done; i++) {
            t1 = Collation_JapanClassify(ucs1[i], &m1);
            t2 = Collation_JapanClassify(ucs2[i], &m2);
            if (t1 == 4) {
                if (t2 == 4) {
                    if (m1 > m2) {
                        ret = 1;
                        done = 1;
                    } else if (m1 < m2) {
                        ret = -1;
                        done = 1;
                    }
                } else {
                    ret = -1;
                    done = 1;
                }
            } else if (t1 == 5) {
                if (t2 == 4) {
                    ret = 1;
                    done = 1;
                } else if (t2 == 5) {
                    if (m1 > m2) {
                        ret = 1;
                        done = 1;
                    } else if (m1 < m2) {
                        ret = -1;
                        done = 1;
                    }
                } else {
                    ret = -1;
                    done = 1;
                }
            } else if (t1 == 0) {
                if (t2 == 4 || t2 == 5) {
                    ret = 1;
                    done = 1;
                } else if (t2 == 0) {
                    if (m1 > m2) {
                        ret = 1;
                        done = 1;
                    } else if (m1 < m2) {
                        ret = -1;
                        done = 1;
                    }
                } else {
                    ret = -1;
                    done = 1;
                }
            } else if (t1 == 6) {
                if (t2 == 6) {
                    if (m1 > m2) {
                        ret = 1;
                        done = 1;
                    } else if (m1 < m2) {
                        ret = -1;
                        done = 1;
                    }
                } else {
                    ret = 1;
                    done = 1;
                }
            }
        }
        if (ret == 0) {
            if (n1 > n2)
                ret = 1;
            else if (n1 < n2)
                ret = -1;
        }
    }
    return ret;
}
