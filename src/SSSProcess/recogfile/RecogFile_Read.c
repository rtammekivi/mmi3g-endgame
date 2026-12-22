/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogfile.h"

int RecogFile_Read(struct RecogFile *file, unsigned int *size, char **data)
{
    int ok = 1;
    int end = 1;
    int count = 0;
    int width = 0;
    int type = 1;

    if (file == 0 || data == 0) {
        ok = 0;
    } else if (size == 0) {
        ok = 0;
    } else {
        if (file->writing != 0) {
            ok = 0;
        } else if (StarRec_BStrEndOfBlock(file->bs, &end) != 0) {
            ok = 0;
        } else if (end == 1) {
            if (file->bs != 0)
                ok = StarRec_BStrClose(&file->bs) == 0;
            if (file->io != 0) {
                if (StarRec_IoFileClose(&file->io) != 0)
                    ok = 0;
            }
            file->index++;
            if (file->index >= file->count) {
                ok = 0;
            } else {
                if (RecogFile_OpenPart(file, file->names[file->index]) != 1)
                    ok = 0;
            }
        }
        if (ok == 1 && file->buf != 0) {
            if (StarRec_BStrGetIntArrayInfo(file->bs, &count, &width, &type) != 0) {
                ok = 0;
            } else {
                *size = count * width;
                if (*size > 64) {
                    ok = 0;
                } else if (StarRec_BStrReadInt8Array(file->bs, file->buf) != 0) {
                    ok = 0;
                } else {
                    if (file->buf[1] == 4 && file->index != 0)
                        file->buf[1] = 3;
                    if (file->buf[1] == 2 && file->index + 1 < file->count)
                        file->buf[1] = 3;
                    *data = file->buf;
                }
            }
        }
    }
    return ok;
}
