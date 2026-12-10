typedef struct CodecRec {
    int w0;
    int (*enc)(void *, void *, int, int);
    int (*dec)(void *, void *, int, int);
} CodecRec;

extern CodecRec *codec_find(void *m, void *b) __asm__("FUN_0002e394");

int StarRec_StrCodecMgrEncode(void **m, void *b, void *c, void *d, int e, int f)
{
    int rc = 1;

    if (m != 0) {
        if (b != 0) {
            if (*m != 0) {
                CodecRec *r = codec_find(m, b);

                if (r != 0) {
                    rc = 4;
                    if (r->enc != 0)
                        rc = r->enc(c, d, e, f);
                }
            }
        }
    }
    return rc;
}

int StarRec_StrCodecMgrDecode(void **m, void *b, void *c, void *d, int e, int f)
{
    int rc = 1;

    if (m != 0) {
        if (b != 0) {
            if (*m != 0) {
                CodecRec *r = codec_find(m, b);

                if (r != 0) {
                    rc = 4;
                    if (r->enc != 0)
                        rc = r->dec(c, d, e, f);
                }
            }
        }
    }
    return rc;
}
