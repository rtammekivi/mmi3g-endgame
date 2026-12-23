typedef struct UniMap {
    int w0[6];
    int (*find)(const char *file, const char *name, char **alias, char **map);
} UniMap;

typedef struct UniConv {
    char *name;
    int kind;
    unsigned short size;
    int w12;
    int w16;
    int w20;
    void *ctx;
    int (*open)(void **ctx, const char *file);
    int (*close)(void *ctx);
    int w36[5];
} UniConv;

extern unsigned int StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern char *Files_MakeFileName(const char *dir, const char *name);
extern void *memcpy(void *d, const void *s, unsigned int n);
extern int StarRecUniConv_Deinit(UniConv **h);
extern void str_ncopy(char *d, const char *s, int n);
extern void str_ncat(char *d, const char *s, int n);

int StarRecUniConv_Init2(UniConv **out, const char *name, const char *dir, unsigned short size, const UniMap *map, char *err, int errlen)
{
    int rc = 1281;
    UniConv *h;
    char *file;
    char *p;

    if (name != 0) {
        rc = 1430;
        if (out != 0) {
            h = internStarRec_PAL_calloc(1, sizeof(*h));
            if (h == 0)
                rc = 1296;
            else {
                h->ctx = 0;
                p = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
                if (p != 0) {
                    h->name = p;
                    StarRec_PAL_strcpy(p, name);
                    rc = 0;
                    h->size = size;
                    h->w16 = 0;
                    h->w12 = 0;
                    if (StarRec_PAL_strcmp(name, "ISO_8859-1:1987") == 0 ||
        StarRec_PAL_strcmp(name, "iso-ir-100") == 0 ||
        StarRec_PAL_strcmp(name, "ISO_8859-1") == 0 ||
        StarRec_PAL_strcmp(name, "ISO-8859-1") == 0 ||
        StarRec_PAL_strcmp(name, "latin1") == 0 ||
        StarRec_PAL_strcmp(name, "l1") == 0 ||
        StarRec_PAL_strcmp(name, "IBM819") == 0 ||
        StarRec_PAL_strcmp(name, "CP819") == 0 ||
        StarRec_PAL_strcmp(name, "csISOLatin1") == 0 ||
        StarRec_PAL_strcmp(name, "ISO8859-1") == 0) {
                        h->kind = 1;
                    } else if (StarRec_PAL_strcmp(name, "UTF8") == 0 ||
        StarRec_PAL_strcmp(name, "UTF-8") == 0 ||
        StarRec_PAL_strcmp(name, "utf8") == 0 ||
        StarRec_PAL_strcmp(name, "utf-8") == 0) {
                        h->kind = 0;
                    } else if (StarRec_PAL_strcmp(name, "ISO-10646-UCS-2") == 0 ||
        StarRec_PAL_strcmp(name, "csUnicode") == 0 ||
        StarRec_PAL_strcmp(name, "UCS2") == 0 ||
        StarRec_PAL_strcmp(name, "UCS-2") == 0) {
                        h->kind = 2;
                    } else if (dir != 0 && map != 0) {
                        char *alias;
                        char *found;

                        file = Files_MakeFileName(dir, "iana_extended_charsets.txt");
                        alias = 0;
                        found = 0;
                        memcpy(&h->open, map, sizeof(*map));
                        if (file == 0) {
                            rc = 1296;
                        } else {
                            rc = map->find(file, name, &alias, &found);
                            if (rc == 0) {
                                char *path = Files_MakeFileName(dir, found);

                                rc = 1296;
                                if (path != 0) {
                                    rc = h->open(&h->ctx, path);
                                    if (rc == 0) {
                                        h->kind = 3;
                                    } else if (rc == 1286) {
                                        if (errlen != 0 && err != 0) {
                                            str_ncopy(err, "can not find xml character mapping file ", errlen);
                                            str_ncat(err, path, errlen);
                                        }
                                        rc = 1432;
                                    } else if (rc != 1296) {
                                        if (errlen != 0 && err != 0) {
                                            str_ncopy(err, "internal error while loading xml character mapping file ", errlen);
                                            str_ncat(err, path, errlen);
                                        }
                                    }
                                    internStarRec_PAL_free(path);
                                }
                                internStarRec_PAL_free(alias);
                                internStarRec_PAL_free(found);
                            } else if (rc == 1286) {
                                if (errlen != 0 && err != 0) {
                                    str_ncopy(err, "can not find the iana file (", errlen);
                                    str_ncat(err, file, errlen);
                                    str_ncat(err, ")", errlen);
                                }
                                rc = 1431;
                            } else {
                                if (errlen != 0 && err != 0) {
                                    str_ncopy(err, "unknown character set ", errlen);
                                    str_ncat(err, name, errlen);
                                }
                                rc = 1429;
                            }
                            internStarRec_PAL_free(file);
                        }
                    } else {
                        if (errlen != 0 && err != 0) {
                            str_ncopy(err, "unknown character set ", errlen);
                            str_ncat(err, name, errlen);
                        }
                        rc = 1429;
                    }
                    if (rc == 0)
                        *out = h;
                    else
                        StarRecUniConv_Deinit(&h);
                } else {
                    rc = 1296;
                    internStarRec_PAL_free(h);
                }
            }
        }
    }
    return rc;
}
