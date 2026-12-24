/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

struct SCL;
int StarRecSML_GetHeaderInformation(void *sml, int *version, int *entries, char **language,
                                    char **encoding, char **region);
int StarRecSML_GetSeparator(void *sml, char *separator);
int StarRec_IoFileInit(void **file, const char *name, int mode, int flags);
int StarRec_IoFileClose(void **file);
int StarRec_IoSeek(void *io, int off, int whence);
int StarRec_IoTell(void *io, int *pos);
int StarRec_BStrOpenEx(void **bstr, void *io, int mode, int tag, int version, int flags);
int StarRec_BStrStartBlock(void *bstr, int tag);
int StarRec_BStrEndBlock(void *bstr);
int StarRec_BStrClose(void **bstr);
int StarRec_BStrWriteInt32(void *bstr, int value);
int StarRec_BStrWriteInt8Array(void *bstr, const void *data, int size);
int StarRec_BStrWriteString8(void *bstr, const char *str);
int StarRec_BStrWriteChar(void *bstr, char c);
int StarRec_Crc32Calc(const void *data, int size);
int StarRec_PAL_strlen(const char *s);
int SCLList_Append(void *list, struct SCL *scl) __asm__("FUN_0808401c");

struct SPMMsg;
int StarRec_IoFileCRCInit(void **file, const char *name, int mode, int flags);
int StarRec_Base64Decode(const char *text, int len, void *data, int *size);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned size);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int StarRecSML_OpenEx(void **sml, void *io, int mode, int flags);
int StarRecSML_Close(void *sml);
int StarRecSML_CheckNextLine(void *sml);
int StarRecSML_GetStreamPos(void *sml, unsigned *pos);
int StarRecSML_GetColumnScripts(void *sml, const char *column, const char ***scripts, int *count);
int StarRecSML_GetColumnDefByName(void *sml, const char *column, int *index, int *multiple);
int StarRecSML_GetColumnDataByIndex(void *sml, int column, char **data, int *size);
int StarRecSML_GetColumnSubentriesByIndex(void *sml, const char *name, int column, char ***entries, unsigned *count,
                                          int phonetic);
int Spellm_BiCompressFinish(void *spellm, char **data, int *size, int mode, int flags,
                            int stored) __asm__("FUN_080cda00");
int Spellm_BiCompressScripts(void *spellm, const char **scripts, int count) __asm__("FUN_080d2484");
int Spellm_Abort(void *spellm) __asm__("FUN_080d35fc");
int Spellm_BiCompressEntry(void *spellm, const char *entry, int flags, const void *data,
                           int size) __asm__("FUN_080d4250");
int Spellm_SetParam(void *spellm, int param, int index, int value) __asm__("FUN_080d45d0");
int Spellm_GetParam(void *spellm, int param, int *value) __asm__("FUN_080d4cfc");
int Spellm_FreeOutput(char *data) __asm__("FUN_080d9790");
int SPMConvert_BiCompressEntryError(struct SPMConverter *conv, int error, const char *entry) __asm__("FUN_080758d8");
int SPMConvert_CheckNextLineError(struct SPMConverter *conv, int error, int *more) __asm__("FUN_080759f4");
int SPMConvert_SetAbortFlag(struct SPMConverter *conv, int flag) __asm__("FUN_080758a8");
int SetLanguage2SCL(struct SPMConverter *conv) __asm__("FUN_08075ac8");
int SPMConvert_ResetAbort(struct SPMConverter *conv) __asm__("FUN_08075bd0");
int SPMTrace_DeleteElem(struct SPMConverter *conv, const char *group, const char *name) __asm__("FUN_08075c2c");
int SPMMsgGetStringParam(const char *name, struct SPMMsg *msg, char **str) __asm__("FUN_08081384");
int SPMMsgGetIntParam(const char *name, struct SPMMsg *msg, int *value) __asm__("FUN_08081724");
int SCLList_Delete(void *lists, const char *name) __asm__("FUN_080842a8");
int ConverterConvert(struct SPMConverter *conv, struct SPMMsg *msg) __asm__("FUN_08076b94");

int Spellm_GetDataInfo(const char *data, int *count, unsigned int *length) __asm__("FUN_080d27b8");
int SPMTrace_AddElem(struct SPMConverter *conv, const char *group, const char *name, int size) __asm__("FUN_08075cb8");
int SCL_Free(struct SCL **scl) __asm__("FUN_08083e00");
int SCL_Create(struct SCL **out, const char *name) __asm__("FUN_080843ac");
int SCL_SetData(struct SCL *scl, const char *data, int size) __asm__("FUN_08084480");
int SCL_SetTitle(struct SCL *scl, const char *title) __asm__("FUN_08084500");
int SCL_SetConvertColumn(struct SCL *scl, const char *column) __asm__("FUN_0808457c");
int SCL_SetLanguage(struct SCL *scl, const char *language) __asm__("FUN_080845f8");
int SCL_SetCountry(struct SCL *scl, const char *region) __asm__("FUN_08084674");
int SCL_SetSeparator(struct SCL *scl, unsigned char separator) __asm__("FUN_080846ec");
int SCL_SetEncoding(struct SCL *scl, const char *encoding) __asm__("FUN_0808470c");
int SCL_SetF32(struct SCL *scl, int value) __asm__("FUN_08084788");
int SCL_SetF20(struct SCL *scl, int value) __asm__("FUN_080847ac");
int SCL_SetF24(struct SCL *scl, int value) __asm__("FUN_080847d0");
int SCL_SetF28(struct SCL *scl, int value) __asm__("FUN_080844dc");
int SCL_GetSize(struct SCL *scl, int *size) __asm__("FUN_08084a64");

int StoreDBIDSCL(struct SPMConverter *conv, const char *name, const char *file, const char *title,
                 const char *language, const char *data, int size) __asm__("FUN_08075d4c");
int StoreSCL(struct SPMConverter *conv, const char *name, const char *file, const char *title,
             const char *language, const char *data, int size) __asm__("FUN_080764e0");

static inline int StoreDBIDSCLBinStream(struct SPMConverter *conv, const char *name, const char *file,
                                        const char *title, const char *language, const char *data, int size,
                                        unsigned int lines, int words)
{
    int err = 0;
    int crc = 0;
    int pos = 0;
    void *io = 0;
    void *bstr = 0;
    int entries = 0;
    int version = 0;
    char *smlLanguage = 0;
    char *region = 0;
    char *encoding = 0;
    char separator = ';';
    int ret = 1;
    int n;

    if (conv == 0 || name == 0 || language == 0 || data == 0 || file == 0 || size == 0 || title == 0 || words <= 0) {
        ret = 6;
    } else if ((err = StarRec_IoFileInit(&io, file, 5, 0)) != 0) {
        if (dynstring_reset(conv->text) == 0
            && dynstring_append(conv->text, "StoreDBIDSCLBinStream(): StarRec_IoFileInit(%s) failed.\n", file) == 0)
            CDispatcher_SendError2Router(conv->cdispatcher, conv->text->str);
        ret = 6;
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &smlLanguage, &encoding, &region) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreDBIDSCLBinStream(): StarRecSML_GetHeaderInformation() failed");
        ret = 6;
    } else if (StarRecSML_GetSeparator(conv->sml, &separator) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreDBIDSCLBinStream(): StarRecSML_GetSeparator() failed");
        ret = 6;
    }
    if (ret == 1 && err == 0 && conv != 0) {
        if (StarRec_BStrOpenEx(&bstr, io, 1, 0x53434c53, 4, 1) != 0) {
            ret = 6;
        } else if (StarRec_BStrStartBlock(bstr, 0x53434c20) != 0) {
            ret = 6;
        } else {
            crc = StarRec_Crc32Calc(data, size);
        }
        if (ret == 1) {
            if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt8Array(bstr, data, size) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            if (StarRec_BStrStartBlock(bstr, 0x534d4c20) != 0) {
                ret = 6;
            } else if ((n = StarRec_PAL_strlen(title)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(title, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, title) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if ((n = StarRec_PAL_strlen(language)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(language, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, language) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if ((n = StarRec_PAL_strlen(encoding)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(encoding, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, encoding) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            n = StarRec_Crc32Calc(&separator, 1);
            if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteChar(bstr, separator) != 0) {
                ret = 6;
            }
        }
        if (ret == 1 && region != 0) {
            if ((n = StarRec_PAL_strlen(region)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(region, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, region) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&lines, sizeof(lines));
            if (StarRec_BStrStartBlock(bstr, 0x4d4c454e) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, lines) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&words, sizeof(words));
            if (StarRec_BStrStartBlock(bstr, 0x57434e54) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, words) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            n = StarRec_PAL_strlen(conv->convertColumn);
            crc = StarRec_Crc32Calc(conv->convertColumn, n);
            if (StarRec_BStrStartBlock(bstr, 0x4d434f4c) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteString8(bstr, conv->convertColumn) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&conv->dbid, sizeof(conv->dbid));
            if (StarRec_BStrStartBlock(bstr, 0x44424944) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, conv->dbid) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (bstr != 0 && StarRec_BStrClose(&bstr) != 0)
            ret = 6;
        if (ret == 1 && conv != 0) {
            if (StarRec_IoSeek(io, 0, 2) != 0 || StarRec_IoTell(io, &pos) != 0) {
                ret = 6;
            } else {
                n = SPMTrace_AddElem(conv, "SCL_Persistent", name, pos);
                if (n == 4 || n == 5) {
                    ret = 5;
                    CDispatcher_SendError2Router(conv->cdispatcher, "StoreDBIDSCLBinStream(): tracer limits exceeded.");
                } else if (n != 0) {
                    ret = 6;
                }
            }
        }
    }
    if (io != 0 && conv != 0 && StarRec_IoFileClose(&io) != 0) {
        ret = 6;
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreDBIDSCLBinStream(): StarRec_IoFileClose() failed");
    }
    return ret;
}

int StoreDBIDSCL(struct SPMConverter *conv, const char *name, const char *file, const char *title,
                 const char *language, const char *data, int size)
{
    int err = 0;
    int ret = 1;
    int words = 0;
    unsigned int lines = 0;
    int bytes = 0;
    struct SCL *scl = 0;
    char separator = ';';
    int entries = 0;
    int version = 0;
    char *smlLanguage = 0;
    char *region = 0;
    char *encoding = 0;

    if (conv == 0 || name == 0 || language == 0 || data == 0 || size == 0 || title == 0 || file == 0
        || Spellm_GetDataInfo(data, &words, &lines) != 0) {
        ret = 6;
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &smlLanguage, &encoding, &region) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCLBinStream(): StarRecSML_GetHeaderInformation() failed");
        ret = 6;
    } else if (StarRecSML_GetSeparator(conv->sml, &separator) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCLBinStream(): StarRecSML_GetSeparator() failed");
        ret = 6;
    } else if (conv->store != 2) {
        ret = StoreDBIDSCLBinStream(conv, name, file, title, language, data, size, lines, words);
    } else {
        if (SCL_Create(&scl, name) != 1) {
            ret = 6;
        } else if (SCL_SetData(scl, data, size) != 1) {
            ret = 6;
        } else if (SCL_SetF20(scl, conv->dbid) != 1) {
            ret = 6;
        } else if (SCL_SetConvertColumn(scl, conv->convertColumn) != 1) {
            ret = 6;
        } else if (SCL_SetF24(scl, words) != 1) {
            ret = 6;
        } else if (SCL_SetF32(scl, lines) != 1) {
            ret = 6;
        } else if (SCL_SetTitle(scl, title) != 1) {
            ret = 6;
        } else if (SCL_SetLanguage(scl, language) != 1) {
            ret = 6;
        } else if (SCL_SetCountry(scl, region) != 1) {
            ret = 6;
        } else if (SCL_SetEncoding(scl, encoding) != 1) {
            ret = 6;
        } else if (SCL_SetSeparator(scl, separator) != 1) {
            ret = 6;
        } else if (SCL_GetSize(scl, &bytes) != 1) {
            ret = 6;
        } else {
            err = SPMTrace_AddElem(conv, "SCL_Temp", name, bytes);
            if (err == 4 || err == 5) {
                CDispatcher_SendError2Router(conv->cdispatcher, "StoreDBIDSCL(): tracer limits exceeded.");
                ret = 5;
            } else if (err != 0 || SCLList_Append(conv->lists, scl) != 1) {
                ret = 6;
            }
        }
    }
    if (ret != 1 && scl != 0)
        SCL_Free(&scl);
    return ret;
}

static inline int StoreSCLBinStream(struct SPMConverter *conv, const char *name, const char *file,
                                    const char *title, const char *language, const char *data, int size,
                                    unsigned int lines, int words)
{
    int err = 0;
    int crc = 0;
    void *io = 0;
    int pos = 0;
    void *bstr = 0;
    int entries = 0;
    int version = 0;
    char *smlLanguage = 0;
    char *region = 0;
    char *encoding = 0;
    char separator = ';';
    int ret = 1;
    int n;

    if (conv == 0 || name == 0 || language == 0 || data == 0 || file == 0 || size == 0 || title == 0 || words == 0) {
        ret = 6;
    } else if ((err = StarRec_IoFileInit(&io, file, 5, 0)) != 0) {
        if (dynstring_reset(conv->text) == 0
            && dynstring_append(conv->text, "StoreSCLBinStream(): StarRec_IoFileInit(%s) failed.\n", file) == 0)
            CDispatcher_SendError2Router(conv->cdispatcher, conv->text->str);
        ret = 6;
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &smlLanguage, &encoding, &region) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCLBinStream(): StarRecSML_GetHeaderInformation() failed");
        ret = 6;
    } else if (StarRecSML_GetSeparator(conv->sml, &separator) != 0) {
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCLBinStream(): StarRecSML_GetSeparator() failed");
        ret = 6;
    }
    if (ret == 1 && err == 0 && conv != 0) {
        if (StarRec_BStrOpenEx(&bstr, io, 1, 0x53434c53, 3, 1) != 0) {
            ret = 6;
        } else if (StarRec_BStrStartBlock(bstr, 0x53434c20) != 0) {
            ret = 6;
        } else {
            crc = StarRec_Crc32Calc(data, size);
        }
        if (ret == 1) {
            if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt8Array(bstr, data, size) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            if (StarRec_BStrStartBlock(bstr, 0x534d4c20) != 0) {
                ret = 6;
            } else if ((n = StarRec_PAL_strlen(title)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(title, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, title) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if ((n = StarRec_PAL_strlen(language)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(language, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, language) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if ((n = StarRec_PAL_strlen(encoding)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(encoding, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, encoding) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            n = StarRec_Crc32Calc(&separator, 1);
            if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteChar(bstr, separator) != 0) {
                ret = 6;
            }
        }
        if (ret == 1 && region != 0) {
            if ((n = StarRec_PAL_strlen(region)) == 0) {
                ret = 6;
            } else {
                n = StarRec_Crc32Calc(region, n);
                if (StarRec_BStrWriteInt32(bstr, n) != 0) {
                    ret = 6;
                } else if (StarRec_BStrWriteString8(bstr, region) != 0) {
                    ret = 6;
                }
            }
        }
        if (ret == 1) {
            if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&lines, sizeof(lines));
            if (StarRec_BStrStartBlock(bstr, 0x4d4c454e) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, lines) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&words, sizeof(words));
            if (StarRec_BStrStartBlock(bstr, 0x57434e54) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, words) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            n = StarRec_PAL_strlen(conv->convertColumn);
            crc = StarRec_Crc32Calc(conv->convertColumn, n);
            if (StarRec_BStrStartBlock(bstr, 0x4d434f4c) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteString8(bstr, conv->convertColumn) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (ret == 1) {
            crc = StarRec_Crc32Calc(&conv->smlSize, sizeof(conv->smlSize));
            if (StarRec_BStrStartBlock(bstr, 0x534d4c53) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, crc) != 0) {
                ret = 6;
            } else if (StarRec_BStrWriteInt32(bstr, conv->smlSize) != 0) {
                ret = 6;
            } else if (StarRec_BStrEndBlock(bstr) != 0) {
                ret = 6;
            }
        }
        if (bstr != 0 && StarRec_BStrClose(&bstr) != 0)
            ret = 6;
        if (ret == 1 && conv != 0) {
            if (StarRec_IoSeek(io, 0, 2) != 0 || StarRec_IoTell(io, &pos) != 0) {
                ret = 6;
            } else {
                n = SPMTrace_AddElem(conv, "SCL_Persistent", name, pos);
                if (n == 4 || n == 5) {
                    ret = 5;
                    CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCL(): tracer limits exceeded.");
                } else if (n != 0) {
                    ret = 6;
                }
            }
        }
    }
    if (io != 0 && conv != 0 && StarRec_IoFileClose(&io) != 0) {
        ret = 6;
        CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCLBinStream(): StarRec_IoFileClose() failed");
    }
    return ret;
}

int StoreSCL(struct SPMConverter *conv, const char *name, const char *file, const char *title,
             const char *language, const char *data, int size)
{
    int err = 0;
    int ret = 1;
    struct SCL *scl = 0;
    int words = 0;
    unsigned int lines = 0;
    int bytes = 0;

    if (conv == 0 || name == 0 || language == 0 || data == 0 || size == 0 || title == 0 || file == 0) {
        ret = 6;
    } else if (Spellm_GetDataInfo(data, &words, &lines) != 0) {
        ret = 6;
    } else if (conv->store != 2) {
        ret = StoreSCLBinStream(conv, name, file, title, language, data, size, lines, words);
    } else {
        if (SCL_Create(&scl, name) != 1) {
            ret = 6;
        } else if (SCL_SetData(scl, data, size) != 1) {
            ret = 6;
        } else if (SCL_SetF28(scl, words) != 1) {
            ret = 6;
        } else if (SCL_SetConvertColumn(scl, conv->convertColumn) != 1) {
            ret = 6;
        } else if (SCL_SetF24(scl, conv->smlSize) != 1) {
            ret = 6;
        } else if (SCL_SetF32(scl, lines) != 1) {
            ret = 6;
        } else if (SCL_SetTitle(scl, title) != 1) {
            ret = 6;
        } else if (SCL_SetLanguage(scl, language) != 1) {
            ret = 6;
        } else if (SCL_GetSize(scl, &bytes) != 1) {
            ret = 6;
        } else {
            err = SPMTrace_AddElem(conv, "SCL_Temp", name, bytes);
            if (err == 4 || err == 5) {
                CDispatcher_SendError2Router(conv->cdispatcher, "StoreSCL(): tracer limits exceeded.");
                ret = 5;
            } else if (err != 0 || SCLList_Append(conv->lists, scl) != 1) {
                ret = 6;
            }
        }
    }
    if (ret != 1 && scl != 0)
        SCL_Free(&scl);
    return ret;
}

static inline int isOpen(const struct SPMConverter *conv)
{
    return conv != 0;
}

static inline int OpenSMLFile(struct SPMConverter *conv, const char *path, char **language)
{
    int err = 0;
    int ret = 1;
    int version = 0;
    int entries = 0;
    char *smlLanguage = 0;
    char *encoding = 0;
    char *region = 0;
    int column = 0;
    int multiple = 0;
    char *text = 0;

    if (path != 0 && language != 0 && conv != 0) {
        if ((err = StarRec_IoFileCRCInit(&conv->io, path, 1, 2)) != 0) {
            if (dynstring_reset(conv->text) == 0 && dynstring_append(conv->text, "OpenSMLFile(): StarRec_IoFileCRCInit(%s) failed.\n", path) == 0)
                CDispatcher_SendError2Router(conv->cdispatcher, conv->text->str);
            ret = 0;
        } else if ((err = StarRec_IoSeek(conv->io, 0, 2)) != 0) {
            ret = 0;
        } else if ((err = StarRec_IoTell(conv->io, &conv->smlSize)) != 0) {
            ret = 0;
        } else if ((err = StarRec_IoSeek(conv->io, 0, 0)) != 0) {
            ret = 0;
        } else if ((err = StarRecSML_OpenEx(&conv->sml, conv->io, 0, 1)) != 0) {
            CDispatcher_SendError2Router(conv->cdispatcher, "OpenSMLFile(): StarRecSML_OpenEx() failed.");
            StarRec_IoFileClose(&conv->io);
            conv->io = 0;
            conv->sml = 0;
            ret = 0;
        } else {
            if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &smlLanguage, &encoding, &region) == 0) {
                *language = smlLanguage;
                err = StarRecSML_CheckNextLine(conv->sml);
                if (err != 0) {
                    if (err == 1)
                        CDispatcher_SendError2Router(conv->cdispatcher, "OpenSMLFile(): empty SML file.");
                    else
                        CDispatcher_SendError2Router(conv->cdispatcher, "OpenSMLFile(): StarRecSML_CheckNextLine() failed.");
                    ret = 0;
                } else {
                    err = StarRecSML_GetColumnDefByName(conv->sml, "DBID", &column, &multiple);
                    if (err == 10) {
                        conv->hasDbid = 0;
                    } else if (err == 0) {
                        conv->hasDbid = 1;
                        conv->dbid = -1;
                        if (StarRecSML_GetColumnDataByIndex(conv->sml, column, &text, &conv->dbid) != 0 || text == 0) {
                            ret = 0;
                            conv->dbid = 0;
                        }
                    } else {
                        ret = 0;
                    }
                }
            } else {
                ret = 0;
            }
            if (ret == 1 && conv->hasDbid == 1 && StarRec_PAL_strcmp("DBID", conv->convertColumn) == 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "OpenSMLFile(): Can't convert the DBID column");
                ret = 0;
            }
            if (ret == 0) {
                StarRecSML_Close(conv->sml);
                StarRec_IoFileClose(&conv->io);
                conv->sml = 0;
            }
        }
    } else {
        ret = 0;
    }
    return ret;
}

static inline int SetP2P(struct SPMConverter *conv, int *p2p)
{
    int err = 0;
    int ret = 1;
    int column = 0;
    int multiple = 0;

    if (conv == 0) {
        ret = 0;
    } else {
        *p2p = 0;
        if (StarRec_PAL_strcmp(conv->convertColumn, "Pseudo") == 0) {
            err = StarRecSML_GetColumnDefByName(conv->sml, "Pseudo", &column, &multiple);
            if (err == 10) {
                if (StarRecSML_GetColumnDefByName(conv->sml, "Pho", &column, &multiple) != 0) {
                    ret = 0;
                } else if (conv->scl == 0) {
                    CDispatcher_SendError2Router(conv->cdispatcher, "SetP2P(): P2P required but no matrix is set.");
                    ret = 0;
                } else if (Spellm_SetParam(conv->spellm, 21, 0, 1) != 0) {
                    ret = 0;
                } else {
                    conv->convertColumn = "Pho";
                    *p2p = 1;
                    conv->p2p = 1;
                }
            } else if (err != 0) {
                ret = 0;
            }
        } else if (StarRec_PAL_strcmp(conv->convertColumn, "Pho") == 0 ||
                   StarRec_PAL_strncmp(conv->convertColumn, "Pho_", StarRec_PAL_strlen("Pho_")) == 0) {
            if (StarRecSML_GetColumnDefByName(conv->sml, conv->convertColumn, &column, &multiple) != 0) {
                ret = 0;
            } else if (conv->scl == 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "SetP2P(): P2P required but no matrix is set.");
                ret = 0;
            } else if (Spellm_SetParam(conv->spellm, 21, 0, 1) != 0) {
                ret = 0;
            } else {
                *p2p = 1;
                conv->p2p = 1;
            }
        }
    }
    return ret;
}

static inline int CreateDBIDSCL(struct SPMConverter *conv, int *size, char **data)
{
    unsigned i = 0;
    char **names = 0;
    unsigned count = 0;
    unsigned line = 0;
    int column = 0;
    int multiple = 0;
    int dbidColumn = 0;
    int dbidMultiple = 0;
    int ret = 1;
    int first = 1;
    char *text = 0;
    int textSize = 0;
    int bufSize = 0;
    char *buf = 0;
    int scriptCount = 0;
    int more = 1;
    const char **scripts = 0;
    int isDigits = 0;
    int entries = 0;
    int phonetic = 0;
    int err = 0;
    int mode = 0;
    int stored = 0;
    int valid = 1;

    if (conv == 0) {
        ret = 0;
    } else if (StarRecSML_GetColumnScripts(conv->sml, conv->convertColumn, &scripts, &scriptCount) != 0) {
        ret = 0;
    } else if (StarRecSML_GetColumnDefByName(conv->sml, conv->convertColumn, &column, &multiple) != 0) {
        ret = 0;
    } else if (StarRecSML_GetColumnDefByName(conv->sml, "DBID", &dbidColumn, &dbidMultiple) != 0) {
        ret = 0;
    }
    if (ret == 1 && conv != 0 && scriptCount != 0) {
        if (conv->scl != 0) {
            if (Spellm_GetParam(conv->spellm, 30, &isDigits) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_GetParam(SPMPI_MATRIX_NR_IS_DIGITS) failed.");
                ret = 0;
            } else if (isDigits == 1) {
                if (Spellm_BiCompressScripts(conv->spellm, scripts, scriptCount) != 0) {
                    CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_BiCompressScripts() failed.");
                    ret = 0;
                }
            }
        } else if (StarRec_PAL_strcmp("Pseudo", conv->convertColumn) != 0) {
            if (Spellm_BiCompressScripts(conv->spellm, scripts, scriptCount) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_BiCompressScripts() failed.");
                ret = 0;
            }
        }
    }
    if (ret == 1 && conv != 0) {
        ret = SetLanguage2SCL(conv);
        if (StarRec_PAL_strcmp(conv->convertColumn, "Pseudo") == 0 ||
            StarRec_PAL_strcmp(conv->convertColumn, "Pho") == 0 ||
            StarRec_PAL_strncmp(conv->convertColumn, "Pho_", StarRec_PAL_strlen("Pho_")) == 0)
            phonetic = 1;
    }
    while (line != 1 && ret == 1 && conv != 0 && conv->state != 3) {
        textSize = -1;
        if (StarRecSML_GetColumnDataByIndex(conv->sml, dbidColumn, &text, &textSize) != 0 || text == 0) {
            ret = 0;
        } else if (StarRecSML_GetColumnSubentriesByIndex(conv->sml, conv->convertColumn, column, &names, &count,
                                                         phonetic) != 0) {
            if (multiple == 0)
                ret = 0;
        } else {
            if (first == 1) {
                first = 0;
                if (StarRec_Base64Decode(text, textSize - 1, 0, &conv->dbid) != 0) {
                    ret = 0;
                } else {
                    bufSize = conv->dbid;
                    buf = internStarRec_PAL_calloc(conv->dbid, 1);
                    if (buf == 0)
                        ret = 0;
                }
            }
            if (ret == 1) {
                if (StarRec_Base64Decode(text, textSize - 1, buf, &bufSize) != 0) {
                    if (conv->stopOnError == 0) {
                        CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): StarRec_Base64Decode() failed");
                        ret = 0;
                    } else {
                        CDispatcher_SendInfo2Router(conv->cdispatcher, "CreateDBIDSCL(): StarRecBase64_Decode() failed");
                    }
                }
            }
            for (i = 0; i < count && ret == 1 && valid == 1; i++) {
                err = Spellm_BiCompressEntry(conv->spellm, names[i], 0, buf, conv->dbid);
                if (err != 0)
                    ret = SPMConvert_BiCompressEntryError(conv, err, names[i]);
                else
                    entries++;
            }
        }
        if (ret == 1) {
            if (conv->abort == 1) {
                conv->state = 3;
                conv->error = 1;
                Spellm_Abort(conv->spellm);
            } else {
                more = 1;
                do {
                    if (line == 1)
                        break;
                    line = StarRecSML_CheckNextLine(conv->sml);
                    if (line <= 1)
                        more = 0;
                    else
                        ret = SPMConvert_CheckNextLineError(conv, line, &more);
                } while (more == 1 && ret == 1);
            }
        }
    }
    if (entries == 0) {
        if (conv != 0)
            CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): no entries to compress.");
        ret = 0;
    }
    if (line == 1 && ret == 1) {
        if (conv != 0 && conv->state != 3) {
            mode = conv->compression;
            if (mode == 2) {
                if (conv->store == 2)
                    mode = 0;
                else
                    mode = 1;
            }
            if (conv->store == 0)
                stored = 0;
            else
                stored = 1;
            err = Spellm_BiCompressFinish(conv->spellm, data, size, mode, conv->f100, stored);
            if (err != 0) {
                if (err == 10) {
                    conv->state = 3;
                    conv->error = 1;
                    Spellm_Abort(conv->spellm);
                } else {
                    CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_BiCompressFinish() failed.");
                    ret = 0;
                }
            }
        }
    }
    if (ret == 0 || (conv != 0 && conv->state == 3)) {
        if (data != 0 && *data != 0) {
            Spellm_FreeOutput(*data);
            *data = 0;
        }
    }
    if (ret == 0 && conv != 0) {
        if (conv->spellm != 0)
            Spellm_Abort(conv->spellm);
    }
    if (buf != 0)
        internStarRec_PAL_free(buf);
    return ret;
}

static inline int CreateSCL(struct SPMConverter *conv, int *size, char **data)
{
    unsigned pos = 0;
    unsigned i = 0;
    char **names = 0;
    unsigned count = 0;
    unsigned line = 0;
    int column = 0;
    int multiple = 0;
    int err = 0;
    int ret = 1;
    int scriptCount = 0;
    int more = 1;
    const char **scripts = 0;
    int entries = 0;
    int isDigits = 0;
    int phonetic = 0;
    int mode = 0;
    unsigned char bytes[4];

    if (conv == 0) {
        ret = 0;
    } else if (StarRecSML_GetColumnScripts(conv->sml, conv->convertColumn, &scripts, &scriptCount) != 0) {
        ret = 0;
    } else if (StarRecSML_GetColumnDefByName(conv->sml, conv->convertColumn, &column, &multiple) != 0) {
        ret = 0;
    }
    if (ret == 1 && conv != 0 && scriptCount != 0) {
        if (conv->scl != 0) {
            if (Spellm_GetParam(conv->spellm, 30, &isDigits) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_GetParam(SPMPI_MATRIX_NR_IS_DIGITS) failed.");
                ret = 0;
            } else if (isDigits == 1) {
                if (Spellm_BiCompressScripts(conv->spellm, scripts, scriptCount) != 0) {
                    CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_BiCompressScripts() failed.");
                    ret = 0;
                }
            }
        } else if (StarRec_PAL_strcmp("Pseudo", conv->convertColumn) != 0) {
            if (Spellm_BiCompressScripts(conv->spellm, scripts, scriptCount) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "CreateDBIDSCL(): Spellm_BiCompressScripts() failed.");
                ret = 0;
            }
        }
    }
    if (ret == 1 && conv != 0) {
        ret = SetLanguage2SCL(conv);
        if (StarRec_PAL_strcmp(conv->convertColumn, "Pseudo") == 0 ||
            StarRec_PAL_strcmp(conv->convertColumn, "Pho") == 0 ||
            StarRec_PAL_strncmp(conv->convertColumn, "Pho_", StarRec_PAL_strlen("Pho_")) == 0)
            phonetic = 1;
    }
    while (line != 1 && ret == 1 && conv != 0 && conv->state != 3) {
        if (StarRecSML_GetStreamPos(conv->sml, &pos) != 0) {
            ret = 0;
        } else if (StarRecSML_GetColumnSubentriesByIndex(conv->sml, conv->convertColumn, column, &names, &count,
                                                         phonetic) != 0) {
            if (multiple == 0)
                ret = 0;
        } else {
            for (i = 0; i < count && ret == 1; i++) {
                bytes[0] = pos >> 24;
                bytes[1] = pos >> 16;
                bytes[2] = pos >> 8;
                bytes[3] = pos;
                err = Spellm_BiCompressEntry(conv->spellm, names[i], 0, bytes, 4);
                if (err != 0)
                    ret = SPMConvert_BiCompressEntryError(conv, err, names[i]);
                else
                    entries++;
            }
        }
        if (ret == 1) {
            if (conv->abort == 1) {
                conv->state = 3;
                conv->error = 1;
                Spellm_Abort(conv->spellm);
            } else {
                more = 1;
                while (line != 1) {
                    line = StarRecSML_CheckNextLine(conv->sml);
                    if (line <= 1)
                        more = 0;
                    else
                        ret = SPMConvert_CheckNextLineError(conv, line, &more);
                    if (((ret == 1) & (more == 1)) == 0)
                        break;
                }
            }
        }
    }
    if (entries == 0) {
        if (conv != 0)
            CDispatcher_SendError2Router(conv->cdispatcher, "CreateSCL(): no entries to compress.");
        ret = 0;
    }
    if (line == 1 && ret == 1) {
        if (conv != 0 && conv->state != 3) {
            mode = conv->compression;
            if (mode == 2) {
                if (conv->store == 2)
                    mode = 0;
                else
                    mode = 1;
            }
            err = Spellm_BiCompressFinish(conv->spellm, data, size, mode, conv->f100, 0);
            if (err != 0) {
                if (err == 10) {
                    conv->state = 3;
                    conv->error = 1;
                    Spellm_Abort(conv->spellm);
                } else {
                    CDispatcher_SendError2Router(conv->cdispatcher, "CreateSCL(): Spellm_BiCompressFinish() failed.");
                    ret = 0;
                }
            }
        }
    }
    if (ret == 0 || (conv != 0 && conv->state == 3)) {
        if (data != 0 && *data != 0) {
            Spellm_FreeOutput(*data);
            *data = 0;
        }
    }
    if (ret == 0 && conv != 0) {
        if (conv->spellm != 0)
            Spellm_Abort(conv->spellm);
    }
    return ret;
}

int ConverterConvert(struct SPMConverter *conv, struct SPMMsg *msg)
{
    int ret = 1;
    char *name = 0;
    char *path = 0;
    char *title = 0;
    char *smlPath = 0;
    int size = 0;
    char *data = 0;
    char *language = 0;
    int p2p = 0;
    int err = 0;
    int deleted;

    if (conv == 0 || msg == 0) {
        if (conv != 0) {
            conv->state = 4;
            conv->error = 6;
        }
        ret = 0;
    } else {
        conv->state = 2;
    }
    if (isOpen(conv) & ret) {
        if (SPMMsgGetStringParam("convert_list", msg, &name) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (SPMMsgGetStringParam("convert_list_path", msg, &path) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (SPMMsgGetStringParam("convert_column", msg, &conv->convertColumn) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (SPMMsgGetIntParam("storage_type", msg, &conv->store) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if ((unsigned)conv->store > 2) {
            CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): unknown storage_type");
            conv->state = 4;
            conv->error = 4;
            ret = 0;
        } else if (SPMMsgGetStringParam("match_list", msg, &title) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (SPMMsgGetStringParam("match_list_path", msg, &smlPath) != 1) {
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        }
    }
    if (isOpen(conv) & ret) {
        if (OpenSMLFile(conv, smlPath, &language) == 0) {
            CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): OpenSMLFile() failed");
            conv->state = 4;
            conv->error = 4;
            ret = 0;
        } else if (SetP2P(conv, &p2p) != 1) {
            CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): SetP2P() failed");
            conv->state = 4;
            conv->error = 6;
            ret = 0;
        } else if (conv->hasDbid == 1) {
            if (CreateDBIDSCL(conv, &size, &data) != 1) {
                CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): CreateDBIDSCL() failed");
                conv->state = 4;
                conv->error = 6;
                ret = 0;
            }
        } else {
            if (CreateSCL(conv, &size, &data) != 1) {
                CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): CreateSCL() failed");
                conv->state = 4;
                conv->error = 6;
                ret = 0;
            }
        }
        if (ret == 1) {
            if (conv->abort != 1) {
                if (conv->p2p == 1)
                    conv->convertColumn = "Pseudo";
                if (StarRec_PAL_strncmp(conv->convertColumn, "Ortho_", StarRec_PAL_strlen("Ortho_")) == 0)
                    conv->convertColumn = "Ortho";
                if (conv->hasDbid == 1) {
                    err = StoreDBIDSCL(conv, name, path, title, language, data, size);
                    if (err != 1) {
                        CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): StoreSCL() failed");
                        conv->state = 4;
                        conv->error = err;
                        ret = 0;
                    }
                } else {
                    err = StoreSCL(conv, name, path, title, language, data, size);
                    if (err != 1) {
                        CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): StoreSCL() failed");
                        conv->state = 4;
                        conv->error = err;
                        ret = 0;
                    }
                }
            } else if (conv->state != 3) {
                conv->state = 3;
            }
        }
    }
    if (ret == 0 && conv->store != 2)
        StarRec_PAL_remove(path);
    if (conv != 0) {
        conv->hasDbid = 0;
        conv->dbid = 0;
        if (conv->store != 2 && data != 0) {
            internStarRec_PAL_free(data);
            data = 0;
            Spellm_FreeOutput(data);
            data = 0;
        }
        if (conv->sml != 0)
            StarRecSML_Close(conv->sml);
        if (conv->io != 0)
            StarRec_IoFileClose(&conv->io);
        if (ret == 1) {
            if (conv->abort == 1) {
                if (conv->state != 3) {
                    conv->state = 3;
                    conv->error = 1;
                    if (conv->store != 2) {
                        if (StarRec_PAL_remove(path) != 0) {
                            conv->state = 4;
                            conv->error = 6;
                            ret = 0;
                        } else {
                            deleted = SPMTrace_DeleteElem(conv, "SCL_Persistent", name);
                            if (deleted != 0 && deleted != 2) {
                                CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): TracerDeleteElem() failed");
                                conv->state = 4;
                                conv->error = 6;
                                ret = 0;
                            }
                        }
                    } else if (isOpen(conv) & ret) {
                        if (SCLList_Delete(conv->lists, name) != 1) {
                            CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): SPMSCLBuffDeleteElem() failed");
                            conv->state = 4;
                            conv->error = 6;
                            ret = 0;
                        } else {
                            deleted = SPMTrace_DeleteElem(conv, "SCL_Temp", name);
                            if (deleted != 0 && deleted != 2) {
                                CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): TracerDeleteElem() failed");
                                conv->state = 4;
                                conv->error = 6;
                                ret = 0;
                            }
                        }
                    }
                }
            } else {
                conv->state = 1;
                conv->error = 1;
            }
        }
        SPMConvert_SetAbortFlag(conv, 0);
        SPMConvert_ResetAbort(conv);
        if (p2p == 1) {
            if (Spellm_SetParam(conv->spellm, 21, 0, 0) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, "ConverterConvert(): Spellm_SetParam(P2P) failed");
                conv->state = 4;
                conv->error = 6;
                ret = 0;
            }
            conv->p2p = 0;
            conv->convertColumn = 0;
        }
    }
    return ret;
}
