/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

extern char s_08143880[];

void *internStarRec_PAL_calloc(unsigned count, unsigned size);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fseek(void *fp, int offset, int whence);
int StarRec_PAL_ftell(void *fp);
int StarRec_PAL_fread(void *ptr, int size, int count, void *fp);
int StarRec_PAL_fclose(void *fp);
int ReadConfMatrix(const char *path, void **matrix) __asm__("FUN_08070e54");

int ReadConfMatrix(const char *path, void **matrix)
{
    void *fp = 0;
    int size = 0;
    int ret = 0;
    int rc;

    if (path == 0 || matrix == 0) {
        ret = 0;
    } else {
        fp = StarRec_PAL_fopen(path, s_08143880);
        if (fp != 0) {
            if (StarRec_PAL_fseek(fp, 0, 2) == 0) {
                size = StarRec_PAL_ftell(fp);
                ret = 1;
                if (size < 0)
                    ret = 0;
            }
        }
    }
    if (ret == 1 && matrix != 0) {
        if (*matrix != 0) {
            internStarRec_PAL_free(*matrix);
            *matrix = 0;
        }
        *matrix = internStarRec_PAL_calloc(size, 1);
        if (*matrix == 0) {
            ret = 0;
        } else {
            if (size != 0)
                rc = StarRec_PAL_fseek(fp, 0, 0);
            else
                rc = StarRec_PAL_fseek(fp, 0, 0);
            if (rc != 0) {
                ret = 0;
            } else if (size != StarRec_PAL_fread(*matrix, 1, size, fp)) {
                ret = 0;
            } else {
                if (size != 0)
                    rc = StarRec_PAL_fclose(fp);
                else
                    rc = StarRec_PAL_fclose(fp);
                if (rc != 0)
                    ret = 0;
            }
        }
    }
    if (ret == 0 && matrix != 0) {
        if (*matrix != 0) {
            internStarRec_PAL_free(*matrix);
            *matrix = 0;
        }
    }
    return ret;
}
