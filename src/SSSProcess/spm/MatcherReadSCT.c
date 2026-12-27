/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
void *internStarRec_PAL_malloc(unsigned size);
int dynstring_reset(char **str);
int dynstring_append(char **str, const char *fmt, ...);
int StarRec_IoFileCRCInit(void **file, const char *path, int mode, int flags);
int StarRec_IoFileClose(void **file);
int StarRecSCF_OpenEx(void **scf, void *file, int mode, int flags);
int StarRecSCF_CheckNextLine(void *scf);
int StarRecSCF_GetColumnDataByName(void *scf, const char *column, const char **str, int *type);
int StarRecSCF_Close(void *scf);
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
int SPMSCLBuffCheckElem(struct SPMMatcher *matcher, const char *name) __asm__("FUN_0807933c");
int MatcherReadSCT(struct SPMMatcher *matcher, const char *sct, const char *name, int temporary) __asm__("FUN_080793c4");

int MatcherReadSCT(struct SPMMatcher *matcher, const char *sct, const char *name, int temporary)
{
    int ret = 1;
    const char *str = 0;
    struct SPMNameNode *node = 0;
    char *path = 0;
    void *file;
    void *scf;
    int type;
    int err;
    int res;
    struct SPMNameNode *p;
    struct SPMMultiListConfig *next;

    if (matcher == 0 || sct == 0 || name == 0) {
        ret = 0;
    } else if (SPMSCLBuffCheckElem(matcher, name) == 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else {
        next = matcher->config;
        if ((matcher->config = internStarRec_PAL_malloc(16)) == 0) {
            matcher->config = next;
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else {
            matcher->config->first = 0;
            matcher->config->name = 0;
            matcher->config->next = next;
        }
    }
    if (matcher != 0 && ret == 1) {
        if (SPMCheckSCL(matcher->cdispatcher, sct, &path) != 1) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else if ((matcher->config->name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1)) == 0) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else if (StarRec_PAL_strcpy(matcher->config->name, name) == 0) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else {
            matcher->config->temporary = temporary;
            if ((err = StarRec_IoFileCRCInit(&file, path, 1, 2)) != 0) {
                if (dynstring_reset(matcher->text) == 0) {
                    if (dynstring_append(matcher->text, "OpenSCTFile(): StarRec_IoFileCRCInit(%s) failed.\n", path) == 0)
                        CDispatcher_SendError2Router(matcher->cdispatcher, *matcher->text);
                }
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if ((res = StarRecSCF_OpenEx(&scf, file, 0, 1)) != 0) {
                CDispatcher_SendError2Router(matcher->cdispatcher, "MatcherReadSCT(): StarRecSCF_OpenEx() failed.");
                StarRec_IoFileClose(&file);
                file = 0;
                scf = 0;
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else {
                node = matcher->config->first;
                while (res = StarRecSCF_CheckNextLine(scf), res != 1) {
                    if (res != 0) {
                        CDispatcher_SendError2Router(matcher->cdispatcher, "MatcherReadSCT(): StarRecSCF_CheckNextLine() failed.");
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else {
                        type = 0;
                        if ((res = StarRecSCF_GetColumnDataByName(scf, "SCL", &str, &type)) != 0) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else {
                            if (node == 0) {
                                if ((node = internStarRec_PAL_malloc(16)) == 0) {
                                    matcher->state = 4;
                                    matcher->error = 6;
                                    ret = 0;
                                } else {
                                    node->name = 0;
                                    matcher->config->first = node;
                                    node->next = 0;
                                }
                            } else {
                                if ((node->next = p = internStarRec_PAL_malloc(16)) == 0) {
                                    matcher->state = 4;
                                    matcher->error = 6;
                                    ret = 0;
                                } else {
                                    p->next = 0;
                                    node = p;
                                    node->next = 0;
                                }
                            }
                            if (node != 0)
                                node->name = str;
                        }
                    }
                }
                if ((res = StarRecSCF_Close(scf)) != 0) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
                if (StarRec_IoFileClose(&file) != 0) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
            }
        }
        internStarRec_PAL_free(path);
        path = 0;
    }
    return ret;
}
