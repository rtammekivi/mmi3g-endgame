/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "result.h"

extern char s_081498dc[], s_081498e4[], s_081498f0[], s_08149900[], s_08149904[], s_08149908[];

int StarRec_IoFileCRCInit(void **file, const char *name, int mode, int flags);
int StarRec_IoFileClose(void **file);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_remove(const char *name);
int StarRecSML_Open(void **sml, void *file, int flags);
int StarRecSML_Close(void *sml);
int StarRecSML_SetHeaderInformation(void *sml, const char *encoding, const char *language, const char *region);
int StarRecSML_Set11HeaderInformation(void *sml, const char *encoding, const char *language, const char *region);
int StarRecSML_SetSeparator(void *sml, unsigned char separator);
int StarRecSML_SetColumnDefinition(void *sml, unsigned index, const char *name, int type);
int StarRecSML_SetColumnDataByIndex(void *sml, unsigned index, const char *data);
int StarRecSML_WriteDataLine(void *sml);
int SPMMatch_JoinStrings(const char **strings, unsigned count, char **str, unsigned *size, unsigned *length)
    __asm__("FUN_080796b4");
int SPMMatch_TraceSMLSize(struct SPMMatcher *matcher, void *file, const char *name) __asm__("FUN_0807c904");
int SPMResult_GetHeader(struct SPMResult *result, char **list, char **name, char **language, char *separator)
    __asm__("FUN_08082534");
int SPMResult_GetColumns(struct SPMResult *result, unsigned *columns) __asm__("FUN_08081f0c");
int SPMResult_GetCount(struct SPMResult *result, unsigned *count) __asm__("FUN_080821f8");
int SPMResult_GetEntry(struct SPMResult *result, unsigned index, char **str, int *value) __asm__("FUN_0808210c");
int SPMResult_GetStrings(struct SPMResult *result, struct SPMResultItem *item, unsigned column, const char ***strings,
    unsigned *count) __asm__("FUN_08082768");
int SPMResultItem_IsMarked(struct SPMResultItem *item, int *marked) __asm__("FUN_08082710");
int SPMResultItem_GetString(struct SPMResultItem *item, unsigned column, char **str) __asm__("FUN_0808273a");
int SPMMatch_WriteSML(struct SPMMatcher *matcher, const char *file, const char *name, struct SPMResultItem **items,
    int encoding) __asm__("FUN_0807ca00");

static inline int writeSML(struct SPMMatcher *matcher, const char *file, const char *name,
    struct SPMResultItem **items, int encoding)
{
    unsigned i = 0;
    void *io = 0;
    unsigned lines = 0;
    unsigned columns = 0;
    char *str = 0;
    char *column = 0;
    int type;
    char *list = 0;
    char *language = 0;
    char *region = 0;
    void *sml = 0;
    int marked = 0;
    char separator = ';';
    const char *charset = 0;
    int stop = 0;
    int ret = 1;
    unsigned j;
    struct SPMResultItem *item;

    if (StarRec_IoFileCRCInit(&io, file, 4, 0) != 0) {
        ret = 6;
    } else if (StarRecSML_Open(&sml, io, 0) != 0) {
        ret = 6;
    } else if (SPMResult_GetHeader(matcher->result, &list, &language, &region, &separator) != 1) {
        ret = 6;
    } else {
        switch (encoding) {
        case 3:
            charset = s_081498dc;
            break;
        case 1:
            charset = s_081498e4;
            break;
        case 2:
            charset = s_081498f0;
            break;
        case 0:
            charset = list;
            break;
        default:
            ret = 6;
            break;
        }
    }
    if (ret == 1 && matcher != 0) {
        if (region == 0) {
            if (StarRecSML_SetHeaderInformation(sml, charset, language, s_08149900) != 0)
                ret = 6;
        } else {
            if (StarRecSML_Set11HeaderInformation(sml, charset, language, region) != 0)
                ret = 6;
        }
        if (ret == 1) {
            if (StarRecSML_SetSeparator(sml, separator) != 0) {
                ret = 6;
            } else if (SPMResult_GetColumns(matcher->result, &columns) != 1) {
                ret = 6;
            } else {
                i = 0;
                while (i < columns && ret == 1) {
                    if (SPMResult_GetEntry(matcher->result, i, &column, &type) != 1) {
                        ret = 6;
                    } else if (StarRecSML_SetColumnDefinition(sml, i + 1, column, type) != 0) {
                        ret = 6;
                    } else {
                        i++;
                    }
                }
            }
        }
    }
    if (ret == 1 && matcher != 0 && items != 0) {
        if (SPMResult_GetCount(matcher->result, &lines) != 1) {
            ret = 6;
        } else {
            i = 0;
            while (i < lines && ret == 1 && stop == 0) {
                if (SPMResultItem_IsMarked(items[i], &marked) == 0) {
                    ret = 6;
                } else if (marked == 1) {
                    stop = 1;
                } else {
                    i++;
                }
            }
            while (i < lines && ret == 1) {
                item = items[i];
                for (j = 0; j < columns; j++) {
                    if (SPMResultItem_GetString(item, j, &str) != 1) {
                        ret = 6;
                    } else if (StarRecSML_SetColumnDataByIndex(sml, j + 1, str) != 0) {
                        ret = 6;
                    }
                }
                if (ret == 1 && StarRecSML_WriteDataLine(sml) != 0)
                    ret = 6;
                i++;
            }
        }
    }
    if (sml != 0 && StarRecSML_Close(sml) != 0)
        ret = 6;
    if (ret == 1)
        ret = SPMMatch_TraceSMLSize(matcher, io, name);
    if (io != 0) {
        if (StarRec_IoFileClose(&io) != 0)
            ret = 6;
        if (ret != 1)
            StarRec_PAL_remove(file);
    }
    return ret;
}

static inline int writeMultiSML(struct SPMMatcher *matcher, const char *file, const char *name,
    struct SPMResultItem **items, int encoding)
{
    unsigned i = 0;
    unsigned lines = 0;
    char *list = 0;
    unsigned columns = 0;
    char *language = 0;
    unsigned char *column = 0;
    void *io = 0;
    char *region = 0;
    int type;
    char separator = ';';
    const char *charset = 0;
    int marked = 0;
    const char **parts = 0;
    void *sml = 0;
    int stop = 0;
    unsigned pho = 1000;
    unsigned pseudo = 1000;
    int ret = 1;
    unsigned char *str = 0;
    unsigned count;
    unsigned j;
    struct SPMResultItem *item;

    if (StarRec_IoFileCRCInit(&io, file, 4, 0) != 0) {
        ret = 6;
    } else if (StarRecSML_Open(&sml, io, 0) != 0) {
        ret = 6;
    } else if (SPMResult_GetHeader(matcher->result, &list, &language, &region, &separator) != 1) {
        ret = 6;
    } else {
        switch (encoding) {
        case 3:
            charset = s_081498dc;
            break;
        case 1:
            charset = s_081498e4;
            break;
        case 2:
            charset = s_081498f0;
            break;
        case 0:
            charset = list;
            break;
        default:
            ret = 6;
            break;
        }
    }
    if (ret == 1 && matcher != 0) {
        if (region == 0) {
            if (StarRecSML_SetHeaderInformation(sml, charset, language, s_08149900) != 0)
                ret = 6;
        } else {
            if (StarRecSML_Set11HeaderInformation(sml, charset, language, region) != 0)
                ret = 6;
        }
        if (ret == 1) {
            if (StarRecSML_SetSeparator(sml, separator) != 0) {
                ret = 6;
            } else if (SPMResult_GetColumns(matcher->result, &columns) != 1) {
                ret = 6;
            } else {
                i = 0;
                while (i < columns && ret == 1) {
                    if (SPMResult_GetEntry(matcher->result, i, (char **)&column, &type) != 1) {
                        ret = 6;
                    } else if (StarRecSML_SetColumnDefinition(sml, i + 1, column, type) != 0) {
                        ret = 6;
                    } else {
                        if (StarRec_PAL_strcmp(column, s_08149904) == 0)
                            pho = i;
                        else if (StarRec_PAL_strcmp(column, s_08149908) == 0)
                            pseudo = i;
                        i++;
                    }
                }
            }
        }
    }
    if (ret == 1 && matcher != 0 && items != 0) {
        if (SPMResult_GetCount(matcher->result, &lines) != 1) {
            ret = 6;
        } else {
            char *text = 0;
            unsigned size = 0;
            unsigned length = 0;

            i = 0;
            while (i < lines && ret == 1 && stop == 0) {
                if (SPMResultItem_IsMarked(items[i], &marked) == 0) {
                    ret = 6;
                } else if (marked == 1) {
                    stop = 1;
                } else {
                    i++;
                }
            }
            while (i < lines && ret == 1) {
                item = items[i];
                count = 0;
                for (j = 0; j < columns; j++) {
                    if (j != pho && j != pseudo) {
                        if (SPMResultItem_GetString(item, j, &str) != 1) {
                            ret = 6;
                        } else if (StarRecSML_SetColumnDataByIndex(sml, j + 1, str) != 0) {
                            ret = 6;
                        }
                    } else {
                        if (SPMResult_GetStrings(matcher->result, item, j, &parts, &count) != 1) {
                            ret = 6;
                        } else if (SPMMatch_JoinStrings(parts, count, &text, &size, &length) != 1) {
                            ret = 6;
                        } else if (StarRecSML_SetColumnDataByIndex(sml, j + 1, text) != 0) {
                            ret = 6;
                        }
                    }
                }
                if (ret == 1 && StarRecSML_WriteDataLine(sml) != 0)
                    ret = 6;
                i++;
            }
            if (text != 0) {
                internStarRec_PAL_free(text);
                text = 0;
            }
        }
    }
    if (sml != 0 && StarRecSML_Close(sml) != 0)
        ret = 6;
    if (ret == 1)
        ret = SPMMatch_TraceSMLSize(matcher, io, name);
    if (io != 0) {
        if (StarRec_IoFileClose(&io) != 0)
            ret = 6;
        if (ret != 1)
            StarRec_PAL_remove(file);
    }
    return ret;
}

int SPMMatch_WriteSML(struct SPMMatcher *matcher, const char *file, const char *name, struct SPMResultItem **items,
    int encoding)
{
    if (matcher == 0 || file == 0 || items == 0 || name == 0)
        return 6;
    if (matcher->f112[0] == 0)
        return writeSML(matcher, file, name, items, encoding);
    return writeMultiSML(matcher, file, name, items, encoding);
}
