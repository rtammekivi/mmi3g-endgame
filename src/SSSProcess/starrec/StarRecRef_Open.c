/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_0817956c[];

int uio_open(const char *path, char *buffer, int size, int mode, int flags);
int uio_open_buffer(const char *path, const char *data, char *buffer, int size, int mode, int flags);
int check_uio_ident(int fd, const char *path, const char *mode);
void closefile(int fd, const char *path, const char *mode, int flags);
int StarRecFile_Open(int fd, struct StarRecHeader *header) __asm__("FUN_080ffda0");
int StarRecFile_Skip(int fd) __asm__("FUN_08100468");
int StarRecRef_Open(const char *name, const char *path, const char *mode, int *fd, struct StarRecRef **refs,
    int *index, int *created) __asm__("FUN_080fe304");

int StarRecRef_Open(const char *name, const char *path, const char *mode, int *fd, struct StarRecRef **refs,
    int *index, int *created)
{
    char buffer[68];
    struct StarRecHeader header;
    char *text = 0;
    int err;
    int ret;
    int i;

    if (name == 0)
        *fd = uio_open(path, buffer, 64, 1, 4);
    else
        *fd = uio_open_buffer(path, name, buffer, 64, 1, 4);
    if (*fd == -1)
        return 1;
    if (check_uio_ident(*fd, path, mode) != 0) {
        closefile(*fd, path, s_0817956c, 0);
        return 5;
    }
    err = StarRecFile_Open(*fd, &header);
    if (err != 0) {
        if (err == 6)
            ret = 4;
        else if (err == 7)
            ret = 7;
        else
            ret = 2;
        closefile(*fd, path, s_0817956c, 0);
        return ret;
    }
    if (header.f8 != 0 || header.f16 != 1 || header.f20 != 1) {
        closefile(*fd, path, s_0817956c, 0);
        return 2;
    }
    if (StarRec_PAL_strcmp(header.name, "DSR_HEADER") == 0) {
        if (header.type != 9) {
            closefile(*fd, path, s_0817956c, 0);
            return 2;
        }
        text = internStarRec_PAL_calloc(header.count, 1);
        if (text == 0) {
            StarRecFile_Skip(*fd);
            closefile(*fd, path, s_0817956c, 0);
            return 4;
        }
        if (StarRecFile_ReadText(*fd, text) != 0) {
            closefile(*fd, path, s_0817956c, 0);
            internStarRec_PAL_free(text);
            return 2;
        }
    } else if (StarRecFile_Skip(*fd) != 0) {
        closefile(*fd, path, s_0817956c, 0);
        return 2;
    }
    *index = -1;
    *created = 1;
    for (i = 0; i < 64; i++) {
        if (refs[i] != 0 && text != 0 && refs[i]->name != 0 && refs[i]->data != 0
            && StarRec_PAL_strcmp(refs[i]->name, path) == 0 && StarRec_PAL_strcmp(refs[i]->data, text) == 0) {
            *index = i;
            *created = 0;
            internStarRec_PAL_free(text);
            text = 0;
            closefile(*fd, path, s_0817956c, 0);
            break;
        }
    }
    if (*created != 0) {
        *index = -1;
        for (i = 0; i < 64; i++) {
            if (refs[i] == 0) {
                *index = i;
                break;
            }
        }
        if (*index == -1) {
            closefile(*fd, path, s_0817956c, 0);
            internStarRec_PAL_free(text);
            return 2;
        }
        refs[*index] = internStarRec_PAL_calloc(sizeof(struct StarRecRef), 1);
        if (refs[*index] == 0) {
            closefile(*fd, path, s_0817956c, 0);
            internStarRec_PAL_free(text);
            return 4;
        }
        refs[*index]->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(path) + 1, 1);
        if (refs[*index]->name == 0) {
            internStarRec_PAL_free(refs[*index]);
            refs[*index] = 0;
            closefile(*fd, path, s_0817956c, 0);
            internStarRec_PAL_free(text);
            return 4;
        }
        StarRec_PAL_strcpy(refs[*index]->name, path);
        refs[*index]->data = text;
        refs[*index]->refs = 0;
    }
    return 0;
}
