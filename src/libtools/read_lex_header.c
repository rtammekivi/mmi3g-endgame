struct ident_rec {
    int key;
    int n;
    void *data;
};

extern struct ident_rec ident_tab[] __asm__("d_0009247c") __attribute__((visibility("hidden")));
extern int ident_err __asm__("d_00081de0") __attribute__((visibility("hidden")));
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern int uio_hasExtensions(int h);
extern int ident_getExtensionType(int h, int *len);
extern int read_ni4(int h, int *buf, int n);
extern int skip_ni4(int h, int n);
extern const char s_SDF[] __asm__("s_00078d5c") __attribute__((visibility("hidden")));
extern char *StarRec_PAL_strncpy(char *d, const char *s, int n);
extern int ident_get(int id, const char *name, int *val, int *out);
extern int ident_str2key(char *s, int f);

int read_lex_header(int h, int id, int *found)
{
    char name[8];
    int val;
    int ext;
    int len;
    int type;
    int *buf;

    *found = 0;
    buf = internStarRec_PAL_calloc(ident_tab[id].key * 2, 4);
    if (buf == 0) {
        ident_err = 2;
        return -1;
    }
    if (uio_hasExtensions(h) != 0) {
        while ((type = ident_getExtensionType(h, &len)) != 0) {
            int done = 0;

            if (type < 0) {
                internStarRec_PAL_free(buf);
                return -1;
            }
            if (type == 1)
                done = 0;
            else if (type == 2) {
                if (len > ident_tab[id].key * 2) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
                if (read_ni4(h, buf, len) != len) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
                StarRec_PAL_strncpy(name, s_SDF, 5);
                if (ident_get(id, name, &val, &ext) == 0) {
                    int key = ident_str2key(name, ext);
                    int i;

                    for (i = 0; i * 2 < len; i++) {
                        if ((key & 0xffffff) == (buf[i * 2] & 0xffffff) && val == buf[i * 2 + 1])
                            *found = 1;
                    }
                }
                done = 1;
            }
            if (done == 0) {
                if (skip_ni4(h, len) != len) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
            }
        }
    }
    internStarRec_PAL_free(buf);
    return 0;
}
