/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc strcpy=0x08048cd0 strncpy=0x0804b1ac strncmp=0x0804b0cc */
#include "mmiMostJob.h"
#include "mmiMostLanguage.h"

void *memset(void *target, int value, unsigned size);
char *strcpy(char *target, const char *source);
char *strncpy(char *target, const char *source, unsigned size);
int strncmp(const char *first, const char *second, unsigned size);

typedef struct SMostSpeechVersion {
    short m_0;
    char m_version[10];
    char m_file[20];
    char m_name[20];
    char m_description[80];
    char m_language[20];
    char m_speaker[28];
} SMostSpeechVersion;

extern const char s_line[] __asm__("s_0991a030");
extern const char s_full[] __asm__("s_0991a098");
extern const char s_noLanguages[] __asm__("s_0991a0b0");
extern const char s_language[] __asm__("s_0991a0c4");
extern const char s_dataLanguage[] __asm__("s_0991a0d4");
extern const char s_version[] __asm__("s_0991a104");
extern const char s_noFile[] __asm__("s_0991a10c");
extern const char s_sec[] __asm__("s_0991a114");
extern const char s_secOutput[] __asm__("s_0991a118");
extern const char s_versionLanguage[] __asm__("s_0991a12c");
extern const char s_none[] __asm__("s_0991a130");
extern const char s_dummy[] __asm__("s_0991a138");
extern const char s_file[] __asm__("s_0991a160");
extern const char s_mainPage[] __asm__("s_0991a1f0");
extern const char s_selectData[] __asm__("s_0991a220");
extern const char s_configData[] __asm__("s_0991a23c");

int getLanguages(SMostSpokenLanguage *languages, int amount) __asm__("FUN_082f6a38");
void readDataLanguage(char *code) __asm__("FUN_08e84ec0");
void readSpeechLanguage(char *code) __asm__("FUN_08e84f00");
void resetLanguages(void) __asm__("FUN_08e84f40");
void saveDataLanguageCode(const char *code) __asm__("FUN_08e84c3c");

int mostSendLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7740");
int mostSendDataLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7880");
int mostSendSpeakers(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7970");
int mostGetLanguageId(int isData) __asm__("FUN_08ef7b1c");
int mostReadSpeechVersion(SMostSpeechVersion *version) __asm__("FUN_08ef7b7c");
int mostSendSpeechState(SMostOwner *owner, SMostEvent *event) __asm__("FUN_08ef7c18");
int mostEndSelect(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_08ef82f4");
int mostEndSpeechSelect(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_08ef8344");

#define LANGUAGE_CODE(language) \
    ((language)->m_country[0] << 24 | (unsigned char)(language)->m_country[1] << 16 | (language)->m_countryCode)

int mostSendLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer)
{
    SMostSpokenLanguage languages[16];
    SMostText *previous = 0;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 211, s_full);
        return -4;
    }
    result->m_type = 3018;
    result->m_id = isAnswer ? owner->m_context->m_order->m_id : 0;
    result->m_texts.m_amount = 0;
    result->m_texts.m_flags = 0;
    int amount = getLanguages(languages, 16);
    if (amount == 0 || amount == -1) {
        navTrace(&mostDebug, s_noLanguages);
        mostSendResult(owner);
        return 0;
    }
    for (int i = 0; i < amount; i++) {
        int index = mostFindLanguage((unsigned char)languages[i].m_high, (unsigned char)languages[i].m_low, (unsigned short)languages[i].m_country);
        if (index != -1) {
            const SMostLanguage *language = mostGetLanguage(index);
            previous = mostAddText(&result->m_texts, language->m_name, 0, LANGUAGE_CODE(language), previous);
            navTrace(&mostDebug, s_language, language->m_name);
        }
    }
    mostSendResult(owner);
    return 0;
}

int mostSendDataLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer)
{
    SMostText *previous = 0;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 319, s_full);
        return -4;
    }
    result->m_type = 3012;
    result->m_id = isAnswer ? owner->m_context->m_order->m_id : 0;
    result->m_texts.m_amount = 0;
    result->m_texts.m_flags = 0;
    int i = 0;
    for (const SMostLanguage *language = mostGetLanguage(i); language; language = mostGetLanguage(i)) {
        previous = mostAddText(&result->m_texts, language->m_name, 0, LANGUAGE_CODE(language), previous);
        i++;
        navTrace(&mostDebug, s_dataLanguage, language->m_name);
    }
    mostSendResult(owner);
    return 0;
}

int mostGetLanguageId(int isData)
{
    char code[4];
    if (isData)
        readDataLanguage(code);
    else
        readSpeechLanguage(code);
    int index = mostFindLanguageCode(code);
    const SMostLanguage *language = mostGetLanguage(index);
    return index >= 0 && language ? language->m_id : 0;
}

int mostReadSpeechVersion(SMostSpeechVersion *version)
{
    if (version) {
        memset(version, 0, sizeof(*version));
        version->m_0 = 0;
        strcpy(version->m_version, s_version);
        strcpy(version->m_file, s_noFile);
        strcpy(version->m_name, s_sec);
        strcpy(version->m_description, s_secOutput);
        strcpy(version->m_language, s_versionLanguage);
        strcpy(version->m_speaker, s_none);
        navTrace(&mostDebug, s_dummy);
    }
    return 0;
}

int mostSendSpeechState(SMostOwner *owner, SMostEvent *event)
{
    char dataCode[4];
    char speechCode[4];
    SMostSpeechVersion version;
    SMostContext *context = owner->m_context;
    int state = mostReadSpeechVersion(&version);
    if (state) {
        SMostOrder *result = mostOpenResult(owner);
        if (!result) {
            navTrace(&mostError, s_file, 915, s_full);
            return 0;
        }
        result->m_type = 3022;
        result->m_id = 0;
        result->m_languageResult = 0;
        result->m_language.m_high = 0;
        result->m_language.m_low = 0;
        result->m_language.m_country = 0;
        result->m_languageName[0] = 0;
        mostSendResult(owner);
        return 0;
    }
    strncpy(speechCode, version.m_language, 4);
    readSpeechLanguage(dataCode);
    int index = mostFindLanguageCode(speechCode);
    if (index < 0) {
        navTrace(&mostError, s_file, 958, index);
        index = 1;
    }
    const SMostLanguage *language = mostGetLanguage(index);
    if (!language) {
        navTrace(&mostError, s_file, 962, 0);
        language = mostGetLanguage(0);
    }
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 965, s_full);
        return -4;
    }
    result->m_type = 3022;
    result->m_id = state;
    result->m_languageResult = 255;
    result->m_language.m_high = (unsigned char)language->m_country[0];
    result->m_language.m_low = (unsigned char)language->m_country[1];
    result->m_language.m_country = language->m_countryCode;
    strcpy(result->m_languageName, language->m_name);
    mostSendResult(owner);
    index = mostFindLanguageCode(dataCode);
    if (index < 0) {
        navTrace(&mostError, s_file, 984, index);
        index = 1;
    }
    language = mostGetLanguage(index);
    if (!language) {
        navTrace(&mostError, s_file, 988, 0);
        language = mostGetLanguage(0);
    }
    result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 991, s_full);
        return -4;
    }
    result->m_id = 0;
    result->m_type = 3016;
    result->m_languageResult = 255;
    result->m_language.m_high = (unsigned char)language->m_country[0];
    result->m_language.m_low = (unsigned char)language->m_country[1];
    result->m_language.m_country = language->m_countryCode;
    strcpy(result->m_languageName, language->m_name);
    context->m_0 = language->m_id;
    mostSendResult(owner);
    result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_line, 1023, s_full);
        return -4;
    }
    result->m_id = 0;
    result->m_type = 3024;
    result->m_speakerResult = 255;
    result->m_speaker = 1;
    mostSendResult(owner);
    mostSendSpeakers(owner, event, 0);
    return 0;
}

int mostEndSelect(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    switch (mostCheckAnswer(owner, answer)) {
    case 1:
    case 2:
    case 3:
        return 1;
    default:
        return -4;
    case 0:
        resetLanguages();
        openPage(owner, 0, s_mainPage);
        return 0;
    }
}

int mostEndSpeechSelect(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    SMostJob job;
    char dataCode[4];
    char speechCode[4];
    switch (mostCheckAnswer(owner, answer)) {
    case 1:
    case 2:
    case 3:
        return 1;
    default:
        return -4;
    case 0:
        readDataLanguage(dataCode);
        readSpeechLanguage(speechCode);
        if (!strncmp(dataCode, speechCode, 4)) {
            resetLanguages();
            openPage(owner, 0, s_mainPage);
            return 0;
        }
        navTrace(&mostInfo, s_selectData, speechCode);
        saveDataLanguageCode(dataCode);
        initJob(&job, owner, event, s_configData, 5, 2);
        if (startJob(jobQueue, &job) != 1)
            navTrace(&mostError, s_file, 1112, 0);
        return 0;
    }
}
