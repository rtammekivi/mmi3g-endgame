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
int SCLFile_Open(const char *path, struct SCLFile **file, int *temporary, int *mode, int *section, void *lists,
                 void *cdispatcher) __asm__("FUN_0808306c");
int SCLFile_Close(const char *name, struct SCLFile **file, void *lists) __asm__("FUN_08083314");
int SCLFile_GetData(struct SCLFile *file, char **data, int *size, int section) __asm__("FUN_08083408");
int SCLFile_GetCollation(struct SCLFile *file, char **collation, int section) __asm__("FUN_08083934");
int SCLFile_GetHeaderInfo(struct SCLFile *file, char *separator, char **language, char **encoding, char **country,
                          int section) __asm__("FUN_08083a48");
int SPMMatch_ReadHeader(struct SPMMatcher *matcher, struct StarRecSML *sml) __asm__("FUN_08079a58");
int SPMMatch_AppendResult(struct SPMMatcher *matcher, unsigned columns, struct SPMMatchEntry *entries,
                          struct StarRecSML *sml, int index, int flags) __asm__("FUN_08079cd8");
int SPMResult_Append(struct SPMResult *result, struct SPMResultItem *item) __asm__("FUN_08081afc");
int SPMResult_SetColumns(struct SPMResult *result, unsigned columns) __asm__("FUN_08081ec0");
int SPMResult_AllocEntries(struct SPMResult *result, unsigned columns) __asm__("FUN_08081f58");
int SPMResult_SetEntry(struct SPMResult *result, unsigned index, char *name, int type) __asm__("FUN_08082090");
int SPMResult_GetF28(struct SPMResult *result, int *value) __asm__("FUN_08082190");
int SPMResult_SetF28(struct SPMResult *result, int value) __asm__("FUN_080821b8");
int SPMResult_SetHeader(struct SPMResult *result, const char *list, const char *name, const char *language,
                        unsigned char separator) __asm__("FUN_080823d8");
int Spellm_SetSpellings(void *spellm, const char *data, int *ids) __asm__("FUN_080d93fc");
int Spellm_GetSpelling(void *spellm, int index, char **text, unsigned *start,
                       unsigned char **id) __asm__("FUN_080d9574");
int Spellm_FreeOutput(void *data) __asm__("FUN_080d9790");
int Spellm_SetTLMHandle(void *spellm, struct SpellmTLM *tlm) __asm__("FUN_080d9d3c");
int Spellm_TwoListMatch_Step2(struct SpellmTLM **tlm, void *spellm, void *data, int count) __asm__("FUN_080d9d70");
int Spellm_TwoListMatch_Step4(struct SpellmTLM *tlm, void *spellm, int **pairs) __asm__("FUN_080da518");
int StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
void StarRec_PAL_qsort(void *base, int count, int size, int (*compare)(const void *, const void *));
int dynstring_reset(char **str);
int dynstring_append(char **str, const char *format, ...);
int SPMCompareInts(const unsigned *a, const unsigned *b) __asm__("FUN_0807a78c");
int SPMCompareStringPtrs(const char **a, const char **b) __asm__("FUN_0807a7f4");
int SPMSortStrings(const char **strings, unsigned count) __asm__("FUN_0807a7bc");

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

int SPMCompareInts(const unsigned *a, const unsigned *b)
{
    if (a == 0 || b == 0)
        return 0;
    if (*a < *b)
        return -1;
    if (*a == *b)
        return 0;
    return 1;
}

int SPMSortStrings(const char **strings, unsigned count)
{
    int ret = 1;

    if (strings == 0 || count == 0)
        ret = 0;
    else
        StarRec_PAL_qsort(strings, count, 4, (int (*)(const void *, const void *))SPMCompareStringPtrs);
    return ret;
}

int SPMCompareStringPtrs(const char **a, const char **b)
{
    const char *s;
    const char *t;

    if (a == 0 || b == 0)
        return 0;
    s = *a;
    t = *b;
    if (s == 0 || t == 0)
        return 0;
    return StarRec_PAL_strcmp(s, t);
}

static inline int ResBufferWriteSML_Version2(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                             struct SCLFile *file)
{
    int ret = 1;
    int i = 0;
    int columns = 0;
    int indexCount = 0;
    char *path = 0;
    int *index = 0;
    struct StarRecSML *sml = 0;
    char *language = 0;
    void *io = 0;
    int lines = 0;

    if (entries == 0 || (i >= count || file == 0)) {
        ret = 0;
    } else if (SCLFile_GetMatchList(matcher->cdispatcher, file, &path, &language) != 1) {
        ret = 0;
    } else if (SCLFile_GetEntries(file, &lines) != 1) {
        ret = 0;
    } else if (SCLFile_GetIndex(file, &index, &indexCount) == 0) {
        ret = 0;
    } else if (index == 0) {
        ret = 0;
    } else if (indexCount == 0) {
        ret = 0;
    } else if (SPMMatch_OpenSML(path, &sml, &io) != 1) {
        ret = 0;
    } else {
        int line = entries[i].index;

        if (SPMMatch_SeekLine(sml, index[line]) != 1)
            ret = 0;
        else if (SPMMatch_ReadHeader(matcher, sml) != 1)
            ret = 0;
        else if (SPMResult_GetColumns(matcher->result, &columns) != 1)
            ret = 0;
        else if (SPMMatch_AppendResult(matcher, columns, entries, sml, i, index[line]) == 1)
            i++;
        else
            ret = 0;
        if (ret == 1) {
            while (i < count && ret == 1 && matcher->state != 3) {
                if (entries[i].index >= (unsigned)indexCount) {
                    ret = 0;
                } else {
                    line = entries[i].index;
                    if (SPMMatch_SeekLine(sml, index[line]) != 1) {
                        ret = 0;
                    } else if (SPMMatch_AppendResult(matcher, columns, entries, sml, i, index[line]) != 1) {
                        ret = 0;
                    } else {
                        i++;
                        if (matcher->abort == 1) {
                            if (SPMMatch_HandleAbort(matcher) != 1)
                                ret = 0;
                        }
                    }
                }
            }
            if (ret == 1 && matcher->state != 3) {
                if (SPMResult_SetF40(matcher->result, indexCount - 1) != 1)
                    ret = 0;
                else if (SPMResult_SetF44(matcher->result, lines - 1) != 1)
                    ret = 0;
                else if (SPMResult_SetF28(matcher->result, 1) != 1)
                    ret = 0;
            }
        }
    }
    if (sml != 0)
        StarRecSML_Close(sml);
    if (io != 0)
        StarRec_IoFileClose(&io);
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
    return ret;
}

static inline int ResBufferWriteSML(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                    struct SCLFile *file)
{
    int i = 0;
    struct StarRecSML *sml = 0;
    int ret = 1;
    int columns = 0;
    char *path = 0;
    char *language = 0;
    void *io = 0;
    int words = 0;
    int lines = 0;
    int line;

    if (entries == 0 || (i >= count || file == 0)) {
        ret = 0;
    } else if (SCLFile_GetMatchList(matcher->cdispatcher, file, &path, &language) != 1) {
        ret = 0;
    } else if (SCLFile_GetEntries(file, &lines) != 1) {
        ret = 0;
    } else if (SCLFile_GetWordCount(file, &words, 0) != 1) {
        ret = 0;
    } else if (SPMMatch_OpenSML(path, &sml, &io) != 1) {
        ret = 0;
    } else {
        unsigned char *p = entries[i].id;

        line = p[0] << 24;
        line |= p[1] << 16;
        line |= p[2] << 8;
        line |= p[3];
        if (SPMMatch_SeekLine(sml, line) == 1) {
            if (SPMMatch_ReadHeader(matcher, sml) != 1)
                ret = 0;
            else if (SPMResult_GetColumns(matcher->result, &columns) != 1)
                ret = 0;
            else if (SPMMatch_AppendResult(matcher, columns, entries, sml, i, line) != 1)
                ret = 0;
            else
                i++;
        } else {
            ret = 0;
        }
        if (ret == 1) {
            while (i < count && ret == 1 && matcher->state != 3) {
                p = entries[i].id;
                line = p[0] << 24;
                line |= p[1] << 16;
                line |= p[2] << 8;
                line |= p[3];
                if (SPMMatch_SeekLine(sml, line) != 1) {
                    ret = 0;
                } else if (SPMMatch_AppendResult(matcher, columns, entries, sml, i, line) != 1) {
                    ret = 0;
                } else {
                    i++;
                    if (matcher->abort == 1) {
                        if (SPMMatch_HandleAbort(matcher) != 1)
                            ret = 0;
                    }
                }
            }
            if (ret == 1 && matcher->state != 3) {
                if (SPMResult_SetF40(matcher->result, words - 1) != 1)
                    ret = 0;
                else if (SPMResult_SetF44(matcher->result, lines - 1) != 1)
                    ret = 0;
                else if (SPMResult_SetF28(matcher->result, 1) != 1)
                    ret = 0;
            }
        }
    }
    if (sml != 0)
        StarRecSML_Close(sml);
    if (io != 0)
        StarRec_IoFileClose(&io);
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
    return ret;
}

static inline int SPMMatch_InitDBIDResult(struct SPMMatcher *matcher, struct SCLFile *file, int section)
{
    int ret;
    char *title = 0;
    char *language = 0;
    char *country = 0;
    char *collation = 0;
    char separator;
    int len;
    char *str;

    if (matcher == 0 || file == 0)
        ret = 0;
    else if (SCLFile_GetHeaderInfo(file, &separator, &title, &language, &country, section) != 1)
        ret = 0;
    else if (SPMResult_SetHeader(matcher->result, title, language, country, separator) != 1)
        ret = 0;
    else if (SCLFile_GetCollation(file, &collation, section) != 1)
        ret = 0;
    else if (SPMResult_SetColumns(matcher->result, 2) != 1)
        ret = 0;
    else if (SPMResult_AllocEntries(matcher->result, 2) != 1)
        ret = 0;
    else {
        len = StarRec_PAL_strlen(collation);
        str = internStarRec_PAL_calloc(len + 1, 1);
        if (str == 0)
            ret = 0;
        else if (StarRec_PAL_memcpy(str, collation, len) == 0)
            ret = 0;
        else
            ret = SPMResult_SetEntry(matcher->result, 0, str, 0) == 1;
        if (ret == 1) {
            len = StarRec_PAL_strlen("DBID");
            str = internStarRec_PAL_calloc(len + 1, 1);
            if (str == 0)
                ret = 0;
            else if (StarRec_PAL_memcpy(str, "DBID", len) == 0)
                ret = 0;
            else
                ret = SPMResult_SetEntry(matcher->result, 1, str, 0) == 1;
        }
    }
    if (file != 0 && SCLFile_IsShared(file) == 0) {
        if (collation != 0) {
            internStarRec_PAL_free(collation);
            collation = 0;
        }
        if (title != 0) {
            internStarRec_PAL_free(title);
            title = 0;
        }
        if (country != 0) {
            internStarRec_PAL_free(country);
            country = 0;
        }
        if (language != 0) {
            internStarRec_PAL_free(language);
            language = 0;
        }
    }
    return ret;
}

static inline int SPMMatch_AppendDBID(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int index,
                                      int dbidSize, unsigned parts)
{
    struct SPMResultItem *item = 0;
    char *text = 0;
    int size = 0;
    int ret = 1;
    unsigned i;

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
                ret = 0;
            } else if (StarRec_Base64Encode(entries[index].id, dbidSize, 0, &size) != 0) {
                ret = 0;
            } else {
                text = internStarRec_PAL_calloc(size * parts, 1);
                if (text == 0) {
                    ret = 0;
                } else {
                    for (i = 0; i < parts && ret == 1; i++) {
                        if (StarRec_Base64Encode(entries[index].id + i * dbidSize, dbidSize, text + i * size,
                                                 &size) != 0) {
                            internStarRec_PAL_free(text);
                            text = 0;
                            ret = 0;
                        } else if (i != 0) {
                            text[i * size - 1] = '-';
                        }
                    }
                }
            }
            if (ret == 1) {
                if (SPMResultItem_SetString(item, 1, text) != 1) {
                    internStarRec_PAL_free(text);
                    ret = 0;
                } else if (SPMResult_Append(matcher->result, item) != 1) {
                    ret = 0;
                }
            }
            if (ret != 1)
                SPMResult_FreeItem(&item, 2);
        }
    }
    return ret;
}

static inline int ResBufferWriteDBID(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                     struct SCLFile *file, int mode, int section)
{
    int ret = 1;
    int i = 0;
    int parts = 1;
    int dbidSize = 0;
    int words = 0;

    if (entries == 0 || (count < 0 || file == 0)) {
        ret = 0;
    } else if (SCLFile_GetDBIDSize(file, &dbidSize, section) == 0) {
        ret = 0;
    } else if (SCLFile_GetWordCount(file, &words, section) == 0) {
        ret = 0;
    } else if (dbidSize == 0) {
        ret = 0;
    } else {
        if (mode > parts)
            parts = mode;
        if (SPMMatch_InitDBIDResult(matcher, file, section) != 1)
            ret = 0;
        if (ret == 1) {
            while (i < count && ret == 1 && matcher->state != 3) {
                if (SPMMatch_AppendDBID(matcher, entries, i, dbidSize, parts) != 1) {
                    ret = 0;
                } else {
                    i++;
                    if (matcher->abort == 1) {
                        if (SPMMatch_HandleAbort(matcher) != 1)
                            ret = 0;
                    }
                }
            }
            if (ret == 1 && matcher->state != 3) {
                if (SPMResult_SetF40(matcher->result, words - 1) != 1)
                    ret = 0;
                else if (SPMResult_SetF28(matcher->result, 1) != 1)
                    ret = 0;
            }
        }
    }
    return ret;
}

static inline int SPMMatch_ResBufferWrite(struct SPMMatcher *matcher, struct SPMMatchEntry *entries, int count,
                                          struct SCLFile *file, int mode, int section)
{
    int ret;
    int version;

    if (matcher == 0) {
        ret = 0;
    } else {
        SCLFile_GetVersion(file, &version);
        switch (version) {
        case 2:
            ret = ResBufferWriteSML_Version2(matcher, entries, count, file);
            break;
        case 3:
            ret = ResBufferWriteSML(matcher, entries, count, file);
            break;
        case 4:
            ret = ResBufferWriteDBID(matcher, entries, count, file, mode, section);
            break;
        default:
            ret = 0;
            break;
        }
    }
    return ret;
}

static inline int SPMMatch_SortEntries(struct SPMMatchEntry *entries, int count)
{
    int ret = 1;

    if (entries == 0 || count < 0)
        ret = 0;
    else
        StarRec_PAL_qsort(entries, count, sizeof(struct SPMMatchEntry),
                            (int (*)(const void *, const void *))SPMCompareInts);
    return ret;
}

static inline void SPMMatch_FreeEntries(struct SPMMatchEntry *entries, int count, int mode)
{
    int i;

    if (entries != 0) {
        for (i = 0; i < count; i++) {
            if (entries[i].text != 0) {
                internStarRec_PAL_free(entries[i].text);
                entries[i].text = 0;
            }
            if (mode == 2 && entries[i].id != 0) {
                internStarRec_PAL_free(entries[i].id);
                entries[i].id = 0;
            }
        }
        internStarRec_PAL_free(entries);
    }
}

static inline int WriteResToBuffer(struct SPMMatcher *matcher, struct SCLFile *file, int mode, int section)
{
    int ret = 1;
    int rc = 0;
    int done = 0;
    int i = 0;
    int count = 0;
    unsigned start = 0;
    int n = 0;
    struct SPMMatchEntry *entries = 0;
    char *text = 0;
    unsigned char *id = 0;
    char *text2 = 0;
    unsigned char *id2 = 0;
    int resultMode;

    if (matcher == 0 || file == 0) {
        ret = 0;
    } else {
        matcher->failed = 1;
        entries = internStarRec_PAL_calloc(matcher->f32[3], sizeof(struct SPMMatchEntry));
        if (mode == 2) {
            for (; ret == 1 && ((i < matcher->f32[3]) & (done != 1)) && matcher->multiList->pairs[i * 2] != 0xffffff;
                 i++) {
                int size = 0;

                if (Spellm_GetSpelling(matcher->handle, matcher->multiList->pairs[i * 2], &text, &start, &id) != 0) {
                    ret = 0;
                } else if (Spellm_GetSpelling(matcher->multiList->spellm, matcher->multiList->pairs[i * 2 + 1], &text2,
                                              &start, &id2) != 0) {
                    ret = 0;
                } else if (start != 0xffffff) {
                    entries[i].index = start;
                    entries[i].f4 = i + 1;
                    SCLFile_GetDBIDSize(file, &size, 0);
                    entries[i].id = internStarRec_PAL_calloc(size * 2 + 2, 1);
                    if (entries[i].id == 0) {
                        ret = 0;
                    } else {
                        StarRec_PAL_memcpy(entries[i].id, id, size);
                        StarRec_PAL_memcpy(entries[i].id + size, id2, size);
                        size = StarRec_PAL_strlen(text);
                        n = StarRec_PAL_strlen(text2);
                        entries[i].text = internStarRec_PAL_calloc(size + n + 3, 1);
                        if (entries[i].text == 0) {
                            ret = 0;
                        } else {
                            StarRec_PAL_memcpy(entries[i].text, text, size);
                            entries[i].text[size] = '-';
                            StarRec_PAL_memcpy(entries[i].text + size + 1, text2, n);
                        }
                    }
                    count++;
                } else {
                    done = 1;
                }
            }
            if (Spellm_FreeOutput(matcher->multiList->pairs) != 0)
                ret = 0;
            matcher->multiList->pairs = 0;
        } else {
            for (; ret == 1 && ((i < matcher->f32[3]) & (done != 1)); i++) {
                if (Spellm_GetSpelling(matcher->handle, i, &text, &start, &id) != 0) {
                    ret = 0;
                } else if (start != 0xffffff) {
                    entries[i].index = start;
                    entries[i].f4 = i + 1;
                    entries[i].id = id;
                    n = StarRec_PAL_strlen(text);
                    entries[i].text = internStarRec_PAL_calloc(n + 1, 1);
                    if (entries[i].text == 0)
                        ret = 0;
                    StarRec_PAL_memcpy(entries[i].text, text, n);
                    count++;
                } else {
                    done = 1;
                }
            }
        }
        if (count == 0)
            CDispatcher_SendInfo2Router(matcher->cdispatcher, "WriteResToBuffer(): Spellm returned no results.");
        if (SPMMatch_SortEntries(entries, count) != 1) {
            ret = 0;
        } else if (SPMResult_GetF28(matcher->result, &resultMode) != 1) {
            ret = 0;
        } else if (resultMode == 0) {
            if (SPMMatch_ResBufferWrite(matcher, entries, count, file, mode, section) != 1)
                ret = 0;
        } else if (resultMode == 1) {
            if ((rc = SPMMatch_ResBufferUpdate(matcher, entries, count, file)) != 1)
                ret = 0;
        }
    }
    if (entries != 0) {
        for (i = 0; i < count; i++) {
            if (entries[i].text != 0) {
                internStarRec_PAL_free(entries[i].text);
                entries[i].text = 0;
            }
            if (mode == 2 && entries[i].id != 0) {
                internStarRec_PAL_free(entries[i].id);
                entries[i].id = 0;
            }
        }
        internStarRec_PAL_free(entries);
    }
    return ret;
}

int MatcherMatchOneSCL(struct SPMMatcher *matcher, const char *name, int mode) __asm__("FUN_0807a834");

int MatcherMatchOneSCL(struct SPMMatcher *matcher, const char *name, int mode)
{
    int ret = 1;
    int temporary = 0;
    char *data = 0;
    struct SCLFile *file = 0;
    int err = 0;
    int size = 0;
    void *spellm = 0;
    int section = 0;
    int rc = 0;
    int version;

    if (matcher != 0 && matcher->state != 3) {
        if ((rc = SCLFile_Open(name, &file, &temporary, &matcher->f112[0], &section, matcher->lists,
                               matcher->cdispatcher)) == 0) {
            CDispatcher_SendError2Router(matcher->cdispatcher, "MatcherMatchOneSCL: SCLListOpen() failed.");
            if (matcher->state != 4) {
                matcher->state = 4;
                matcher->error = 6;
            }
            ret = 0;
        } else if (SCLFile_GetVersion(file, &version) != 1) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else if (matcher->f112[1] != 0) {
            if (version != matcher->f112[1]) {
                CDispatcher_SendError2Router(matcher->cdispatcher, "MatcherMatchOneSCL: current SCL version doesn't "
                                                                   "corresponds to the SCL version used for the "
                                                                   "previous matching.");
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else {
                matcher->f112[1] = version;
            }
        } else {
            matcher->f112[1] = version;
        }
        if (ret == 1) {
            if ((rc = SCLFile_GetData(file, &data, &size, section)) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, "MatcherMatchOneSCL: SCLGetContent() failed.");
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
        if (ret == 1) {
            if (matcher->abort == 1 && matcher->state != 3) {
                SPMMatch_HandleAbort(matcher);
            } else {
                if (mode == 2) {
                    spellm = matcher->multiList->spellm;
                    if (Spellm_SetTLMHandle(spellm, matcher->multiList->twoListMatch) != 0) {
                        CDispatcher_SendError2Router(matcher->cdispatcher,
                                                     "MatcherMatchOneSCL: Spellm_SetTLMHandle() failed.");
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    }
                } else {
                    spellm = matcher->handle;
                }
                err = Spellm_SetSpellings(spellm, data, 0);
                if (err != 0) {
                    if (err == 10) {
                        matcher->state = 3;
                    } else {
                        ret = 0;
                        matcher->state = 4;
                        matcher->error = 6;
                        if (dynstring_reset(matcher->text) != 0)
                            CDispatcher_SendError2Router(matcher->cdispatcher,
                                                         "MatcherMatchOneSCL: Spellm_MatchList() failed.");
                        else if (dynstring_append(matcher->text,
                                                  "MatcherMatchOneSCL(): Spellm_MatchList() failed with error %d.\n",
                                                  err) == 0)
                            CDispatcher_SendError2Router(matcher->cdispatcher, *matcher->text);
                    }
                } else {
                    if (mode == 1) {
                        if (Spellm_TwoListMatch_Step2(&matcher->multiList->twoListMatch, spellm, matcher->multiList->f16,
                                                      matcher->f32[3]) != 0) {
                            matcher->multiList->twoListMatch = 0;
                            CDispatcher_SendError2Router(matcher->cdispatcher,
                                                         "MatcherMatchOneSCL: Spellm_TwoListMatch_Step2() failed.");
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        }
                    }
                    if (mode == 2) {
                        if (Spellm_TwoListMatch_Step4(matcher->multiList->twoListMatch, spellm,
                                                      &matcher->multiList->pairs) != 0) {
                            CDispatcher_SendError2Router(matcher->cdispatcher,
                                                         "MatcherMatchOneSCL: Spellm_TwoListMatch_Step4() failed.");
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        }
                        matcher->multiList->twoListMatch = 0;
                    }
                }
            }
            if (ret == 1) {
                if ((rc = WriteResToBuffer(matcher, file, mode, section)) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher,
                                                 "MatcherMatchOneSCL: WriteResToBuffer() failed.");
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
            }
        }
    }
    if (data != 0 && file != 0 && SCLFile_IsShared(file) == 0) {
        internStarRec_PAL_free(data);
        data = 0;
    }
    if (file != 0 && matcher != 0)
        SCLFile_Close(name, &file, matcher->lists);
    return ret;
}
