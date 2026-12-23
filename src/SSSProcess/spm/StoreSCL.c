/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

struct SCL;
int StarRecSML_GetHeaderInformation(void *sml, int *version, int *entries, int *length, char **language, char **region);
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
    int length = 0;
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
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &length, &encoding, &region) != 0) {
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
    int length = 0;
    char *region = 0;
    char *encoding = 0;

    if (conv == 0 || name == 0 || language == 0 || data == 0 || size == 0 || title == 0 || file == 0
        || Spellm_GetDataInfo(data, &words, &lines) != 0) {
        ret = 6;
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &length, &encoding, &region) != 0) {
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
    int length = 0;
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
    } else if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &length, &encoding, &region) != 0) {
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
