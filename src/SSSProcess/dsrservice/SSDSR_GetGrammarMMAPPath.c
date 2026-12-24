/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08166d9c[], s_08166dd0[], s_08166e00[], s_08166e30[], s_08166e64[], s_08166e90[], s_08166ec0[], s_08166f0c[];
extern char s_08166f3c[], s_08166f80[], s_08166f84[], s_08166fb8[], s_08166ff4[], s_08166ff8[], s_08167024[];

unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fclose(void *file);
int SSDSR_GetGrammarMMAPPath(struct SSDsr *dsr, const char *dir, const char *file, char **path) __asm__("FUN_080e6b40");

static inline int IsSeparator(unsigned char c)
{
    return c == '\\' || c == '/';
}

int SSDSR_GetGrammarMMAPPath(struct SSDsr *dsr, const char *dir, const char *file, char **path)
{
    int ret = 3;
    unsigned int dirLen;
    unsigned int fileLen;
    void *fp;

    if (dsr != 0 && dsr->router != 0) {
        if (dir == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166d9c);
        } else if (file == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166dd0);
        } else if (path == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166e00);
        } else if (*path != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166e30);
        } else {
            dirLen = StarRec_PAL_strlen(dir);
            fileLen = StarRec_PAL_strlen(file);
            if (dirLen != 0 && fileLen != 0) {
                *path = internStarRec_PAL_malloc(dirLen + fileLen + 2);
                if (*path == 0) {
                    CDispatcher_SendError2Router(dsr->router, s_08166e64);
                } else if (StarRec_PAL_strcpy(*path, dir) == 0) {
                    CDispatcher_SendError2Router(dsr->router, s_08166e90);
                } else {
                    if (IsSeparator((*path)[dirLen - 1])) {
                        if (IsSeparator(file[0])) {
                            if (StarRec_PAL_strcat(*path, file + 1) == 0)
                                CDispatcher_SendError2Router(dsr->router, s_08166ec0);
                            else
                                ret = 0;
                        } else {
                            if (StarRec_PAL_strcat(*path, file) == 0)
                                CDispatcher_SendError2Router(dsr->router, s_08166f0c);
                            else
                                ret = 0;
                        }
                    } else if (IsSeparator(file[0])) {
                        if (StarRec_PAL_strcat(*path, file) == 0)
                            CDispatcher_SendError2Router(dsr->router, s_08166f3c);
                        else
                            ret = 0;
                    } else {
                        if (StarRec_PAL_strcat(*path, s_08166f80) == 0)
                            CDispatcher_SendError2Router(dsr->router, s_08166f84);
                        else if (StarRec_PAL_strcat(*path, file) == 0)
                            CDispatcher_SendError2Router(dsr->router, s_08166fb8);
                        else
                            ret = 0;
                    }
                    if (ret == 0) {
                        fp = StarRec_PAL_fopen(*path, s_08166ff4);
                        if (fp != 0) {
                            StarRec_PAL_fclose(fp);
                        } else {
                            internStarRec_PAL_free(*path);
                            *path = 0;
                            CDispatcher_SendInfo2Router(dsr->router, s_08166ff8);
                        }
                    }
                }
                if (ret != 0) {
                    if (*path != 0) {
                        internStarRec_PAL_free(*path);
                        *path = 0;
                    }
                }
            } else {
                CDispatcher_SendError2Router(dsr->router, s_08167024);
            }
        }
    }
    return ret;
}
