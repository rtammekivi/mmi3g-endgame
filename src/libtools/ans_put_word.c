typedef struct AnsW {
    unsigned char *f0;
    unsigned char *cur;
    unsigned char *f8;
    int w12[13];
    int w64;
    int fill;
} AnsW;

int ans_put_word(AnsW *h, unsigned char **buf, int *len, unsigned int v) __asm__("FUN_000352f8");

int ans_put_word(AnsW *h, unsigned char **buf, int *len, unsigned int v)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (buf == 0)
        rc = 1;
    else if (len == 0)
        rc = 1;
    else if (h->f0 == 0)
        rc = 1;
    else if (h->f8 == 0)
        rc = 1;
    else if (h->cur == 0)
        rc = 1;
    else {
        unsigned char *p = h->cur;
        int i;

        *p++ = v >> 24;
        *p++ = v >> 16;
        *p++ = v >> 8;
        *p++ = v;
        h->cur = p;
        h->fill += 4;
        if (h->fill == 1024) {
            for (i = 0; i <= 1023; i++)
                h->f8[i] = h->f0[i];
            i = 0;
            *buf = h->f8;
            *len = 1024;
            h->cur = h->f0;
            h->fill = i;
        }
    }
    return rc;
}
