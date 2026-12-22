/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815ae78[], s_0815ae88[];

int SAIPConfData_GetSSEPostCfgFile(struct SAIPConfData *conf, int no, char **path)
{
    char *buf = 0;
    int ret = 1;
    int pos = 0;
    const char *file = 0;
    int fileLen = 0;
    const char *dir = 0;
    int dirLen = 0;
    int err;
    int res;

    if (conf == 0)
        ret = 5;
    else if (path == 0)
        ret = 4;
    else {
        *path = 0;
        err = ConfigMgr_GetValueString(conf->configMgr, conf->section->str, s_0815ae78, &dir, &dirLen);
        if (err != 0) {
            if (err != 9)
                ret = 3;
        }
        err = ConfigMgr_GetValueString(conf->configMgr, conf->section->str, s_0815ae88, &file, &fileLen);
        if (err != 0) {
            if (err != 9)
                ret = 3;
        } else {
            res = SAIPConfData_GetListElem(no, &file, &fileLen);
            if (res != 1) {
                fileLen = 0;
                if (res != 3)
                    ret = res;
            }
        }
        if (ret == 1 && file != 0 && fileLen != 0) {
            buf = internStarRec_PAL_calloc(dirLen + fileLen + 2, 4);
            if (buf == 0)
                ret = 2;
            else {
                if (dir != 0) {
                    StarRec_PAL_memcpy(buf, dir, dirLen);
                    pos = dirLen;
                    buf[pos] = '/';
                    pos++;
                }
                StarRec_PAL_memcpy(buf + pos, file, fileLen);
                pos += fileLen;
                buf[pos] = 0;
                *path = buf;
            }
        }
    }
    return ret;
}

