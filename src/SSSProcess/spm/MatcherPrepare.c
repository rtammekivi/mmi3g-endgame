/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "scl.h"

int SCLFile_GetTitle(struct SCLFile *file, char **title, int section) __asm__("FUN_08082f38");
int SCLFile_GetData(struct SCLFile *file, char **data, int *size, int section) __asm__("FUN_08083408");
int SCLFile_GetDBIDSize(struct SCLFile *file, int *size, int section) __asm__("FUN_0808373c");
int SCLFile_GetCollation(struct SCLFile *file, char **collation, int section) __asm__("FUN_08083934");
int SCLFile_GetHeaderInfo(struct SCLFile *file, char *separator, char **language, char **encoding, char **country,
                          int section) __asm__("FUN_08083a48");
int SCLFile_GetMaxLength(struct SCLFile *file, int *length, int section) __asm__("FUN_08083c8c");
int SCL_Create(struct SCL **out, const char *name) __asm__("FUN_080843ac");
int SCL_SetData(struct SCL *scl, char *data, int size) __asm__("FUN_08084480");
int SCL_SetTitle(struct SCL *scl, const char *title) __asm__("FUN_08084500");
int SCL_SetConvertColumn(struct SCL *scl, const char *column) __asm__("FUN_0808457c");
int SCL_SetLanguage(struct SCL *scl, const char *language) __asm__("FUN_080845f8");
int SCL_SetCountry(struct SCL *scl, const char *country) __asm__("FUN_08084674");
int SCL_SetSeparator(struct SCL *scl, unsigned char separator) __asm__("FUN_080846ec");
int SCL_SetEncoding(struct SCL *scl, const char *encoding) __asm__("FUN_0808470c");
int SCL_SetF32(struct SCL *scl, int value) __asm__("FUN_08084788");
int SCL_SetF20(struct SCL *scl, int value) __asm__("FUN_080847ac");
int MatcherPrepare(struct SPMMatcher *matcher, const char *name, struct SCLFile *file, struct SCL **scl,
                   int section) __asm__("FUN_08078f34");

extern char s_08148ed0[], s_08148ef8[], s_08148f20[], s_08148f50[], s_08148f7c[], s_08148fa8[], s_08148fd0[],
    s_08149000[], s_08149030[], s_08149064[], s_0814909c[], s_081490d0[], s_08149108[], s_08149144[], s_0814917c[],
    s_081491b4[];

int MatcherPrepare(struct SPMMatcher *matcher, const char *name, struct SCLFile *file, struct SCL **scl, int section)
{
    int ret = 1;
    char *column = 0;
    int dbidSize = 0;
    char *title = 0;
    int size = 0;
    char *data = 0;
    int maxLength = 0;
    char *language = 0;
    char *encoding = 0;
    char *country = 0;
    char separator = ';';

    if (matcher == 0 || file == 0 || name == 0 || scl == 0) {
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
    } else if (SCLFile_GetData(file, &data, &size, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148ed0);
        matcher->state = 4;
        matcher->error = 6;
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 3;
        internStarRec_PAL_free(data);
        data = 0;
    } else if (SCLFile_GetTitle(file, &title, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148ef8);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetHeaderInfo(file, &separator, &language, &encoding, &country, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148f20);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetMaxLength(file, &maxLength, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148f50);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetCollation(file, &column, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148f7c);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
        ret = 0;
    } else if (SCLFile_GetDBIDSize(file, &dbidSize, section) != 1) {
        CDispatcher_SendError2Router(matcher->cdispatcher, s_08148fa8);
        matcher->state = 4;
        matcher->error = 6;
        internStarRec_PAL_free(data);
        data = 0;
    }
    if (ret == 1 && matcher != 0) {
        if (matcher->state != 3) {
            if (matcher->abort == 1) {
                if (data != 0) {
                    internStarRec_PAL_free(data);
                    data = 0;
                }
            } else if (SCL_Create(scl, name) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08148fd0);
                matcher->state = 4;
                matcher->error = 6;
                internStarRec_PAL_free(data);
                data = 0;
                ret = 0;
            }
            if (ret == 1 && scl != 0) {
                if (*scl != 0) {
            if (SCL_SetData(*scl, data, size) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149000);
                matcher->state = 4;
                matcher->error = 6;
                internStarRec_PAL_free(data);
                data = 0;
                ret = 0;
            } else if (SCL_SetF20(*scl, dbidSize) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149030);
                matcher->state = 4;
                matcher->error = 6;
                internStarRec_PAL_free(data);
                data = 0;
                ret = 0;
            } else if (SCL_SetConvertColumn(*scl, column) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149064);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetF32(*scl, maxLength) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814909c);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetTitle(*scl, title) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_081490d0);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetLanguage(*scl, language) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149108);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetEncoding(*scl, encoding) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_08149144);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetSeparator(*scl, separator) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814917c);
                matcher->state = 4;
                matcher->error = 6;
                ret = 0;
            } else if (SCL_SetCountry(*scl, country) != 1) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_081491b4);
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
