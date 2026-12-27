/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void *memcpy(void *dest, const void *src, unsigned int n);

struct ParamName {
    char text[12];
} __attribute__((aligned(4)));

struct DsrConfig {
    char baseDir[257];
    char basicConfig[257];
    char appConfig[257];
    char recMode[257];
    int continuous;
    int f1032;
    int wordPause;
    int phrasePause;
    int phraseProlong;
    int recordPrompt;
    int recordUtterance;
    int maxWordLen;
    int sensitivity;
    int confirmSpeech;
    int echoCancel;
    int sampleRate;
    int subset;
    char primarySignal[257];
    char referenceSignal[257];
    char clearedSignal[257];
    int garbageFilter;
    int spelledParts;
    int spelledCased;
    int spelledDigits;
    int maxUtteranceLen;
    int initialTimeout;
    int keepVoice;
    int keepText;
    int model;
    int modelType;
    int modelValue;
    int loopMode;
    int loopThreshold;
    int call;
    int input;
    int arg;
    int last;
    int f1920;
    char parserString[260];
    int parserTest;
    int parserAmbiguity;
    int f2192;
    int f2196;
    int f2200;
    int nbest;
    int maxAlternatives;
    int maxFrames;
    int recordVqv;
    int processVqv;
    int ipa;
    int f2228;
    char noiseReduction[257];
    char text[257];
    char license[257];
    char letters[257];
    int utteranceLimit;
    int simUtteranceLimit;
    int sloppyReject;
    int f3272;
    int computePitch;
    int startDelay;
    int disableAdaptation;
    int listEnrollment;
    int nbestAlternatives;
    char language[256];
    int volumeScale;
    char encoding[32];
    char ignoreStrings[257];
    char g2pConfig[259];
    int g2pLogLevel;
    char g2pLog[260];
    int g2pNoEnroll;
    int g2pMaxAlternatives;
    char g2pLanguage[260];
    int resetAcoustic;
    char grammarFont[256];
    int trainingResult;
    int pruningThreshold;
    int extendSegmentation;
    int forceSegmentation;
    int cleanSubset;
    int readAtOnce;
};

struct SrecPrompts {
    int f0[2];
    int volumes[32];
};

struct Srec {
    int f0[271];
    struct SrecPrompts *prompts;
};

extern long long Tts_memory __asm__("d_08180fd0");
extern int DSR_initialized __asm__("d_0817f764");
extern char DSR_license[] __asm__("d_0817f768");
extern char d_0817f868[], d_0817f96c[];
extern char s_0815e988[], s_0815ea04[], s_0815ea4c[], s_0815ea6c[], s_0815ea78[], s_0815f724[], s_0815f72c[],
    s_0815f738[], s_0815f744[], s_0815f758[], s_0815f768[], s_0815f778[], s_0815f788[], s_0815f798[],
    s_0815f7a8[], s_0815f7b4[], s_0815f7c4[], s_0815f7d8[], s_0815f7ec[], s_0815f7fc[], s_0815f810[],
    s_0815f828[], s_0815f83c[], s_0815f850[], s_0815f860[], s_0815f870[], s_0815f884[], s_0815f898[],
    s_0815f8ac[], s_0815f8c4[], s_0815f8dc[], s_0815f8f4[], s_0815f910[], s_0815f92c[], s_0815f948[],
    s_0815f960[], s_0815f974[], s_0815f990[], s_0815f9a8[], s_0815f9c0[], s_0815f9cc[], s_0815f9dc[],
    s_0815f9ec[], s_0815f9f8[], s_0815fa10[], s_0815fa20[], s_0815fa30[], s_0815fa40[], s_0815fa54[],
    s_0815fa6c[], s_0815fa84[], s_0815fa98[], s_0815fab0[], s_0815fac4[], s_0815fadc[], s_0815faf8[],
    s_0815fb0c[], s_0815fb24[], s_0815fb3c[], s_0815fb58[], s_0815fb6c[], s_0815fb7c[], s_0815fb8c[],
    s_0815fba0[], s_0815fbb4[], s_0815fbc8[], s_0815fbd0[], s_0815fbe4[], s_0815fbf4[], s_0815fc08[],
    s_0815fc20[], s_0815fc40[], s_0815fc60[], s_0815fc78[], s_0815fc94[], s_0815fcb4[];
extern const struct ParamName s_0815fcfc;
extern const int s_0815fcc8[8], s_0815fce8[5];

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void DsrParam_2435(void) __asm__("FUN_08105230");
void DsrParam_Lock(void) __asm__("FUN_08105284");
void DsrParam_Unlock(void) __asm__("FUN_081052a0");
long long Tts_GetMemSize(void) __asm__("FUN_080cd2bc");
const char *TtsUtil_1796(void) __asm__("FUN_080cd344");
void StarRecSession_Close(void *session) __asm__("FUN_080a90d0");
int DsrParam_ParseContinuous(const char *text) __asm__("FUN_080aa388");
int Rps_Alloc(void **handle) __asm__("FUN_081044e8");
int Rps_DeclareParameter(void *rps, const char *name, int id, unsigned int type, void *value)
    __asm__("FUN_08105054");
int Rps_SetText(void *rps, int id, const char *text) __asm__("FUN_08104608");
int Srec_Create(void **handle) __asm__("FUN_080b4d24");
int DsrLists_Create(struct Dsr *dsr, unsigned int count, unsigned int max, int all) __asm__("FUN_080abcd4");
int SearchTask_Create(void **task, int count) __asm__("FUN_080b2140");
void *StarRecMutex_CreateIn(void *mem, int size) __asm__("FUN_081052bc");
void DsrF_FreeBuffers(int handle) __asm__("FUN_080abf04");
int DsrF_Initialize(void) __asm__("FUN_080ac104");

int DsrF_Initialize(void)
{
    unsigned int ret = 0;
    int handle = -1;
    int result = -1;
    struct Dsr *dsr = 0;
    int failed = 0;

    DsrParam_2435();
    DsrParam_Lock();
    if (DSR_initialized == 0) {
        const char *license;
        int k;

        for (k = 0; k < 64; k++)
            DSR_handles[k] = 0;
        failed = 1;
        Tts_memory = Tts_GetMemSize();
        license = TtsUtil_1796();
        if ((unsigned int)StarRec_PAL_strlen(license) < 256) {
            StarRec_PAL_strcpy(DSR_license, license);
            failed = 0;
            DSR_initialized = 1;
        }
    }
    if (!failed) {
        int i;

        for (i = 0; i < 64; i++) {
            if (DSR_handles[i] == 0) {
                dsr = internStarRec_PAL_calloc(1, sizeof(struct Dsr));
                if (dsr != 0) {
                    handle = i;
                    dsr->state = 1;
                    dsr->message[0] = 0;
                    DSR_handles[i] = dsr;
                    dsr->mode = 0;
                    StarRecSession_Close(dsr);
                }
                break;
            }
        }
    }
    if (handle != -1) {
        struct DsrConfig *config = internStarRec_PAL_calloc(sizeof(struct DsrConfig), 1);
        void **param = &dsr->param;

        dsr->config = config;
        if (config != 0) {
            int error = 0;
            unsigned int type = 0x10000001;
            const char *empty = s_0815ea78;
            char *(*copy)(char *, const char *) = StarRec_PAL_strcpy;
            int *pitch;
            int *scale;

            config->baseDir[0] = 0;
            config->basicConfig[0] = 0;
            config->appConfig[0] = 0;
            StarRec_PAL_strcpy(config->recMode, s_0815ea6c);
            config->continuous = DsrParam_ParseContinuous(config->recMode);
            config->f1032 = 0;
            config->subset = 0;
            StarRec_PAL_strcpy(config->primarySignal, empty);
            StarRec_PAL_strcpy(config->referenceSignal, empty);
            StarRec_PAL_strcpy(config->clearedSignal, empty);
            config->wordPause = 500;
            config->maxWordLen = 6000;
            config->sensitivity = 5;
            config->confirmSpeech = 0;
            config->recordPrompt = 0;
            config->model = -1;
            config->modelType = -1;
            config->loopMode = -1;
            config->spelledParts = 0;
            config->spelledCased = 0;
            config->spelledDigits = 0;
            config->maxUtteranceLen = 0;
            config->initialTimeout = 0;
            config->keepVoice = 0;
            config->keepText = 0;
            config->garbageFilter = 1;
            config->loopThreshold = 600;
            config->call = 0;
            config->arg = 0;
            config->input = 0;
            config->last = 0;
            config->echoCancel = 0;
            config->sampleRate = 0;
            config->parserString[0] = 0;
            config->nbest = 10;
            config->parserTest = 0;
            config->parserAmbiguity = 0;
            config->f2192 = 0;
            config->f2196 = 0;
            config->f2200 = 0;
            config->maxAlternatives = 0;
            config->f2228 = -1;
            config->maxFrames = 20000;
            config->recordVqv = 0;
            config->processVqv = 0;
            config->ipa = 0;
            StarRec_PAL_strcpy(config->noiseReduction, s_0815ea4c);
            StarRec_PAL_strcpy(config->text, empty);
            StarRec_PAL_strcpy(config->license, DSR_license);
            StarRec_PAL_strcpy(config->letters, s_0815f724);
            config->sloppyReject = 0;
            config->simUtteranceLimit = 200;
            config->utteranceLimit = 500;
            config->listEnrollment = 1;
            config->nbestAlternatives = 3;
            while (error == 0) {
                error = Rps_Alloc(param);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f72c, 1, 0x20000001, s_0815e988);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f738, 2, 0x50000001, d_0817f868);
                if (error != 0)
                    break;
                config->resetAcoustic = 0;
                error = Rps_DeclareParameter(*param, s_0815f744, 528, 0x50000004, &config->resetAcoustic);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f758, 256, 0x1, config->baseDir);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f768, 257, 0x1, config->basicConfig);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f778, 258, 0x1, config->appConfig);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f788, 3, 0x1, config->license);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f798, 259, 0x1, config->recMode);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, 0, 260, 0x10000002, &config->continuous);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, 0, 8192, 0x100, 0);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f7a8, 261, 0x7, &config->subset);
                if (error != 0)
                    break;
                error = Rps_SetText(*param, 261, empty);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, 0, 262, 0x40000000, 0);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f7b4, 267, 0x2, &config->wordPause);
                if (error != 0)
                    break;
                config->phraseProlong = 250;
                error = Rps_DeclareParameter(*param, s_0815f7c4, 294, 0x2, &config->phraseProlong);
                if (error != 0)
                    break;
                config->phrasePause = 0;
                error = Rps_DeclareParameter(*param, s_0815f7d8, 278, 0x2, &config->phrasePause);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f7ec, 269, 0x2, &config->maxWordLen);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f7fc, 270, 0x4, &config->recordPrompt);
                if (error != 0)
                    break;
                config->recordUtterance = 0;
                error = Rps_DeclareParameter(*param, s_0815f810, -1, 0x10000004, &config->recordUtterance);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f828, 268, 0x2, &config->sensitivity);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f83c, 279, 0x4, &config->confirmSpeech);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f850, 271, 0x4, &config->echoCancel);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f860, -1, 0x10000004, d_0817f96c);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f870, 281, 0x1, config->noiseReduction);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f884, 513, 0x30000002, &config->sampleRate);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, 0, 514, 0x30000002, &config->sampleRate);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f898, 272, 0x4, &config->garbageFilter);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f8ac, 282, 0x4, &config->spelledParts);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f8c4, 289, 0x4, &config->spelledCased);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f8dc, 290, 0x4, &config->spelledDigits);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f8f4, 273, 0x1, config->primarySignal);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f910, 274, 0x1, config->referenceSignal);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f92c, 275, 0x1, config->clearedSignal);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f948, 264, 0x2, &config->maxUtteranceLen);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f960, 263, 0x2, &config->initialTimeout);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f974, 265, 0x4, &config->keepVoice);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f990, 266, 0x4, &config->keepText);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9a8, 280, 0x10000004, &config->ipa);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9c0, -1, 0x10000004, &config->parserTest);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9cc, -1, 0x10000004, &config->parserAmbiguity);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9dc, -1, type, config->parserString);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9ec, 276, 0x2, &config->nbest);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815f9f8, -1, 0x2, &config->maxAlternatives);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa10, 30002, 0x10000002, &config->maxFrames);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa20, 30000, 0x10000002, &config->recordVqv);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa30, 30001, 0x10000002, &config->processVqv);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa40, 30005, 0x10000002, &config->loopMode);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa54, 30006, 0x10000002, &config->loopThreshold);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, 0, 1024, 0x50000000, 0);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fa6c, 283, 0x4, &config->sloppyReject);
                if (error != 0)
                    break;
                pitch = &config->computePitch;
                *pitch = 0;
                error = Rps_DeclareParameter(*param, s_0815fa84, 287, 0x10000008, pitch);
                if (error != 0)
                    break;
                config->startDelay = 7;
                error = Rps_DeclareParameter(*param, s_0815fa98, 288, 0x2, &config->startDelay);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fab0, 284, 0x10000002, &config->utteranceLimit);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fac4, 285, 0x10000002, &config->simUtteranceLimit);
                if (error != 0)
                    break;
                config->disableAdaptation = 0;
                error = Rps_DeclareParameter(*param, s_0815fadc, 291, 0x4, &config->disableAdaptation);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815faf8, 30007, 0x10000002, &config->listEnrollment);
                if (error != 0)
                    break;
                error = Rps_DeclareParameter(*param, s_0815fb0c, 30008, 0x10000002, &config->nbestAlternatives);
                if (error != 0)
                    break;
                copy(config->encoding, s_0815ea04);
                error = Rps_DeclareParameter(*param, s_0815fb24, 527, type, config->encoding);
                if (error != 0)
                    break;
                copy(config->ignoreStrings, empty);
                error = Rps_DeclareParameter(*param, s_0815fb3c, 530, type, config->ignoreStrings);
                if (error != 0)
                    break;
                copy(config->g2pConfig, empty);
                error = Rps_DeclareParameter(*param, s_0815fb58, 30023, type, config->g2pConfig);
                if (error != 0)
                    break;
                copy(config->g2pLog, s_0815fb6c);
                error = Rps_DeclareParameter(*param, s_0815fb7c, 30021, type, config->g2pLog);
                if (error != 0)
                    break;
                config->g2pLogLevel = 0;
                error = Rps_DeclareParameter(*param, s_0815fb8c, 30020, 0x10000002, &config->g2pLogLevel);
                if (error != 0)
                    break;
                config->g2pNoEnroll = 0;
                error = Rps_DeclareParameter(*param, s_0815fba0, 30022, 0x10000002, &config->g2pNoEnroll);
                if (error != 0)
                    break;
                config->g2pMaxAlternatives = 6;
                error = Rps_DeclareParameter(*param, s_0815fbb4, 30024, 0x10000002, &config->g2pMaxAlternatives);
                if (error != 0)
                    break;
                copy(config->g2pLanguage, s_0815fbc8);
                error = Rps_DeclareParameter(*param, s_0815fbd0, 310, type, config->g2pLanguage);
                if (error != 0)
                    break;
                config->language[0] = 0;
                error = Rps_DeclareParameter(*param, s_0815fbe4, 525, 0x20000001, config->language);
                if (error != 0)
                    break;
                copy(config->grammarFont, empty);
                error = Rps_DeclareParameter(*param, s_0815fbf4, 529, 0x30000001, config->grammarFont);
                if (error != 0)
                    break;
                scale = &config->volumeScale;
                *scale = 4109;
                error = Rps_DeclareParameter(*param, s_0815fc08, 526, 0x10000002, scale);
                if (error != 0)
                    break;
                config->trainingResult = 0;
                error = Rps_DeclareParameter(*param, s_0815fc20, 292, 0x8, &config->trainingResult);
                if (error != 0)
                    break;
                config->pruningThreshold = 0;
                error = Rps_DeclareParameter(*param, s_0815fc40, 293, 0x10000002, &config->pruningThreshold);
                if (error != 0)
                    break;
                config->extendSegmentation = 0;
                error = Rps_DeclareParameter(*param, s_0815fc60, 295, 0x2, &config->extendSegmentation);
                if (error != 0)
                    break;
                config->forceSegmentation = 0;
                error = Rps_DeclareParameter(*param, s_0815fc78, 296, 0x2, &config->forceSegmentation);
                if (error != 0)
                    break;
                config->cleanSubset = 1;
                error = Rps_DeclareParameter(*param, s_0815fc94, 304, 0x10000004, &config->cleanSubset);
                if (error != 0)
                    break;
                config->readAtOnce = 0;
                error = Rps_DeclareParameter(*param, s_0815fcb4, 297, 0x4, &config->readAtOnce);
                break;
            }
            {
                int events[8];
                int texts[5];
                int i;

                memcpy(events, s_0815fcc8, 32);
                memcpy(texts, s_0815fce8, 20);
                for (i = 0; i < 8 && error == 0; i++)
                    error = Rps_DeclareParameter(*param, 0, events[i], 0x30000100, 0);
                for (i = 0; i < 5 && error == 0; i++)
                    error = Rps_DeclareParameter(*param, 0, texts[i], 0x30000101, config->text);
                if (error == 0)
                    ret = Srec_Create(&dsr->srec);
                if (error == 0 && ret == 0) {
                    int k;

                    for (k = 0; k < 32 && error == 0; k++) {
                        struct ParamName name = s_0815fcfc;
                        int id = k + 0x2001;

                        int2dezstr(k, name.text + 9 + (k < 10));
                        error = Rps_DeclareParameter(*param, name.text, id, 0x10000007,
                                                     &((struct Srec *)dsr->srec)->prompts->volumes[k]);
                        if (error == 0)
                            error = Rps_SetText(*param, id, empty);
                    }
                    if (error == 0)
                        error = Rps_DeclareParameter(*param, 0, 277, 0x10000102, &config->f2228);
                }
                if (ret == 0) {
                    if (error == 0) {
                        error = DsrLists_Create(dsr, config->nbest, 100, 1);
                        if (error == 0) {
                            ret = SearchTask_Create(&dsr->search, config->nbest);
                            if (ret == 0) {
                                dsr->mutex = StarRecMutex_CreateIn(dsr->f1072, 256);
                                if (dsr->mutex == 0)
                                    ret = 9;
                                if (ret == 0)
                                    result = handle;
                            }
                        }
                    }
                }
            }
        }
    }
    DsrParam_Unlock();
    if (result == -1 && handle != -1)
        DsrF_FreeBuffers(handle);
    return result;
}
