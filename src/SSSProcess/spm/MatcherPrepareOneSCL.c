/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "scl.h"

char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int SCLFile_Open(const char *path, struct SCLFile **file, int *temporary, int *mode, int *section, void *lists,
                 void *cdispatcher) __asm__("FUN_0808306c");
int SCLFile_GetVersion(struct SCLFile *file, int *version) __asm__("FUN_08083030");
int SCLFile_Close(const char *name, struct SCLFile **file, void *lists) __asm__("FUN_08083314");
int SCLFile_GetTitle(struct SCLFile *file, char **title, int section) __asm__("FUN_08082f38");
int SCLFile_GetData(struct SCLFile *file, char **data, int *size, int section) __asm__("FUN_08083408");
int SCLFile_GetInlineData(struct SCLFile *file, char **data) __asm__("FUN_08083534");
int SCLFile_GetIndex(struct SCLFile *file, int **index, int *count) __asm__("FUN_08083654");
int SCLFile_GetEntries(struct SCLFile *file, int *entries) __asm__("FUN_080837d4");
int SCLFile_GetWordCount(struct SCLFile *file, int *words, int section) __asm__("FUN_08083898");
int SCLFile_GetCollation(struct SCLFile *file, char **collation, int section) __asm__("FUN_08083934");
int SCLFile_GetHeaderInfo(struct SCLFile *file, char *separator, char **language, char **encoding, char **country,
                          int section) __asm__("FUN_08083a48");
int SCLFile_GetMaxLength(struct SCLFile *file, int *length, int section) __asm__("FUN_08083c8c");
int SCLFile_GetMatchList(struct SCLFile *file, int *count, int **tags, int **versions,
                         char ***names) __asm__("FUN_08083d44");
int SCLList_Append(void *lists, struct SCL *scl) __asm__("FUN_0808401c");
int SCL_Create(struct SCL **out, const char *name) __asm__("FUN_080843ac");
int SCL_SetData(struct SCL *scl, char *data, int size) __asm__("FUN_08084480");
int SCL_SetF28(struct SCL *scl, int value) __asm__("FUN_080844dc");
int SCL_SetTitle(struct SCL *scl, const char *title) __asm__("FUN_08084500");
int SCL_SetConvertColumn(struct SCL *scl, const char *column) __asm__("FUN_0808457c");
int SCL_SetLanguage(struct SCL *scl, const char *language) __asm__("FUN_080845f8");
int SCL_SetCountry(struct SCL *scl, const char *country) __asm__("FUN_08084674");
int SCL_SetSeparator(struct SCL *scl, unsigned char separator) __asm__("FUN_080846ec");
int SCL_SetEncoding(struct SCL *scl, const char *encoding) __asm__("FUN_0808470c");
int SCL_SetF32(struct SCL *scl, int value) __asm__("FUN_08084788");
int SCL_SetF24(struct SCL *scl, int value) __asm__("FUN_080847d0");
int SCL_SetIndex(struct SCL *scl, int *index, int count) __asm__("FUN_080847f4");
int SCL_GetSize(struct SCL *scl, int *size) __asm__("FUN_08084a64");
int SPMMatch_TracerAddElem(struct SPMMatcher *matcher, const char *group, const char *name,
                           int value) __asm__("FUN_0807bad8");
int MatcherPrepare(struct SPMMatcher *matcher, const char *name, struct SCLFile *file, struct SCL **scl,
                   int section) __asm__("FUN_08078f34");
int MatcherPrepareOneSCL(struct SPMMatcher *matcher, const char *path, const char *name) __asm__("FUN_0807bb70");

extern char s_0814957c[], s_081495a8[], s_08148ed0[], s_08148ef8[], s_08148f50[], s_081495e0[], s_08149608[],
    s_08148f7c[], s_08149634[], s_0814966c[], s_08149698[], s_081496c4[], s_081496f0[], s_08149720[], s_08149750[],
    s_0814977c[], s_081497b0[], s_081497e4[], s_0814982c[], s_08149830[], s_08149864[], s_08149898[], s_081498a4[];

static inline int MatcherPrepare_Version2(struct SPMMatcher *matcher, const char *name, struct SCLFile *file,
                                          struct SCL **scl)
{
    int ret = 1;
    int *index = 0;
    int indexCount = 0;
    char *column = 0;
    char *title = 0;
    int entries = 0;
    int size = 0;
    char *data = 0;
    int maxLength = 0;
    char *language = 0;
    char *encoding = 0;
    char *country = 0;
    char separator = ';';

    if (matcher == 0 || file == 0 || name == 0) {
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
    } else if (SCLFile_GetData(file, &data, &size, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148ed0);
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
        internStarRec_PAL_free(data);
        data = 0;
    } else if (SCLFile_GetTitle(file, &title, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148ef8);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetHeaderInfo(file, &separator, &language, &encoding, &country, 0) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetMaxLength(file, &maxLength, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148f50);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetEntries(file, &entries) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_081495e0);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
        internStarRec_PAL_free(data);
        data = 0;
    } else if (SCLFile_GetIndex(file, &index, &indexCount) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149608);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
    } else if (SCLFile_GetCollation(file, &column, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148f7c);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        internStarRec_PAL_free(index);
        index = 0;
        ret = 0;
    }
    if (ret == 1 && matcher != 0) {
        if (matcher->state != 3) {
            if (matcher->abort == 1) {
                if (data != 0) {
                    internStarRec_PAL_free(data);
                    data = 0;
                }
                if (index != 0) {
                    internStarRec_PAL_free(index);
                    index = 0;
                }
            } else if (SCL_Create(scl, name) != 1) {
                matcher->state = 4;
                matcher->error = 6;
                if (index != 0) {
                    internStarRec_PAL_free(index);
                    index = 0;
                }
                internStarRec_PAL_free(data);
                data = 0;
                ret = 0;
            }
            if (ret == 1 && scl != 0) {
                if (*scl != 0) {
                    if (SCL_SetData(*scl, data, size) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        if (index != 0) {
                            internStarRec_PAL_free(index);
                            index = 0;
                        }
                        internStarRec_PAL_free(data);
                        data = 0;
                        ret = 0;
                    } else if (SCL_SetIndex(*scl, index, indexCount) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        if (index != 0) {
                            internStarRec_PAL_free(index);
                            index = 0;
                        }
                        internStarRec_PAL_free(data);
                        data = 0;
                        ret = 0;
                    } else if (SCL_SetConvertColumn(*scl, column) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetF24(*scl, entries) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetF32(*scl, maxLength) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetTitle(*scl, title) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetLanguage(*scl, language) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    }
                }
            }
        }
    }
    if (column != 0) {
        internStarRec_PAL_free(column);
        column = 0;
    }
    if (title != 0) {
        internStarRec_PAL_free(title);
        title = 0;
    }
    if (language != 0) {
        internStarRec_PAL_free(language);
        language = 0;
    }
    if (encoding != 0) {
        internStarRec_PAL_free(encoding);
        encoding = 0;
    }
    if (country != 0) {
        internStarRec_PAL_free(country);
        country = 0;
    }
    if (ret != 1 && scl != 0) {
        if (*scl != 0) {
            if (SCL_Free(scl) != 1)
                ret = 0;
        }
    }
    return ret;
}

static inline int MatcherPrepareSML(struct SPMMatcher *matcher, const char *name, struct SCLFile *file,
                                    struct SCL **scl)
{
    int ret = 1;
    int words = 0;
    char *column = 0;
    int size = 0;
    unsigned char *title = 0;
    char *data = 0;
    int entries = 0;
    int maxLength = 0;
    char *language = 0;
    char *encoding = 0;
    char *country = 0;
    char separator = ';';

    if (matcher == 0 || file == 0 || name == 0) {
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
    } else if (SCLFile_GetData(file, &data, &size, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_0814966c);
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
        internStarRec_PAL_free(data);
        data = 0;
    } else if (SCLFile_GetTitle(file, (char **)&title, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149698);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetHeaderInfo(file, &separator, &language, &encoding, &country, 0) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetMaxLength(file, &maxLength, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_081496c4);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetWordCount(file, &words, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_081496f0);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetCollation(file, &column, 0) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149720);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetEntries(file, &entries) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08149750);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    }
    if (ret == 1 && matcher != 0) {
        if (matcher->state != 3) {
            if (matcher->abort == 1) {
                if (data != 0) {
                    internStarRec_PAL_free(data);
                    data = 0;
                }
            } else if (SCL_Create(scl, name) != 1) {
                matcher->state = 4;
                matcher->error = 6;
                internStarRec_PAL_free(data);
                data = 0;
                ret = 0;
            }
            if (ret == 1 && scl != 0) {
                if (*scl != 0) {
                    if (SCL_SetData(*scl, data, size) != 1 || SCL_SetF28(*scl, words) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        internStarRec_PAL_free(data);
                        data = 0;
                        ret = 0;
                    } else if (SCL_SetConvertColumn(*scl, column) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetF32(*scl, maxLength) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetF24(*scl, entries) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetTitle(*scl, (const char *)title) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetLanguage(*scl, language) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetEncoding(*scl, encoding) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetSeparator(*scl, separator) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if (SCL_SetCountry(*scl, country) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    }
                }
            }
        }
    }
    if (column != 0) {
        internStarRec_PAL_free(column);
        column = 0;
    }
    if (title != 0) {
        internStarRec_PAL_free(title);
        title = 0;
    }
    if (language != 0) {
        internStarRec_PAL_free(language);
        language = 0;
    }
    if (encoding != 0) {
        internStarRec_PAL_free(encoding);
        encoding = 0;
    }
    if (country != 0) {
        internStarRec_PAL_free(country);
        country = 0;
    }
    if (ret != 1 && scl != 0) {
        if (*scl != 0) {
            if (SCL_Free(scl) != 1)
                ret = 0;
        }
    }
    return ret;
}

static inline int MatcherPrepare2LCS(struct SPMMatcher *matcher, const char *name, struct SCLFile *file,
                                     struct SCL **scls, int *count)
{
    int ret = 1;
    int i = 0;
    int *tags = 0;
    int *versions = 0;
    char **names = 0;

    if (matcher == 0 || file == 0 || name == 0) {
        ret = 0;
    } else if (matcher->multiList != 0) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_081497e4);
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if ((matcher->multiList = internStarRec_PAL_malloc(sizeof(struct SPMMultiList))) == 0) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (SCLFile_GetMatchList(file, &matcher->multiList->count, &tags, &versions, &names) != 1) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if ((matcher->multiList->names = internStarRec_PAL_malloc(matcher->multiList->count * sizeof(char *))) == 0) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if ((matcher->multiList->name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1)) == 0) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (StarRec_PAL_strcpy(matcher->multiList->name, name) == 0) {
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else {
        matcher->multiList->twoListMatch = 0;
        matcher->multiList->spellm = 0;
        matcher->multiList->pairs = 0;
        *count = matcher->multiList->count - 1;
        for (i = 0; i < matcher->multiList->count; i++) {
            if ((matcher->multiList->names[i] =
                     internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + StarRec_PAL_strlen(names[i]) + 3)) == 0) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (StarRec_PAL_strcpy(matcher->multiList->names[i], name) == 0) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (StarRec_PAL_strcat(matcher->multiList->names[i], s_0814982c) == 0) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (StarRec_PAL_strcat(matcher->multiList->names[i], names[i]) == 0) {
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (i == 0) {
                if (SCLFile_GetInlineData(file, (char **)&matcher->multiList->f16) != 1) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
            } else if (MatcherPrepare(matcher, matcher->multiList->names[i], file, &scls[i - 1], i) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149830);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            }
        }
    }
    return ret;
}

int MatcherPrepareOneSCL(struct SPMMatcher *matcher, const char *path, const char *name)
{
    int ret = 1;
    struct SCLFile *file = 0;
    int temporary = 0;
    int res = 0;
    struct SCL *scls[2] = {0, 0};
    int mode = 0;
    int section = 0;
    int count = 1;
    int size = 0;
    int n = 0;
    int version;

    if (matcher == 0 || path == 0 || name == 0) {
        ret = 0;
    } else {
        if (SCLFile_Open(path, &file, &temporary, &mode, &section, matcher->lists, matcher->cdispatcher) == 0) {
            CDispatcher_SendError2Router(matcher->cdispatcher, s_0814957c);
            if (matcher->state != 4) {
                matcher->state = 4;
                matcher->error = 6;
            }
            ret = 0;
        } else if (temporary == 1) {
            matcher->state = 4;
            matcher->error = 6;
            CDispatcher_SendError2Router(matcher->cdispatcher, s_081495a8);
            ret = 0;
        } else if (matcher->abort == 1) {
            matcher->state = 3;
            matcher->error = 3;
        } else if (SCLFile_GetVersion(file, &version) != 1) {
            matcher->state = 4;
            matcher->error = 6;
        } else {
            switch (version) {
            case 2:
                if (MatcherPrepare_Version2(matcher, name, file, scls) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149634);
                    ret = 0;
                }
                break;
            case 3:
                if (MatcherPrepareSML(matcher, name, file, scls) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_0814977c);
                    ret = 0;
                }
                break;
            case 4:
                if (MatcherPrepare(matcher, name, file, scls, section) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_081497b0);
                    ret = 0;
                }
                break;
            case 5:
                if (MatcherPrepare2LCS(matcher, name, file, scls, &count) != 1) {
                    CDispatcher_SendError2Router(matcher->cdispatcher, s_08149864);
                    ret = 0;
                }
                break;
            default:
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
                break;
            }
        }
        if (ret == 1) {
            for (section = 0; section < count; section++) {
                if (SCL_GetSize(scls[section], &size) != 1) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                }
                if (ret == 1 && matcher->abort == 0) {
                    n = SPMMatch_TracerAddElem(matcher, s_08149898, name, size);
                    if (n == 4 || n == 5) {
                        CDispatcher_SendError2Router(matcher->cdispatcher, s_081498a4);
                        matcher->state = 4;
                        matcher->error = 5;
                        ret = 0;
                    } else if (n != 0) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    } else if ((res = SCLList_Append(matcher->lists, scls[section])) != 1) {
                        matcher->state = 4;
                        matcher->error = 6;
                        ret = 0;
                    }
                } else {
                    if (scls[section] == 0) {
                        if (SCL_Free(&scls[section]) != 1) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        }
                    }
                    if (matcher->abort == 1) {
                        matcher->state = 3;
                        matcher->error = 3;
                    }
                }
            }
        }
    }
    if (file != 0 && matcher != 0)
        SCLFile_Close(name, &file, matcher->lists);
    return ret;
}
