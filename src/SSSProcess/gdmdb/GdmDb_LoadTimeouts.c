/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int SSSConfigMgr_Request(const char *path, void **c);
int SSSConfigMgr_Free(void **c);
int ConfigMgr_GetKeyElem(void *c, const char *section, int index, const char **key, unsigned int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *internStarRec_PAL_realloc(void *p, unsigned int size);
void internStarRec_PAL_free(void *p);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int GdmDb_FindCall(struct GdmDb *db, const char *name) __asm__("FUN_080533a4");

int GdmDb_LoadTimeouts(struct GdmDb *db, const char *path, int timeout) __asm__("FUN_08053400");

extern char s_0811c420[];

int GdmDb_LoadTimeouts(struct GdmDb *db, const char *path, int timeout)
{
    void *cfg = 0;
    int r = 0;
    const char *key = 0;
    unsigned int len = 0;
    int value = 0;
    unsigned int size;
    int done = 0;
    int ret = 0;
    char *buf;
    char *p;
    int i;
    int id;

    if (db == 0 || path == 0) {
        ret = 2;
    } else if (db->calls == 0) {
        ret = 18;
    } else {
        for (i = 0; i < db->n_calls; i++) {
            if (db->calls[i] != 0) {
                if (timeout > 0)
                    db->calls[i]->timeout = timeout;
                else
                    (*db->calls)->timeout = -1;
            }
        }
        if (timeout >= 0) {
            if (SSSConfigMgr_Request(path, &cfg) != 0) {
                ret = 17;
            } else {
                size = 50;
                buf = internStarRec_PAL_calloc(1, size);
                if (buf != 0) {
                    i = 0;
                    while (done != 1) {
                        r = ConfigMgr_GetKeyElem(cfg, s_0811c420, i, &key, &len);
                        if (r == 0) {
                            if (len + 1 > size) {
                                size = (len + 1) / 5 * 5 + 5;
                                p = internStarRec_PAL_realloc(buf, size);
                                if (p != 0) {
                                    buf = p;
                                } else {
                                    internStarRec_PAL_free(buf);
                                    buf = 0;
                                }
                            }
                            if (buf != 0) {
                                StarRec_PAL_strncpy(buf, key, len);
                                buf[len] = 0;
                                if (ConfigMgr_GetValueIntegerElem(cfg, s_0811c420, buf, 0, &value) == 0) {
                                    id = GdmDb_FindCall(db, buf);
                                    if (id >= 0) {
                                        if (value > 0)
                                            db->calls[id]->timeout = value;
                                        else if (value < 0)
                                            db->calls[id]->timeout = -1;
                                        else if (timeout > 0)
                                            db->calls[id]->timeout = timeout;
                                        else
                                            db->calls[id]->timeout = -1;
                                    }
                                } else {
                                    done = 1;
                                    ret = 17;
                                }
                                i++;
                            } else {
                                ret = 1;
                                done = 1;
                            }
                        } else if (r == 9) {
                            done = 1;
                        } else {
                            done = 1;
                            ret = 17;
                        }
                    }
                    internStarRec_PAL_free(buf);
                }
                if (SSSConfigMgr_Free(&cfg) != 0)
                    ret = 17;
            }
        }
    }
    return ret;
}
