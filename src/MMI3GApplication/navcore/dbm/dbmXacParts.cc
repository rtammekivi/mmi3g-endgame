/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-cse-skip-blocks */
#include "dbmDatabase.h"
#include "dbmTrace.h"

enum {
    PART_NAMES = 0x1000000,
    PART_POIS = 0x2000000,
    PART_POSTCODES = 0x4000000,
    GROUP_PARTS = PART_NAMES | PART_POIS | PART_POSTCODES,
    GLOBAL_PART = 0x800000,
    FE_PARTS = 0x13fe,
    REQUIRED_PARTS = 0x13d2
};

extern const char s_loadParts[] __asm__("s_09897200");
extern const char s_skipOptional[] __asm__("s_09897258");
extern const char s_dataCancelled[] __asm__("s_0989727c");
extern const char s_dataFailed[] __asm__("s_09897290");
extern const char s_namesFile[] __asm__("s_09897300");
extern const char s_poisFile[] __asm__("s_0989730c");
extern const char s_postcodesFile[] __asm__("s_09897318");
extern const char s_strippedParts[] __asm__("s_09897324");
extern const char s_missingParts[] __asm__("s_09897364");

int loadFe(int fe, int layer, int parts, int optionalParts) __asm__("FUN_08eb6678");
int printText(char *to, int size, const char *format, ...) __asm__("FUN_08e85840");
int isDatabaseStripped() __asm__("FUN_08eb3b9c");
int loadXacFile(int parts, const char *file, int group, int fe, int layer) __asm__("FUN_08ec15e0");
int loadXacParts(int group, int fe, int layer, int parts, int optionalParts) __asm__("FUN_08ec1724");

static inline int reportMissing(int parts, int optional)
{
    dbmTrace(&traceNavError, s_missingParts, -1, 1572, parts, optional);
    return -1;
}

int loadXacParts(int group, int fe, int layer, int parts, int optionalParts)
{
    char file[24];
    parts &= ~loadedParts(group, fe, layer);
    int optional = optionalParts;
    dbmTrace(&traceDbm, s_loadParts, parts, optionalParts, group, parts & GROUP_PARTS, fe, layer, parts & FE_PARTS,
             parts & GLOBAL_PART);
    if (s_dbmData->m_flags >> 2 & 1) {
        dbmTrace(0, s_skipOptional, optionalParts);
        optional = 0;
    }
    int error;
    if (parts & FE_PARTS) {
        error = loadFe(fe, layer, parts & FE_PARTS, optional);
        if (error) {
            if (jobError(0)) {
                dbmTrace(&traceDbm, s_dataCancelled);
                return error;
            }
            dbmTrace(&traceNavError, s_dataFailed, error, 1481);
            return error;
        }
    }
    if (parts & GROUP_PARTS) {
        if ((unsigned)parts >> 24 & 1) {
            printText(file, 24, s_namesFile, s_dbmHeader->m_name, group);
            error = loadXacFile(parts | optional, file, group, fe, layer);
            if (error)
                goto failed;
        }
        if ((unsigned)parts >> 25 & 1) {
            printText(file, 24, s_poisFile, s_dbmHeader->m_name, group);
            error = loadXacFile(parts | optional, file, group, fe, layer);
            if (error)
                goto failed;
        }
        if ((unsigned)parts >> 26 & 1) {
            printText(file, 24, s_postcodesFile, s_dbmHeader->m_name, group);
            error = loadXacFile(parts | optional, file, group, fe, layer);
            if (error) {
            failed:
                if (jobError(0)) {
                    dbmTrace(&traceDbm, s_dataCancelled);
                    return error;
                }
                if (error)
                    dbmTrace(&traceNavError, s_dataFailed, error, 1535);
                return error;
            }
        }
    }
    parts &= ~loadedParts(group, fe, layer);
    if (parts) {
        int code;
        if (isDatabaseStripped() && layer == 1 && !(parts & REQUIRED_PARTS)) {
            dbmTrace(&traceDbm, s_strippedParts, parts, optional);
            code = 0;
        } else {
            code = -1;
        }
        if (code)
            return reportMissing(parts, optional);
    }
    return 0;
}
