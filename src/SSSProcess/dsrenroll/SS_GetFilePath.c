/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SvcCfg {
    int f0[4];
    int type;
    const char *str;
};

int CDispatcher_GetSvcConfig(void *cdispatcher, const char *svc, const char *name, struct SvcCfg **cfg);
int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int size);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);

extern char d_0813ef31[], s_0813ee04[], s_0813ef9c[], s_0813efc8[], s_0813eff8[], s_0813f024[], s_0813f058[],
    s_0813f088[], s_0813f0b4[], s_0813f0e4[], s_0813f114[];

static inline int isSep(unsigned char c)
{
    return c == '\\' || c == '/';
}

int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");

int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path)
{
    struct SvcCfg *cfg = 0;
    unsigned int len = 0;
    int ret = 1;
    const char *dir = 0;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (dirname == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813ef9c);
        ret = 0;
    } else if (filename == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813efc8);
        ret = 0;
    } else if (path == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813eff8);
        ret = 0;
    } else {
        *path = 0;
        if (CDispatcher_GetSvcConfig(cdispatcher, s_0813ee04, dirname, &cfg) != 0 || cfg == 0 || cfg->type != 2) {
            CDispatcher_SendError2Router(cdispatcher, s_0813f024);
            ret = 0;
        } else if (cfg->str == 0) {
            CDispatcher_SendError2Router(cdispatcher, s_0813f058);
            ret = 0;
        } else {
            dir = cfg->str;
            len = StarRec_PAL_strlen(dir);
            *path = internStarRec_PAL_malloc(len + StarRec_PAL_strlen(filename) + 2);
            if (*path == 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0813f088);
                ret = 0;
            } else if (StarRec_PAL_strcpy(*path, dir) == 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0813f0b4);
                ret = 0;
            } else {
                if (len > 0) {
                    if (isSep((*path)[len - 1])) {
                        if (isSep(filename[0])) {
                            if (StarRec_PAL_strcat(*path, filename + 1) == 0) {
                                CDispatcher_SendError2Router(cdispatcher, s_0813f0e4);
                                ret = 0;
                            }
                        } else {
                            if (StarRec_PAL_strcat(*path, filename) == 0) {
                                CDispatcher_SendError2Router(cdispatcher, s_0813f0e4);
                                ret = 0;
                            }
                        }
                    } else {
                        if (isSep(filename[0])) {
                            if (StarRec_PAL_strcat(*path, filename) == 0) {
                                CDispatcher_SendError2Router(cdispatcher, s_0813f0e4);
                                ret = 0;
                            }
                        } else {
                            if (StarRec_PAL_strcat(*path, d_0813ef31 + 3) == 0) {
                                CDispatcher_SendError2Router(cdispatcher, s_0813f0e4);
                                ret = 0;
                            } else if (StarRec_PAL_strcat(*path, filename) == 0) {
                                CDispatcher_SendError2Router(cdispatcher, s_0813f0e4);
                                ret = 0;
                            }
                        }
                    }
                } else {
                    CDispatcher_SendError2Router(cdispatcher, s_0813f114);
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
