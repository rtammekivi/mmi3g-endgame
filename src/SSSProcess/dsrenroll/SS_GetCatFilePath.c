/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SvcCfg {
    struct SvcCfg *next;
    int f4[3];
    int type;
    union {
        const char *str;
        struct SvcCfg *child;
    } u;
};

int CDispatcher_GetSvcConfig(void *cdispatcher, const char *svc, const char *name, struct SvcCfg **cfg);
int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
void *internStarRec_PAL_malloc(unsigned int size);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);

extern char d_0813ef31[], s_0813ed18[], s_0813ed48[], s_0813ed7c[], s_0813eda8[], s_0813edd8[], s_0813ee04[],
    s_0813ee14[], s_0813ee4c[], s_0813ee7c[], s_0813eea4[], s_0813eed0[], s_0813ef00[], s_0813ef38[], s_0813ef6c[];

static inline int isSep(unsigned char c)
{
    return c == '\\' || c == '/';
}

int SS_GetCatFilePath(void *cdispatcher, const char *dirname, const char *cat_dirname, const char *cat,
                      const char *filename, char **path) __asm__("FUN_0806d3c0");

int SS_GetCatFilePath(void *cdispatcher, const char *dirname, const char *cat_dirname, const char *cat,
                      const char *filename, char **path)
{
    const char *dir = 0;
    struct SvcCfg *cfg = 0;
    unsigned int len = 0;
    int found = 0;
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (dirname == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813ed18);
        ret = 0;
    } else if (cat_dirname == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813ed48);
        ret = 0;
    } else if (cat == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813ed7c);
        ret = 0;
    } else if (filename == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813eda8);
        ret = 0;
    } else if (path == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0813edd8);
        ret = 0;
    } else {
        *path = 0;
        if (CDispatcher_GetSvcConfig(cdispatcher, s_0813ee04, cat_dirname, &cfg) != 0 || cfg == 0 || cfg->type != 5) {
            CDispatcher_SendError2Router(cdispatcher, s_0813ee14);
            ret = 0;
        } else {
            cfg = cfg->u.child;
            while (cfg != 0 && found == 0) {
                if (cfg->type == 5) {
                    struct SvcCfg *c = cfg->u.child;
                    if (c == 0) {
                        cfg = c;
                        found = 1;
                    } else if (StarRec_PAL_strcmp(c->u.str, cat) == 0) {
                        if (cfg->u.child->type == 2 && cfg->u.child->next->type == 2) {
                            cfg = cfg->u.child->next;
                            found = 1;
                        }
                    }
                } else {
                    CDispatcher_SendError2Router(cdispatcher, s_0813ee4c);
                    ret = 0;
                    found = 1;
                }
                if (found == 0 && cfg != 0)
                    cfg = cfg->next;
            }
            if (ret == 1) {
                if (cfg == 0) {
                    if (CDispatcher_GetSvcConfig(cdispatcher, s_0813ee04, dirname, &cfg) != 0 || cfg == 0 ||
                        cfg->type != 2) {
                        CDispatcher_SendError2Router(cdispatcher, s_0813ee14);
                        ret = 0;
                    }
                }
                if (ret == 1) {
                    if (cfg == 0) {
                        CDispatcher_SendError2Router(cdispatcher, s_0813ee7c);
                        ret = 0;
                    } else if ((dir = cfg->u.str) == 0) {
                        CDispatcher_SendError2Router(cdispatcher, s_0813eea4);
                        ret = 0;
                    } else {
                        *path = internStarRec_PAL_malloc(StarRec_PAL_strlen(dir) + StarRec_PAL_strlen(filename) + 2);
                        if (*path == 0) {
                            CDispatcher_SendError2Router(cdispatcher, s_0813eed0);
                            ret = 0;
                        } else if (StarRec_PAL_strcpy(*path, dir) == 0) {
                            CDispatcher_SendError2Router(cdispatcher, s_0813ef00);
                            ret = 0;
                        } else {
                            len = StarRec_PAL_strlen(dir);
                            if (len > 0) {
                                if (isSep((*path)[len - 1])) {
                                    if (isSep(filename[0])) {
                                        if (StarRec_PAL_strcat(*path, filename + 1) == 0) {
                                            CDispatcher_SendError2Router(cdispatcher, s_0813ef38);
                                            ret = 0;
                                        }
                                    } else {
                                        if (StarRec_PAL_strcat(*path, filename) == 0) {
                                            CDispatcher_SendError2Router(cdispatcher, s_0813ef38);
                                            ret = 0;
                                        }
                                    }
                                } else {
                                    if (isSep(filename[0])) {
                                        if (StarRec_PAL_strcat(*path, filename) == 0) {
                                            CDispatcher_SendError2Router(cdispatcher, s_0813ef38);
                                            ret = 0;
                                        }
                                    } else {
                                        if (StarRec_PAL_strcat(*path, d_0813ef31 + 3) == 0) {
                                            CDispatcher_SendError2Router(cdispatcher, s_0813ef38);
                                            ret = 0;
                                        } else if (StarRec_PAL_strcat(*path, filename) == 0) {
                                            CDispatcher_SendError2Router(cdispatcher, s_0813ef38);
                                            ret = 0;
                                        }
                                    }
                                }
                            } else {
                                CDispatcher_SendError2Router(cdispatcher, s_0813ef6c);
                                ret = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
