/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
typedef struct {
    char *str;
} dynstring_t;

int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);
int StarRec_IoFileInit(void **file, const char *name, int mode, int flags);
int StarRec_IoSeek(void *io, int off, int whence);
int StarRec_IoTell(void *io, int *pos);
int StarRec_IoRead(void *io, void *p, unsigned int n, unsigned int *got);
int StarRec_IoFileClose(void **file);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);

extern const char fmt_path[] __asm__("s_0811c000");

int GcfGdm_ReadFile(const char *dir, const char *name, char **buf, unsigned int *len) __asm__("FUN_0804db28");

int GcfGdm_ReadFile(const char *dir, const char *name, char **buf, unsigned int *len)
{
    int ret = 0;
    void *file = 0;
    int size = 0;
    unsigned int got = 0;
    dynstring_t *ds = 0;
    unsigned int n;
    unsigned int cap;
    char *p;

    if (dir == 0 || name == 0) {
        ret = 4;
    } else if (buf == 0 || len == 0) {
        ret = 4;
    } else if ((*buf != 0 && *len == 0) || (*buf == 0 && *len != 0)) {
        ret = 4;
    } else if (dynstring_init(&ds) != 0) {
        ret = 4;
    } else {
        if (dynstring_append(ds, fmt_path, dir, name) != 0 || StarRec_IoFileInit(&file, ds->str, 0, 0) != 0) {
            ret = 4;
        } else {
            if (StarRec_IoSeek(file, 0, 2) != 0 || (StarRec_IoTell(file, &size) != 0 && size >= 0)) {
                ret = 4;
            } else {
                n = size;
                cap = n;
                if (StarRec_IoSeek(file, 0, 0) != 0) {
                    ret = 4;
                } else {
                    if (n > *len) {
                        if (*buf != 0) {
                            internStarRec_PAL_free(*buf);
                            *buf = 0;
                            *len = 0;
                        }
                        p = internStarRec_PAL_malloc(n);
                    } else {
                        p = *buf;
                        cap = *len;
                    }
                    if (StarRec_IoRead(file, p, cap, &got) != 0 || n != got) {
                        ret = 4;
                    } else {
                        *buf = p;
                        *len = n;
                    }
                }
            }
            if (StarRec_IoFileClose(&file) != 0)
                ret = 4;
        }
        if (dynstring_deInit(&ds) != 0)
            ret = 4;
    }
    return ret;
}
