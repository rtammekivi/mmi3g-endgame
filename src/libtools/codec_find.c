typedef struct CodecRec {
    const char *name;
    int (*enc)(void *, void *, int, int);
    int (*dec)(void *, void *, int, int);
} CodecRec;

extern int StarRec_PAL_strcmp(const char *a, const char *b);

CodecRec *codec_find(CodecRec **m, const char *name) __asm__("FUN_0002e394");

CodecRec *codec_find(CodecRec **m, const char *name)
{
    CodecRec *r = 0;
    int i = 0;
    int more = 1;

    if (m != 0) {
        if (name != 0) {
            do {
                const char *p = (*m)[i].name;

                if (p == 0) {
                    more = 0;
                } else if (StarRec_PAL_strcmp(name, p) == 0) {
                    more = 0;
                    r = *m + i;
                } else {
                    i++;
                }
            } while (more == 1);
        }
    }
    return r;
}
