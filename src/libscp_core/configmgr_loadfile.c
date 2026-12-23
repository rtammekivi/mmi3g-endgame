#include "scp.h"

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    int a4;
    int a8;
    int a12;
} ConfigMgr;

int StarRec_IoFileInit(void **io, const char *name, int a, int b);
int StarRec_IoFileClose(void **io);
int dynstring_init(char ***ds);
int dynstring_reset(char **ds);
int dynstring_deInit(char ***ds);
int sConfig_CheckHeader(void *io) __asm__("FUN_0000da38");
int sDynString_ReadLines(void *io, char **ds) __asm__("FUN_0000dad4");
int sConfig_ParseLine(const char *text, char ***prefix, char ***key, char ***value) __asm__("FUN_0000db70");
int sConfig_Add(ConfigMgr *c, char ***prefix, char ***key, char ***value, void **entry) __asm__("FUN_0000e428");
int sConfig_RemoveChain(ConfigMgr *c, void *entry) __asm__("FUN_0000e980");

const char defaultConfigFile[] __attribute__((visibility("hidden"), aligned(4))) = "default.cfg";

int ConfigMgr_LoadFile(ConfigMgr *c, const char *file, const char *prefix)
{
    int ret = 0;
    int found = 0;
    char **line = NULL;
    char **sec = NULL;
    char **key = NULL;
    char **val = NULL;
    void *entry = NULL;
    void *io = NULL;
    int match = 0;
    int rc;
    unsigned char uch;

    if (c == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        if (file != NULL && *file != 0) {
            rc = StarRec_IoFileInit(&io, file, 1, 2);
        } else {
            rc = StarRec_IoFileInit(&io, defaultConfigFile, 1, 2);
        }
        if (rc != 0) {
            ret = 5;
        } else if (sConfig_CheckHeader(io) != 0) {
            ret = 6;
        } else if (dynstring_init(&line) != 0) {
            ret = 3;
        } else {
            while (ret == 0 && rc != 5) {
                rc = sDynString_ReadLines(io, line);
                switch (rc) {
                case 0:
                    if (sConfig_ParseLine(*line, &sec, &key, &val) != 0) {
                        ret = 3;
                    } else if (sec != NULL && key != NULL && val != NULL) {
                        if (prefix != NULL && *prefix != 0 &&
                            (StarRec_PAL_strcmp(prefix, *sec) == 0 || *prefix == '*')) {
                            match = 1;
                            found = 1;
                        }
                    } else if (sec == NULL && key != NULL && val != NULL) {
                        if (prefix == NULL || (uch = *prefix) == 0 || uch == '*') {
                            match = 1;
                            found = 1;
                        }
                    }
                    if (ret == 0 && match == 1) {
                        if (sConfig_Add(c, &sec, &key, &val, &entry) != 0) {
                            ret = 3;
                        } else if (c->a8 != 0 && sConfig_RemoveChain(c, entry) != 0) {
                            ret = 3;
                        }
                        if (ret == 0) {
                            c->a12 = 1;
                            match = 0;
                        }
                    }
                    if (ret == 0) {
                        if (dynstring_reset(line) != 0) {
                            ret = 3;
                        }
                        if (sec != NULL && ret == 0) {
                            if (dynstring_deInit(&sec) != 0) {
                                ret = 3;
                            }
                        }
                        if (key != NULL && ret == 0) {
                            if (dynstring_deInit(&key) != 0) {
                                ret = 3;
                            }
                        }
                        if (val != NULL && ret == 0) {
                            if (dynstring_deInit(&val) != 0) {
                                ret = 3;
                            }
                        }
                        entry = NULL;
                    }
                    break;
                case 5:
                    break;
                default:
                    ret = 6;
                    break;
                }
            }
        }
        if (ret == 0 && found != 1) {
            ret = 9;
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
        if (line != NULL) {
            if (dynstring_deInit(&line) != 0) {
                ret = 3;
            }
        }
        if (sec != NULL) {
            if (dynstring_deInit(&sec) != 0) {
                ret = 3;
            }
        }
        if (key != NULL) {
            if (dynstring_deInit(&key) != 0) {
                ret = 3;
            }
        }
        if (val != NULL) {
            if (dynstring_deInit(&val) != 0) {
                ret = 3;
            }
        }
        if (io != NULL) {
            if (StarRec_IoFileClose(&io) != 0) {
                ret = 8;
            }
        }
    }
    return ret;
}
