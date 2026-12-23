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
extern int ident_check(int id, int *list, int n);

int check_uio_ident(int h, int x, int id)
{
    int len;
    int type;
    int *buf;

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
            switch (type) {
            case 1:
                done = 0;
                break;
            case 2:
                if (len > ident_tab[id].key * 2) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
                if (read_ni4(h, buf, len) != len) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
                if (ident_check(id, buf, len) != 0) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
                done = 1;
                break;
            }
            if (done == 0) {
                if (skip_ni4(h, len) != len) {
                    internStarRec_PAL_free(buf);
                    return -1;
                }
            }
        }
    } else {
        internStarRec_PAL_free(buf);
        return -1;
    }
    internStarRec_PAL_free(buf);
    return 0;
}
