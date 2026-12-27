/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081652e4[], s_081652f4[], s_081652f8[];

char *Files_MakeFileName(const char *dir, const char *name);
int StarRec_PAL_MapFile(void **map, const char *path, int mode, int flags, void **data, int *size);
int StarRec_PAL_open(const char *path, int flags);
int StarRec_PAL_seek(int fd, int off, int whence);
int StarRec_PAL_tell(int fd);
int StarRec_PAL_read(int fd, void *buf, int size);
int StarRec_PAL_close(int fd);
int strtoi(const char *text, int len, int *value);
int StarRec_LL_addFirst(void *list, void *elem);
int StarRec_PAL_SemaInit(void **sema, int value);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int priority);
int StarRec_PAL_ThreadCreate(void *thread, void *entry, void *arg);
int SVOX_LoadLingware(void *pool, const char *dir, const char *name, void **lingware);
int Svox_LoadLingware(struct Player *player, const char *file, const char *dir, unsigned mode, struct PlayItem **out)
    __asm__("FUN_080e1b48");

static inline int loadLingware(struct Player *player, const char *dir, const char *file, unsigned mode, void **lingware,
    void **map, void **data, int *size, char *text)
{
    int ret = 0;

    if (player == 0 || dir == 0 || file == 0 || lingware == 0) {
        ret = 1;
    } else {
        switch (mode) {
        case 0:
            if (SVOX_LoadLingware(player->pool, dir, file, lingware) != 0)
                ret = 9;
            break;
        case 1: {
            char *path = 0;

            if (map == 0 || data == 0) {
                ret = 1;
            } else {
                *map = 0;
                *data = 0;
                path = Files_MakeFileName(dir, file);
                if (path == 0) {
                    ret = 1;
                } else if (StarRec_PAL_MapFile(map, path, 2, 0, data, size) != 0) {
                    ret = 1;
                } else {
                    StarRec_PAL_sprintf(text, s_081652e4, *data);
                    if (SVOX_LoadLingware(player->pool, dir, text, lingware) != 0) {
                        ret = 9;
                        if (StarRec_PAL_UnmapFile(map, data) != 0)
                            ret = 1;
                        *map = 0;
                        *data = 0;
                    }
                }
                if (path != 0)
                    internStarRec_PAL_free(path);
            }
            break;
        }
        case 2: {
            int n = 0;
            int value = 0;

            n = StarRec_PAL_strlen(file);
            if (strtoi(file, n, &value) != 1) {
                ret = 1;
            } else {
                StarRec_PAL_sprintf(text, s_081652e4, value);
                if (SVOX_LoadLingware(player->pool, dir, text, lingware) != 0)
                    ret = 9;
            }
            break;
        }
        case 3: {
            void *stream = 0;
            char *path;
            int size;

            if (data == 0) {
                ret = 1;
            } else {
                path = Files_MakeFileName(dir, file);
                if (path == 0) {
                    ret = 1;
                } else if ((stream = StarRec_PAL_fopen(path, s_081652f4)) == 0) {
                    ret = 1;
                } else if (StarRec_PAL_fseek(stream, 0, 2) != 0) {
                    ret = 1;
                } else if ((size = StarRec_PAL_ftell(stream)) == 0) {
                    ret = 1;
                } else {
                    *data = internStarRec_PAL_calloc(size, 1);
                    if (*data == 0) {
                        ret = 11;
                    } else if (StarRec_PAL_fseek(stream, 0, 0) != 0) {
                        ret = 1;
                    } else if (size != StarRec_PAL_fread(*data, 1, size, stream)) {
                        ret = 1;
                    } else {
                        StarRec_PAL_sprintf(text, s_081652e4, *data);
                        if (SVOX_LoadLingware(player->pool, dir, text, lingware) != 0)
                            ret = 9;
                    }
                }
                if (path != 0)
                    internStarRec_PAL_free(path);
                if (stream != 0 && StarRec_PAL_fclose(stream) != 0)
                    ret = 1;
            }
            break;
        }
        case 4: {
            int fd = 0;
            char *path;
            int size;

            if (data == 0) {
                ret = 1;
            } else {
                path = Files_MakeFileName(dir, file);
                if (path == 0) {
                    ret = 1;
                } else if ((fd = StarRec_PAL_open(path, 0)) <= 0) {
                    ret = 1;
                } else if (StarRec_PAL_seek(fd, 0, 2) < 0) {
                    ret = 1;
                } else if ((size = StarRec_PAL_tell(fd)) == -1) {
                    ret = 1;
                } else {
                    *data = internStarRec_PAL_calloc(size, 1);
                    if (*data == 0) {
                        ret = 11;
                    } else if (StarRec_PAL_seek(fd, 0, 0) != 0) {
                        ret = 1;
                    } else if (size != StarRec_PAL_read(fd, *data, size)) {
                        ret = 1;
                    } else {
                        StarRec_PAL_sprintf(text, s_081652e4, *data);
                        if (SVOX_LoadLingware(player->pool, dir, text, lingware) != 0)
                            ret = 9;
                    }
                }
                if (path != 0)
                    internStarRec_PAL_free(path);
                if (fd != 0 && StarRec_PAL_close(fd) != 0)
                    ret = 1;
            }
            break;
        }
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}

static inline int removeItem(void *list, struct PlayItem **item, void *pool)
{
    int ret = 0;
    struct PlayItem *cur = 0;
    int count = 0;
    int found = 0;
    int err;

    if (list == 0 || item == 0 || *item == 0 || pool == 0) {
        ret = 1;
    } else if (StarRec_LL_size(list, &count) != 0) {
        ret = 1;
    } else if (count != 0) {
        if (StarRec_LL_getFirst(list, &cur) != 0)
            ret = 1;
        while (found == 0 && (cur != 0) & !ret) {
            if (*item == cur) {
                found = 1;
                if (Player_FreeItem(pool, item) != 0)
                    ret = 1;
            } else {
                err = StarRec_LL_getNext(list, &cur);
                if (err != 0) {
                    if (err == 3)
                        cur = 0;
                    else
                        ret = 1;
                }
            }
        }
    }
    return ret;
}

static inline int addItem(void *list, void *lingware, const char *file, const char *dir, void *pool, void *map, void *data,
    int size, struct PlayItem **out)
{
    int ret = 0;
    struct PlayItem *item = 0;

    if (list == 0 || lingware == 0 || out == 0 || file == 0 || dir == 0 || pool == 0) {
        ret = 1;
    } else {
        item = internStarRec_PAL_calloc(1, sizeof(*item));
        if (item == 0) {
            ret = 11;
        } else if (StarRec_PAL_strncpy((char *)item + 528, dir, 511) == 0) {
            ret = 1;
        } else if (StarRec_PAL_strncpy(item->file, file, 511) == 0) {
            ret = 1;
        } else {
            item->f0 = (int)lingware;
            item->refs = 0;
            item->data = data;
            item->map = map;
            item->f12 = size;
            if (StarRec_LL_addFirst(list, item) != 0)
                ret = 1;
            else
                *out = item;
            if (map != 0 && ret == 0) {
                if (StarRec_PAL_SemaInit(&item->sema, 0) != 0) {
                    ret = 1;
                } else if (StarRec_PAL_ThreadInit(&item->thread, s_081652f8, 3) != 0) {
                    ret = 1;
                } else {
                    item->state = 2;
                    if (StarRec_PAL_ThreadCreate(item->thread, SttsWave_SkipToEnd, item) != 0) {
                        ret = 1;
                        item->state = 0;
                    }
                }
            }
        }
    }
    if (ret != 0 && item != 0)
        removeItem(list, &item, pool);
    return ret;
}

int Svox_LoadLingware(struct Player *player, const char *file, const char *dir, unsigned mode, struct PlayItem **out)
{
    char text[200];
    int ret = 0;
    void *lingware = 0;
    void *map = 0;
    char *data = 0;
    int size = 0;

    if (file == 0 || dir == 0 || player == 0 || out == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(player->mutex) != 0) {
        ret = 1;
    } else {
        *out = 0;
        if (Player_Find(player->list, file, dir, out) != 0) {
            ret = 1;
        } else {
            if (*out == 0) {
                ret = loadLingware(player, dir, file, mode, &lingware, &map, (void **)&data, &size, text);
                if (ret == 0 && addItem(player->list, lingware, file, dir, player->pool, map, data, size, out) != 0) {
                    ret = 1;
                    *out = 0;
                }
            } else {
                struct Player *p = player;
                struct PlayItem *item = *out;
                int ret2 = 0;
                int value;
                int n;

                if (player == 0) {
                    ret2 = 1;
                } else if (player->pool == 0 || item->voice == 0) {
                    ret2 = 1;
                } else if (item == 0) {
                    ret2 = 1;
                } else {
                    switch (mode) {
                    case 0:
                        if (SVOX_LoadLingware(p->pool, item->voice, item->file, (void **)&item->f0) != 0)
                            ret2 = 9;
                        break;
                    case 2:
                        n = 0;
                        value = 0;
                        if (item->file == 0 || (n = strtoi(item->file, StarRec_PAL_strlen(item->file), &value)) != 1) {
                            ret2 = 1;
                        } else {
                            StarRec_PAL_sprintf(text, s_081652e4, value);
                            if (SVOX_LoadLingware(p->pool, item->voice, text, (void **)&item->f0) != 0)
                                ret2 = 9;
                        }
                        break;
                    case 1:
                    case 3:
                    case 4:
                        if (item->data == 0) {
                            ret2 = 1;
                        } else {
                            StarRec_PAL_sprintf(text, s_081652e4, item->data);
                            if (SVOX_LoadLingware(p->pool, item->voice, text, (void **)&item->f0) != 0)
                                ret2 = 9;
                        }
                        break;
                    default:
                        ret2 = 1;
                        break;
                    }
                }
                ret = ret2;
            }
        }
        if (ret == 0 && *out != 0)
            (*out)->refs++;
        if (StarRec_PAL_MutexSignal(player->mutex) != 0)
            ret = 1;
    }
    return ret;
}
