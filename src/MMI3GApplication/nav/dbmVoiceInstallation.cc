/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc strcat=0x0804a8ec strcmp=0x0804bcd4 strcpy=0x08048cd0 stricmp=0x0804a764 strlen=0x0804cc08 strncpy=0x0804b1ac strnicmp=0x0804c2bc */
#include "navDatabase.h"

struct SVoiceStatus {
    int m_0[3];
    char m_file[20];
    char m_speaker[20];
    char m_title[80];
    char m_language[20];
    char m_dialect[20];
    int m_172[2];
};

struct SVoiceData {
    short m_kind;
    char *m_data;
    int m_size;
    int m_checksum;
};

enum EVoiceName {
    VOICE_NAME_INVALID = -1,
    VOICE_NAME_INTERNAL = 1,
    VOICE_NAME_EXTERNAL,
    VOICE_NAME_DIALECT
};

enum {
    PART_SIZE = 24,
    PATTERN_SIZE = 20,
    FORMAT_SIZE = 20,
    LAST_POSITION = 23,
    MAX_SEPARATORS = 4,
    LANGUAGE_SIZE = 4,
    TITLE_SIZE = 16,
    EXTERNAL_KEYWORD_SIZE = 4,
    DIGIT = 4
};

extern "C" {
void *memset(void *target, int value, unsigned int size);
char *strcat(char *target, const char *source);
int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
int stricmp(const char *first, const char *second);
unsigned int strlen(const char *text);
char *strncpy(char *target, const char *source, unsigned int size);
int strnicmp(const char *first, const char *second, unsigned int size);
}
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
void completeFileName(char *text, const char *name, unsigned int size) __asm__("FUN_08ebbdd0");
int finishInstallation(int error, SMemoryBlock *block) __asm__("FUN_08ebbd44");
void getConfiguredVoice(char *language, char *title) __asm__("FUN_08e84e6c");
void setConfiguredVoice(const char *language, const char *title) __asm__("FUN_08e84ba8");
void saveSystemConfig() __asm__("FUN_08e84f40");
int getActiveVoice(SVoiceStatus *status) __asm__("FUN_082f1cf4");
int getVoiceStatus(SVoiceStatus *status, const char *data, int size, int checksum) __asm__("FUN_082f1d18");
int checkDriverVersion(const SVoiceStatus *status) __asm__("FUN_082abbec");
int installVoiceData(const char *data, int size, int checksum) __asm__("FUN_082f1dd4");
char *loadExternalFile(SMemoryBlock *block, const char *file) __asm__("FUN_08ec07e8");
char *loadFile(SMemoryBlock *block, const char *file) __asm__("FUN_08ec0840");
int isNavCdUsed() __asm__("FUN_08eb1710");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
void finishStartJob() __asm__("FUN_08ec14d0");
int installVoice(const char *name, int isExternal) __asm__("FUN_08ebbea4");

extern const unsigned char characterTypes[] __asm__("d_098758f5");

extern const char nULLPointerText[] __asm__("s_098924e4");
extern const char statusPtrIsNULLText[] __asm__("s_09892554");
extern const char illegalFilenameText[] __asm__("s_098925c8");
extern const char filenameTruncatedText[] __asm__("s_09892644");
extern const char emptyText[] __asm__("s_09892498");
extern const char emptyText2[] __asm__("s_09892640");
extern const char emptyText3[] __asm__("s_098926c0");
extern const char emptyText4[] __asm__("s_098926c4");
extern const char emptyText5[] __asm__("s_098926d4");
extern const char illegalDialectWithinFilenameText[] __asm__("s_098926e4");
extern const char emptyText6[] __asm__("s_09892710");
extern const char emptyText7[] __asm__("s_0989271c");
extern const char sM5Text[] __asm__("s_0989249c");
extern const char emptyText8[] __asm__("s_09892728");
extern const char emptyText9[] __asm__("s_09892734");
extern const char emptyText10[] __asm__("s_09892740");
extern const char emptyText11[] __asm__("s_0989274c");
extern const char sP5Text[] __asm__("s_098924a8");
extern const char emptyText12[] __asm__("s_09892758");
extern const char emptyText13[] __asm__("s_09892760");
extern const char languageTruncatedText[] __asm__("s_09892768");
extern const char iNTText[] __asm__("s_098927e4");
extern const char modelRequiresZfSpeechExtensionText[] __asm__("s_098927f0");
extern const char nameTypeIsInvalidText[] __asm__("s_0989288c");
extern const char nameTypeOnlyValidForText[] __asm__("s_098928a8");
extern const char nameTypeOnlyValidForText2[] __asm__("s_098928d4");
extern const char voiceToBeInstalledText[] __asm__("s_09892900");
extern const char configuredLanguageDiffersFromSelectedText[] __asm__("s_0989291c");
extern const char sPRNoVoiceInstalledText[] __asm__("s_098929bc");
extern const char loadZfVoiceCanceledText[] __asm__("s_098929d8");
extern const char loadZfVoiceFailedText[] __asm__("s_098929f8");
extern const char getStatusFailedText[] __asm__("s_09892a74");
extern const char loadedVoiceIncompatibleToZlfText[] __asm__("s_09892aec");
extern const char filenameAndStatusFileDoText[] __asm__("s_09892b70");
extern const char voiceFromFilenameAndTitleText[] __asm__("s_09892c00");
extern const char eXTText[] __asm__("s_09892c98");
extern const char missingKeywordEXTInDialectText[] __asm__("s_09892ca0");
extern const char installingExternalVoiceDialectSizeText[] __asm__("s_09892d24");
extern const char ioControlInstallFailedText[] __asm__("s_09892d64");

static inline bool isNoDigit(char character)
{
    return (*(characterTypes + (unsigned char)character) & DIGIT) == 0;
}

static inline int parseVoiceName(const char *fileName, SVoiceStatus *status)
{
    char language[PART_SIZE];
    char title[PART_SIZE];
    char speaker[PART_SIZE];
    char dialect[PART_SIZE];
    char extension[PART_SIZE];
    char name[PART_SIZE];
    char pattern[PATTERN_SIZE];
    char format[FORMAT_SIZE];
    int kind;
    short separators = 0;
    if (!fileName) {
        XAC_TRACE(nULLPointerText, -1, 1076);
        return VOICE_NAME_INVALID;
    }
    if (!status) {
        XAC_TRACE(statusPtrIsNULLText, -1, 1082);
        return VOICE_NAME_INVALID;
    }
    if (strlen(fileName) <= 2) {
        XAC_TRACE(illegalFilenameText, -1, 1088, fileName);
        return VOICE_NAME_INVALID;
    }
    memset(language, 0, sizeof(language));
    memset(title, 0, sizeof(title));
    memset(speaker, 0, sizeof(speaker));
    memset(dialect, 0, sizeof(dialect));
    memset(extension, 0, sizeof(extension));
    memset(name, 0, sizeof(name));
    strncpy(name, fileName, sizeof(name) - 1);
    if (strlen(name) != strlen(fileName))
        XAC_TRACE(filenameTruncatedText, -1, 1107, fileName, name);
    strcpy(pattern, emptyText);
    for (unsigned int i = 0; i < strlen(name); i++) {
        if (i > LAST_POSITION)
            break;
        if (separators > MAX_SEPARATORS)
            break;
        if (name[i] == '.') {
            strcat(pattern, emptyText2);
            name[i] = ' ';
            break;
        }
        if (name[i] == '_') {
            strcat(pattern, emptyText3);
            name[i] = ' ';
            separators++;
        }
    }
    if (!strcmp(pattern, emptyText4)) {
        strcpy(format, emptyText5);
        kind = scanText(name, format, language, title, speaker, dialect, extension) == 5 ? VOICE_NAME_DIALECT : VOICE_NAME_INVALID;
        if (kind == VOICE_NAME_DIALECT) {
            if (strlen(dialect) != 2 || isNoDigit(dialect[0]) || isNoDigit(dialect[1])) {
                navTrace(navInfo, illegalDialectWithinFilenameText, dialect, fileName);
                kind = VOICE_NAME_INVALID;
            }
        }
    } else if (!strcmp(pattern, emptyText6)) {
        strcpy(format, emptyText7);
        int count = scanText(name, format, language, title, speaker, dialect);
        strcpy(extension, sM5Text);
        kind = count == 4 ? VOICE_NAME_DIALECT : VOICE_NAME_INVALID;
        if (kind == VOICE_NAME_DIALECT) {
            if (strlen(dialect) != 2 || isNoDigit(dialect[0]) || isNoDigit(dialect[1])) {
                navTrace(navInfo, illegalDialectWithinFilenameText, dialect, fileName);
                kind = VOICE_NAME_INVALID;
            }
        }
    } else if (!strcmp(pattern, emptyText8)) {
        strcpy(format, emptyText7);
        if (scanText(name, format, language, title, speaker, extension) == 4 && strlen(extension))
            kind = VOICE_NAME_INTERNAL;
        else
            kind = VOICE_NAME_INVALID;
    } else if (!strcmp(pattern, emptyText9)) {
        strcpy(format, emptyText10);
        if (scanText(name, format, language, title, extension) == 3 && strlen(extension))
            kind = VOICE_NAME_EXTERNAL;
        else
            kind = VOICE_NAME_INVALID;
    } else if (!strcmp(pattern, emptyText11)) {
        strcpy(format, emptyText10);
        int count = scanText(name, format, language, title, speaker);
        strcpy(extension, sP5Text);
        if (count == 3 && strlen(speaker))
            kind = VOICE_NAME_INTERNAL;
        else
            kind = VOICE_NAME_INVALID;
    } else if (!strcmp(pattern, emptyText12)) {
        strcpy(format, emptyText13);
        int count = scanText(name, format, language, title);
        strcpy(extension, sP5Text);
        if (count == 2 && strlen(title))
            kind = VOICE_NAME_EXTERNAL;
        else
            kind = VOICE_NAME_INVALID;
    } else {
        kind = VOICE_NAME_INVALID;
    }
    if (kind != VOICE_NAME_INVALID) {
        const char *source = language;
        if (source && strlen(language) + 1 > sizeof(status->m_language)) {
            XAC_TRACE(languageTruncatedText, -1, 1246, fileName, name);
            kind = VOICE_NAME_INVALID;
        }
        memset(status->m_language, 0, sizeof(status->m_language));
        strncpy(status->m_language, language, sizeof(status->m_language));
        memset(status->m_title, 0, sizeof(status->m_title));
        strncpy(status->m_title, title, sizeof(status->m_title));
        memset(status->m_speaker, 0, sizeof(status->m_speaker));
        strncpy(status->m_speaker, speaker, sizeof(status->m_speaker));
        memset(status->m_dialect, 0, sizeof(status->m_dialect));
        printText(status->m_dialect, sizeof(status->m_dialect), iNTText, dialect[0], dialect[1]);
    }
    if (kind == VOICE_NAME_INTERNAL || kind == VOICE_NAME_EXTERNAL) {
        if (stricmp(extension, sP5Text)) {
            XAC_TRACE(modelRequiresZfSpeechExtensionText, -1, 1269, sP5Text, extension);
            kind = VOICE_NAME_INVALID;
        }
    } else if (kind == VOICE_NAME_DIALECT) {
        if (stricmp(extension, sM5Text)) {
            XAC_TRACE(modelRequiresZfSpeechExtensionText, -1, 1278, sM5Text, extension);
            kind = VOICE_NAME_INVALID;
        }
    }
    if (kind == VOICE_NAME_INVALID)
        XAC_TRACE(illegalFilenameText, -1, 1289, fileName);
    return kind;
}

int installVoice(const char *name, int isExternal)
{
    char configuredLanguage[LANGUAGE_SIZE];
    char configuredTitle[TITLE_SIZE];
    SVoiceStatus status;
    SVoiceData voice;
    char file[PART_SIZE];
    char language[LANGUAGE_SIZE];
    char title[TITLE_SIZE];
    SVoiceStatus named;
    char statusFile[PART_SIZE];
    int kind = parseVoiceName(name, &named);
    if (kind == VOICE_NAME_INVALID) {
        navTrace(navInfo, nameTypeIsInvalidText, kind);
        return -1;
    }
    if (__builtin_expect(kind == VOICE_NAME_INTERNAL && isExternal, 0)) {
        navTrace(navInfo, nameTypeOnlyValidForText, kind);
        return -1;
    }
    if (__builtin_expect(kind == VOICE_NAME_EXTERNAL && !isExternal, 0)) {
        navTrace(navInfo, nameTypeOnlyValidForText2, kind);
        return -1;
    }
    memset(language, 0, sizeof(language));
    strncpy(language, named.m_language, sizeof(language));
    memset(title, 0, sizeof(title));
    strncpy(title, named.m_title, sizeof(title));
    navTrace(navInfo, voiceToBeInstalledText, title);
    getConfiguredVoice(configuredLanguage, configuredTitle);
    if (strcmp(configuredLanguage, language)) {
        XAC_TRACE(configuredLanguageDiffersFromSelectedText, -1, 863, configuredLanguage, language);
        return -1;
    }
    completeFileName(file, name, sizeof(file));
    if (!isExternal > 0) {
        if (!getActiveVoice(&status)) {
            if (!strcmp(configuredLanguage, status.m_language) && !strcmp(title, status.m_title)) {
                if (strcmp(status.m_title, configuredTitle)) {
                    setConfiguredVoice(configuredLanguage, status.m_title);
                    saveSystemConfig();
                }
                return finishInstallation(0, 0);
            }
        } else {
            navTrace(navInfo, sPRNoVoiceInstalledText);
        }
    }
    if (isExternal)
        voice.m_data = loadExternalFile(&navDatabase->m_transfer, file);
    else
        voice.m_data = loadFile(&navDatabase->m_transfer, file);
    if (!voice.m_data) {
        if (getLoadError(0) || (isExternal && !isNavCdUsed()))
            navTrace(navInfo, loadZfVoiceCanceledText, file);
        else
            XAC_TRACE(loadZfVoiceFailedText, -1, 933, file);
        return finishInstallation(-1, &navDatabase->m_transfer);
    }
    voice.m_kind = 0;
    voice.m_size = navDatabase->m_transfer.m_size;
    voice.m_checksum = navDatabase->m_transfer.m_checksum;
    int error = getVoiceStatus(&status, voice.m_data, voice.m_size, voice.m_checksum);
    if (error) {
        XAC_TRACE(getStatusFailedText, error, 952);
        return finishInstallation(-1, &navDatabase->m_transfer);
    }
    if (checkDriverVersion(&status)) {
        XAC_TRACE(loadedVoiceIncompatibleToZlfText, -1, 966);
        return finishInstallation(-1, &navDatabase->m_transfer);
    }
    completeFileName(statusFile, status.m_file, sizeof(statusFile));
    if (stricmp(file, statusFile)) {
        XAC_TRACE(filenameAndStatusFileDoText, -1, 983, file, status.m_file);
        return finishInstallation(-1, &navDatabase->m_transfer);
    }
    if (strnicmp(title, status.m_title, sizeof(title))) {
        XAC_TRACE(voiceFromFilenameAndTitleText, -1, 994, title, status.m_title);
        return finishInstallation(-1, &navDatabase->m_transfer);
    }
    if (isExternal) {
        if (strnicmp(eXTText, status.m_dialect, EXTERNAL_KEYWORD_SIZE)) {
            XAC_TRACE(missingKeywordEXTInDialectText, -1, 1007, status.m_dialect);
            return finishInstallation(-1, &navDatabase->m_transfer);
        }
        navTrace(navInfo, installingExternalVoiceDialectSizeText, status.m_dialect, voice.m_size, voice.m_checksum);
    }
    error = getLoadError(0);
    if (error)
        return finishInstallation(error, &navDatabase->m_transfer);
    finishStartJob();
    error = installVoiceData(voice.m_data, voice.m_size, voice.m_checksum);
    if (error) {
        XAC_TRACE(ioControlInstallFailedText, error, 1030);
        return finishInstallation(error, &navDatabase->m_transfer);
    }
    setConfiguredVoice(configuredLanguage, title);
    saveSystemConfig();
    return finishInstallation(0, &navDatabase->m_transfer);
}
