/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "result.h"

struct SCLFile;
struct StarRecSML;

struct SPMMatchEntry {
    unsigned index;
    int f4;
    char *text;
    unsigned char *id;
};

void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int StarRec_IoFileClose(void **file);
int StarRecSML_Close(struct StarRecSML *sml);
int StarRec_Base64Encode(const void *data, int size, char *text, int *textSize);
int SPMResult_CreateItem(struct SPMResultItem **item, int columns) __asm__("FUN_08082608");
int SPMResultItem_SetIndex(struct SPMResultItem *item, int index) __asm__("FUN_080826ac");
int SPMResultItem_SetF8(struct SPMResultItem *item, int value) __asm__("FUN_080826e0");
int SPMResultItem_SetFlags(struct SPMResultItem *item, int flags) __asm__("FUN_080826c6");
int SPMResultItem_SetString(struct SPMResultItem *item, unsigned column, char *str) __asm__("FUN_0808267c");
int SPMResult_Insert(struct SPMResult *result, struct SPMResultItem *item) __asm__("FUN_08081b78");
int SPMResult_FreeItem(struct SPMResultItem **item, int columns) __asm__("FUN_08081c2c");
int SPMResult_Seek(struct SPMResult *result, unsigned index, int *found) __asm__("FUN_08081cb8");
int SPMResult_SetIndex(struct SPMResult *result, int index) __asm__("FUN_08081e50");
int SPMResult_Truncate(struct SPMResult *result) __asm__("FUN_08081dc4");
int SPMResult_GetColumns(struct SPMResult *result, int *columns) __asm__("FUN_08081f0c");
int SPMResult_GetF40(struct SPMResult *result, unsigned *value) __asm__("FUN_080822c8");
int SPMResult_SetF40(struct SPMResult *result, unsigned value) __asm__("FUN_08082288");
int SPMResult_GetF44(struct SPMResult *result, int *value) __asm__("FUN_08082330");
int SPMResult_SetF44(struct SPMResult *result, int value) __asm__("FUN_080822f0");
int SPMResult_Rewind(struct SPMResult *result) __asm__("FUN_08082398");
int SCLFile_GetVersion(struct SCLFile *file, int *version) __asm__("FUN_08083030");
int SCLFile_IsShared(struct SCLFile *file) __asm__("FUN_08083054");
int SCLFile_GetMatchList(void *cdispatcher, struct SCLFile *file, char **path, char **language) __asm__("FUN_08082d4c");
int SCLFile_GetIndex(struct SCLFile *file, int **index, int *count) __asm__("FUN_08083654");
int SCLFile_GetDBIDSize(struct SCLFile *file, int *size, int section) __asm__("FUN_0808373c");
int SCLFile_GetEntries(struct SCLFile *file, int *entries) __asm__("FUN_080837d4");
int SCLFile_GetWordCount(struct SCLFile *file, int *count, int section) __asm__("FUN_08083898");
int SPMMatch_OpenSML(const char *path, struct StarRecSML **sml, void **file) __asm__("FUN_08079990");
int SPMMatch_SeekLine(struct StarRecSML *sml, int line) __asm__("FUN_08079a20");
int SPMMatch_InsertResult(struct SPMMatcher *matcher, unsigned columns, struct SPMMatchEntry *entries,
                          struct StarRecSML *sml, int index, int flags) __asm__("FUN_08079ba8");
int SPMMatch_HandleAbort(struct SPMMatcher *matcher) __asm__("FUN_08078ec4");
int SPMMatch_ResBufferUpdate(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                             struct SCLFile *file) __asm__("FUN_08079e30");

static inline int ResBufferUpdateSML_Version2(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                              struct SCLFile *file)
{
    int ret = 1;
    int columns = 0;
    int found = 0;
    unsigned firstIndex = 0;
    int i = 0;
    int line = 0;
    int lines = 0;
    int firstLine = 0;
    int indexCount = 0;
    int *index = 0;
    struct StarRecSML *sml = 0;
    char *path = 0;
    char *language = 0;
    void *io = 0;

    if (i >= count) {
        ret = 0;
    } else if (SCLFile_GetMatchList(matcher->cdispatcher, file, &path, &language) != 1) {
        ret = 0;
    } else if (SCLFile_GetEntries(file, &lines) != 1) {
        ret = 0;
    } else if (SPMMatch_OpenSML(path, &sml, &io) != 1) {
        ret = 0;
    } else if (SCLFile_GetIndex(file, &index, &indexCount) == 0) {
        ret = 0;
    } else if (index == 0) {
        ret = 0;
    } else if (indexCount == 0) {
        ret = 0;
    } else if (SPMResult_GetColumns(matcher->result, &columns) != 1) {
        ret = 0;
    } else if (SPMResult_GetF40(matcher->result, &firstIndex) != 1) {
        ret = 0;
    } else if (SPMResult_GetF44(matcher->result, &firstLine) != 1) {
        ret = 0;
    } else if (SPMResult_Rewind(matcher->result) != 1) {
        ret = 0;
    } else {
        while (i < count && ret == 1 && matcher->state != 3) {
            if (SPMResult_Seek(matcher->result, entries[i].index, &found) != 1) {
                ret = 0;
            } else if (found == 1) {
                if (SPMResult_SetIndex(matcher->result, entries[i].f4) != 1)
                    ret = 0;
                else
                    i++;
            } else {
                if (entries[i].index > firstIndex) {
                    line = entries[i].index - firstIndex - 1;
                    ret = SPMMatch_SeekLine(sml, index[line]);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher,
                                                 "ResBufferUpdateSML_Version2: SMLFileGetLineAtIndex() for a previous file needed");
                    ret = 0;
                }
                if (ret == 1) {
                    if (SPMMatch_InsertResult(matcher, columns, entries, sml, i, firstLine + index[line] + 1) != 1)
                        ret = 0;
                    else
                        i++;
                }
            }
            if (ret == 1 && matcher->abort == 1)
                SPMMatch_HandleAbort(matcher);
        }
        if (ret == 1 && matcher->state != 3) {
            if (SPMResult_Truncate(matcher->result) != 1)
                ret = 0;
            if (SPMResult_SetF44(matcher->result, firstLine + lines) != 1)
                ret = 0;
            if (SPMResult_SetF40(matcher->result, firstIndex + indexCount) != 1)
                ret = 0;
        }
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    if (file != 0 && SCLFile_IsShared(file) == 0) {
        if (index != 0) {
            internStarRec_PAL_free(index);
            index = 0;
        }
        if (language != 0) {
            internStarRec_PAL_free(language);
            language = 0;
        }
    }
    if (sml != 0)
        StarRecSML_Close(sml);
    if (io != 0)
        StarRec_IoFileClose(&io);
    return ret;
}

static inline int ResBufferUpdateSML(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                     struct SCLFile *file)
{
    int ret = 1;
    int columns = 0;
    int found = 0;
    unsigned firstIndex = 0;
    int firstLine = 0;
    int i = 0;
    struct StarRecSML *sml = 0;
    char *path = 0;
    char *language = 0;
    void *io = 0;
    int words = 0;
    int line = 0;
    int lines = 0;

    if (i >= count) {
        ret = 0;
    } else if (SCLFile_GetMatchList(matcher->cdispatcher, file, &path, &language) != 1) {
        ret = 0;
    } else if (SCLFile_GetEntries(file, &lines) != 1) {
        ret = 0;
    } else if (SCLFile_GetWordCount(file, &words, 0) != 1) {
        ret = 0;
    } else if (SPMMatch_OpenSML(path, &sml, &io) != 1) {
        ret = 0;
    } else if (words == 0) {
        ret = 0;
    } else if (SPMResult_GetColumns(matcher->result, &columns) != 1) {
        ret = 0;
    } else if (SPMResult_GetF44(matcher->result, &firstLine) != 1) {
        ret = 0;
    } else if (SPMResult_GetF40(matcher->result, &firstIndex) != 1) {
        ret = 0;
    } else if (SPMResult_Rewind(matcher->result) != 1) {
        ret = 0;
    } else {
        while (i < count && ret == 1 && matcher->state != 3) {
            if (SPMResult_Seek(matcher->result, entries[i].index, &found) != 1) {
                ret = 0;
            } else if (found == 1) {
                if (SPMResult_SetIndex(matcher->result, entries[i].f4) != 1)
                    ret = 0;
                else
                    i++;
            } else {
                if (entries[i].index > firstIndex) {
                    unsigned char *p = entries[i].id;

                    line = p[0] << 24;
                    line |= p[1] << 16;
                    line |= p[2] << 8;
                    line |= p[3];
                    ret = SPMMatch_SeekLine(sml, line);
                } else {
                    CDispatcher_SendError2Router(matcher->cdispatcher,
                                                 "ResBufferUpdateSML: SMLFileGetLineAtIndex() for a previous file needed");
                    ret = 0;
                }
                if (ret == 1) {
                    if (SPMMatch_InsertResult(matcher, columns, entries, sml, i, lines + line + 1) != 1)
                        ret = 0;
                    else
                        i++;
                }
            }
            if (ret == 1 && matcher->abort == 1)
                SPMMatch_HandleAbort(matcher);
        }
        if (ret == 1 && matcher->state != 3) {
            if (SPMResult_Truncate(matcher->result) != 1)
                ret = 0;
            if (SPMResult_SetF44(matcher->result, firstLine + lines) != 1)
                ret = 0;
            if (SPMResult_SetF40(matcher->result, firstIndex + words) != 1)
                ret = 0;
        }
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    if (file != 0 && SCLFile_IsShared(file) == 0) {
        if (language != 0) {
            internStarRec_PAL_free(language);
            language = 0;
        }
    }
    if (sml != 0)
        StarRecSML_Close(sml);
    if (io != 0)
        StarRec_IoFileClose(&io);
    return ret;
}

static inline int SPMMatch_InsertDBID(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int index,
                                      int dbidSize)
{
    struct SPMResultItem *item = 0;
    char *text = 0;
    int size = 0;
    int ret = 1;
    int columns = 0;

    if (matcher == 0 || entries == 0) {
        ret = 0;
    } else {
        unsigned id = entries[index].index;

        if (SPMResult_CreateItem(&item, 2) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetIndex(item, id) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetF8(item, entries[index].f4) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetFlags(item, 0) != 1) {
            ret = 0;
        } else {
            char *str = entries[index].text;

            entries[index].text = 0;
            if (SPMResultItem_SetString(item, 0, str) != 1) {
                internStarRec_PAL_free(str);
                ret = 0;
            } else if (StarRec_Base64Encode(entries[index].id, dbidSize, 0, &size) != 0) {
                ret = 0;
            } else {
                text = internStarRec_PAL_calloc(size, 1);
                if (text == 0) {
                    ret = 0;
                } else if (StarRec_Base64Encode(entries[index].id, dbidSize, text, &size) != 0 ||
                           SPMResultItem_SetString(item, 1, text) != 1) {
                    internStarRec_PAL_free(text);
                    text = 0;
                    ret = 0;
                }
            }
            if (ret == 1) {
                if (SPMResult_Insert(matcher->result, item) != 1) {
                    internStarRec_PAL_free(text);
                    ret = 0;
                }
            }
        }
        if (ret != 1 && item != 0)
            SPMResult_FreeItem(&item, columns);
    }
    return ret;
}

static inline int ResBufferUpdateDBID(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                      struct SCLFile *file)
{
    int ret = 1;
    int columns = 0;
    int found = 0;
    unsigned firstIndex = 0;
    int i = 0;
    int dbidSize = 0;
    int words = 0;

    if (i >= count) {
        ret = 0;
    } else if (SCLFile_GetDBIDSize(file, &dbidSize, 0) == 0) {
        ret = 0;
    } else if (dbidSize == 0) {
        ret = 0;
    } else if (SPMResult_GetColumns(matcher->result, &columns) != 1) {
        ret = 0;
    } else if (SPMResult_GetF40(matcher->result, &firstIndex) != 1) {
        ret = 0;
    } else if (SPMResult_Rewind(matcher->result) != 1) {
        ret = 0;
    } else {
        while (i < count && ret == 1 && matcher->state != 3) {
            if (SPMResult_Seek(matcher->result, entries[i].index, &found) != 1) {
                ret = 0;
            } else if (found == 1) {
                if (SPMResult_SetIndex(matcher->result, entries[i].f4) != 1)
                    ret = 0;
                else
                    i++;
            } else {
                if (SPMMatch_InsertDBID(matcher, entries, i, dbidSize) != 1)
                    ret = 0;
                else
                    i++;
            }
        }
        if (ret == 1 && matcher->state != 3) {
            if (SPMResult_Truncate(matcher->result) != 1)
                ret = 0;
            if (SPMResult_SetF40(matcher->result, firstIndex + words) != 1)
                ret = 0;
        }
    }
    return ret;
}

int SPMMatch_ResBufferUpdate(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count, struct SCLFile *file)
{
    int ret = 1;
    int version;

    if (matcher == 0 || entries == 0 || file == 0) {
        ret = 0;
    } else {
        SCLFile_GetVersion(file, &version);
        switch (version) {
        case 2:
            if (ResBufferUpdateSML_Version2(matcher, entries, count, file) == 0)
                ret = 0;
            break;
        case 3:
            if (ResBufferUpdateSML(matcher, entries, count, file) == 0)
                ret = 0;
            break;
        case 4:
            if (ResBufferUpdateDBID(matcher, entries, count, file) == 0)
                ret = 0;
            break;
        default:
            ret = 0;
            break;
        }
    }
    return ret;
}
