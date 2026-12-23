/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "navDatabase.h"

enum EJobState { JOB_IDLE, JOB_STARTED, JOB_RUNNING, JOB_CANCELED, JOB_DONE, JOB_FAILED };

enum EJobKind {
    JOB_LAYER = 6,
    JOB_CALC_START = 10,
    JOB_LOAD = 11,
    JOB_LOCAL_AREA = 13,
    JOB_LOAD_AT_POSITION = 14,
    JOB_EXTERNAL_POI_INDEX = 15,
    JOB_EXTERNAL_POI_BLOCK = 16,
    JOB_LOAD_UNSTRIPPED = 17,
    JOB_EXTERNAL_POI_CITIES = 19,
    JOB_INSTALL = 21,
    JOB_RENAME = 22,
    JOB_INSTALL_VOICE = 23,
    JOB_SYSTEM_UPDATE = 30,
    JOB_PREPARE_START = 51,
    JOB_PREPARE_FULL_SCOUT = 52,
    JOB_PREPARE_CORRIDOR = 53,
    JOB_PREPARE_GENERAL_SCOUT = 60,
    JOB_PREPARE_QUICK_SCOUT = 61
};

enum {
    PARTS_CHUNK = 0x13fe,
    PARTS_GLOBAL = 0x7000000,
    TEXT_SIZE = 40,
    INSTALL_DEFAULTS = 97,
    UPPER_LAYERS = 3,
    MODE_LOADING = 2
};

void addChunk(SChunkList *list, int chunk) __asm__("FUN_08ea9118");
int isListEmpty(const SChunkList *list) __asm__("FUN_08ea91d0");
void prepareTmcTables() __asm__("FUN_08ebdc68");
void unlockPartNumber() __asm__("FUN_08ead894");
void resetCheckedChunk() __asm__("FUN_08eb3180");
void prepareLoading() __asm__("FUN_08eac658");
int loadDatabaseHeader() __asm__("FUN_08ec684c");
void confirmDatabaseJob(const SDatabaseJob *job) __asm__("FUN_08eb04d0");
const char *getJobName(int kind) __asm__("FUN_08eb0268");
void checkJobMemory(const char *name) __asm__("FUN_08eb0518");
void traceStartArea() __asm__("FUN_08eac3a8");
int loadUpperLayers(int layers) __asm__("FUN_08ec8c24");
void updateStartChunk() __asm__("FUN_08ec144c");
int loadLocalArea(int mode) __asm__("FUN_08ec1988");
void findStartChunk(int isForced) __asm__("FUN_08eac360");
int xacGetFirstBlock(int group) __asm__("FUN_08ea48a8");
int loadPage(int page, int chunk, int part, int layers, int options) __asm__("FUN_08ec1724");
void setExtendedMode(int mode) __asm__("FUN_08eac8c0");
int getExtendedMode() __asm__("FUN_08eac8a8");
int hasNoPoint(const SDatabasePosition *position) __asm__("FUN_0827c2f0");
int findChunksOfPosition(SDatabasePosition position, SChunkList *list, int isForced) __asm__("FUN_08eac8fc");
int navTime() __asm__("FUN_08e882c4");
int loadLayers(int chunk, int layer, unsigned int required, unsigned int optional) __asm__("FUN_08eb6678");
int initExternalPoi(SExternalPoi *poi, const char *id) __asm__("FUN_08eb6bb8");
short loadExternalPoiIndex(SExternalPoi *poi) __asm__("FUN_08eb6dd8");
int checkExternalPoiId(SExternalPoi *poi, const char *id) __asm__("FUN_08eb6d54");
int findExternalPoi(const char *id) __asm__("FUN_08ea4ad4");
const char *getExternalPoiData(const char *id, unsigned int offset, unsigned int end) __asm__("FUN_08ea4b34");
short loadExternalPoiBlock(SExternalPoi *poi, int offset, int size) __asm__("FUN_08eb6ea8");
int getLoadedLayers(int group, int chunk, int layer) __asm__("FUN_08ebd3ec");
int loadUnstrippedChunk(int chunk, int layers, int options) __asm__("FUN_08ead9b0");
int installSystem(int from, const char *name, int isForced) __asm__("FUN_08ebbd7c");
int installResources(int from, const char *name, int isForced) __asm__("FUN_08ea5174");
int installTables() __asm__("FUN_08eaaa74");
int renameFile(const char *name) __asm__("FUN_08ebbda0");
int installVoice(const char *name, int mode) __asm__("FUN_08ebbea4");
int executeSystemUpdate(const char *version) __asm__("FUN_08eb308c");
void beginStartChunks() __asm__("FUN_08eadd10");
void endStartChunks() __asm__("FUN_08eadd44");
int loadStartChunks() __asm__("FUN_08eac30c");
int finishPreparing(int error) __asm__("FUN_08ec09a0");
int prepareFullScout() __asm__("FUN_08eb4b00");
int loadCorridor() __asm__("FUN_08ea7d68");
int prepareGeneralScout(const SScoutParameters *parameters) __asm__("FUN_08eb41d8");
int prepareQuickScout(const SScoutParameters *parameters) __asm__("FUN_08ec6554");
int getJobError(int error) __asm__("FUN_08ebdc80");
int executeDatabaseJob() __asm__("FUN_08eb05fc");

extern const char jobTypIgnoresDbIsText[] __asm__("s_0988a5dc");
extern const char executeJobJobIsCanceledText[] __asm__("s_0988a600");
extern const char logikfehlerJobStatusText[] __asm__("s_0988a620");
extern const char starteJobVomTypText[] __asm__("s_0988a6a0");
extern const char dbIsNotValidText[] __asm__("s_0988a6bc");
extern const char loadFe1UnknownStartText[] __asm__("s_0988a72c");
extern const char loadStartFeTeileText[] __asm__("s_0988a74c");
extern const char loadingFeInSurroundingFailedText[] __asm__("s_0988a778");
extern const char loadZielFesTeileText[] __asm__("s_0988a7fc");
extern const char getFeNumKoordFailedText[] __asm__("s_0988a824");
extern const char ladeEPIText[] __asm__("s_0988a8a8");
extern const char ladeEPDText[] __asm__("s_0988a8b8");
extern const char extPoiNotSupportedText[] __asm__("s_0988a8c8");
extern const char ungueltigerJobText[] __asm__("s_0988a940");
extern const char jobVomTypIstFertigText[] __asm__("s_0988a9b4");
extern const char jobFertigText[] __asm__("s_0988a9dc");

int executeDatabaseJob()
{
    char text[TEXT_SIZE];
    SDatabasePosition position;
    SChunkList list;
    SExternalPoi *poi;
    int error;
    prepareTmcTables();
    unlockPartNumber();
    resetCheckedChunk();
    prepareLoading();
    if (!navDatabase->m_isValid) {
        if (navJob.m_kind == JOB_SYSTEM_UPDATE)
            navTrace(navInfo, jobTypIgnoresDbIsText, JOB_SYSTEM_UPDATE);
        else
            loadDatabaseHeader();
    }
    navCoreLock();
    switch (navJob.m_status) {
    case JOB_STARTED:
        break;
    case JOB_CANCELED:
        navTrace(navInfo, executeJobJobIsCanceledText);
        navJob.m_status = JOB_FAILED;
        navCoreUnlock();
        confirmDatabaseJob(&navJob);
        return -1;
    default:
        navTrace(xacTraceChannel, logikfehlerJobStatusText, -1, 344, navJob.m_status);
        navJob.m_status = JOB_STARTED;
        break;
    }
    navCoreUnlock();
    navTrace(navInfo, starteJobVomTypText, navJob.m_kind, getJobName(navJob.m_kind));
    if (!navDatabase->m_isValid) {
        if (navJob.m_kind == JOB_SYSTEM_UPDATE) {
            navTrace(*(const CNavTraceChannel *)0, jobTypIgnoresDbIsText, JOB_SYSTEM_UPDATE);
        } else {
            navTrace(xacTraceChannel, dbIsNotValidText, -1, 365);
            error = -1;
            goto finish;
        }
    }
    isNavJobActive = 1;
    navDatabase->m_96 = MODE_LOADING;
    if (navJob.m_minimum)
        traceStartArea();
    switch (navJob.m_kind) {
    case JOB_LAYER:
        copyChunkList(&navDatabase->m_kept, &navJob.m_request);
        error = loadUpperLayers(1);
        break;
    case JOB_LOCAL_AREA:
        if (isListEmpty(&navJob.m_request))
            updateStartChunk();
        else
            copyChunkList(&navDatabase->m_kept, &navJob.m_request);
        error = loadLocalArea(UPPER_LAYERS);
        break;
    case JOB_CALC_START:
        error = 0;
        findStartChunk(navJob.m_64);
        break;
    case JOB_LOAD:
        {
            SListIndex index;
            int chunk;
            int isStartNeeded = 0;
            int isGroupNeeded = 0;
            int start = -1;
            navDatabase->m_removed = 0;
            int group = navJob.m_group;
            if (group <= start && ((navJob.m_sections & PARTS_GLOBAL) || (navJob.m_options & PARTS_GLOBAL)))
                isGroupNeeded = 1;
            initChunkList(&navDatabase->m_kept);
            for (index.m_value = 0; index.m_value < navJob.m_request.m_count; index.m_value++) {
                chunk = navJob.m_request.m_chunks[index.m_value];
                if (chunk < 0) {
                    if ((navJob.m_sections & PARTS_CHUNK) || (navJob.m_options & PARTS_CHUNK)
                        || (navJob.m_sections & PARTS_GLOBAL) || (navJob.m_options & PARTS_GLOBAL))
                        isStartNeeded = 1;
                } else {
                    addChunk(&navDatabase->m_kept, chunk);
                }
            }
            if (isGroupNeeded | isStartNeeded) {
                findStartChunk(1);
                start = navJob.m_chunk;
                if (start < 0) {
                    navTrace(navInfo, loadFe1UnknownStartText);
                    error = -1;
                    break;
                }
                if (isGroupNeeded)
                    group = xacGetFirstBlock(start);
            }
            if (isStartNeeded) {
                navTrace(navInfo, loadStartFeTeileText, start, getChunkListText(&navJob.m_chunks, text, TEXT_SIZE),
                    navJob.m_sections, navJob.m_options);
                error = loadPage(group, start, navJob.m_layer, navJob.m_sections, navJob.m_options);
                if (error)
                    break;
                for (index.m_value = 0; index.m_value < navJob.m_chunks.m_count; index.m_value++) {
                    chunk = navJob.m_chunks.m_chunks[index.m_value];
                    if (chunk != start) {
                        int result = loadPage(group, chunk, navJob.m_layer, navJob.m_sections & PARTS_CHUNK,
                            navJob.m_options & PARTS_CHUNK);
                        if (result)
                            navTrace(xacTraceChannel, loadingFeInSurroundingFailedText, result, 524, chunk);
                    }
                }
            } else {
                error = loadPage(group, -1, -1, (int)navJob.m_sections & ~PARTS_CHUNK, (int)navJob.m_options & ~PARTS_CHUNK);
                if (error)
                    break;
            }
            navTrace(navInfo, loadZielFesTeileText, getChunkListText(&navDatabase->m_kept, text, TEXT_SIZE), navJob.m_sections,
                navJob.m_options);
            for (index.m_value = 0; index.m_value < navDatabase->m_kept.m_count; index.m_value++) {
                chunk = navDatabase->m_kept.m_chunks[index.m_value];
                error = loadPage(group, chunk, navJob.m_layer,
                    navJob.m_sections & PARTS_CHUNK, navJob.m_options & PARTS_CHUNK);
                if (error)
                    break;
            }
        }
        break;
    case JOB_LOAD_AT_POSITION:
        {
            SListIndex index;
            int isForced = navJob.m_64;
            int chunk;
            if (isForced > 0 && NAV_BIT(navJob.m_sections, 3))
                setExtendedMode(1);
            if (hasNoPoint(&navJob.m_position)) {
                traceStartArea();
                position = navJob.m_start;
                chunk = navJob.m_chunk;
                copyChunkList(&list, &navJob.m_chunks);
                if (__builtin_expect(chunk != -1 && isForced >= 0, 1)) {
                    initChunkList(&list);
                    chunk = findChunksOfPosition(position, &list, isForced);
                }
            } else {
                position = navJob.m_position;
                initChunkList(&list);
                chunk = findChunksOfPosition(position, &list, isForced);
            }
            if (getExtendedMode())
                setExtendedMode(0);
            navCoreLock();
            navJob.m_destination = position;
            navJob.m_destinationId = isForced;
            navJob.m_destinationChunk = chunk;
            copyChunkList(&navJob.m_destinations, &list);
            navJob.m_destinationTime = navTime();
            navCoreUnlock();
            if (chunk == -1) {
                navTrace(xacTraceChannel, getFeNumKoordFailedText, -1, 615, position.m_longitude, position.m_latitude);
                error = -1;
                break;
            }
            copyChunkList(&navDatabase->m_kept, &list);
            for (index.m_value = 0; index.m_value < navDatabase->m_kept.m_count; index.m_value++) {
                error = loadLayers(navDatabase->m_kept.m_chunks[index.m_value], navJob.m_layer, navJob.m_sections,
                    navJob.m_options);
                if (error)
                    goto finish;
            }
            error = 0;
        }
        break;
    case JOB_EXTERNAL_POI_INDEX:
        poi = &navDatabase->m_poi;
        navTrace(navInfo, ladeEPIText, navJob.m_name);
        error = initExternalPoi(poi, navJob.m_name);
        if (error)
            break;
        error = loadExternalPoiIndex(poi);
        break;
    case JOB_EXTERNAL_POI_BLOCK:
        {
            poi = &navDatabase->m_poi;
            int offset = navJob.m_offset;
            int size = navJob.m_size;
            navTrace(navInfo, ladeEPDText, navJob.m_name);
            error = checkExternalPoiId(poi, navJob.m_name);
            if (error)
                break;
            if (!findExternalPoi(navJob.m_name)) {
                error = -1;
                break;
            }
            if (getExternalPoiData(navJob.m_name, offset, offset + size))
                break;
            error = loadExternalPoiBlock(poi, offset, size);
        }
        break;
    case JOB_EXTERNAL_POI_CITIES:
        error = -1;
        navTrace(xacTraceChannel, extPoiNotSupportedText, -1, 741);
        break;
    case JOB_LOAD_UNSTRIPPED:
        {
            SListIndex index;
            int options = navJob.m_options;
            error = 0;
            copyChunkList(&navDatabase->m_kept, &navJob.m_request);
            for (index.m_value = 0; index.m_value < navJob.m_request.m_count; index.m_value++) {
                int chunk = navJob.m_request.m_chunks[index.m_value];
                int missing = navJob.m_sections;
                missing &= ~getLoadedLayers(-1, chunk, 1);
                if (missing) {
                    error = loadUnstrippedChunk(chunk, missing, options);
                    if (error)
                        break;
                }
            }
        }
        break;
    case JOB_INSTALL:
        error = 0;
        if (NAV_BIT(navJob.m_to, 16))
            navJob.m_to |= INSTALL_DEFAULTS;
        if (navJob.m_to & 1)
            error = installSystem(navJob.m_from, navJob.m_name, 0);
        if (NAV_BIT(navJob.m_to, 5)) {
            int result = installResources(navJob.m_from, navJob.m_name, 0);
            if (!error)
                error = result;
        }
        if (NAV_BIT(navJob.m_to, 6)) {
            int result = installTables();
            if (!error)
                error = result;
        }
        break;
    case JOB_RENAME:
        error = renameFile(navJob.m_name);
        break;
    case JOB_INSTALL_VOICE:
        error = installVoice(navJob.m_name, navJob.m_mode);
        break;
    case JOB_SYSTEM_UPDATE:
        error = executeSystemUpdate(navJob.m_name);
        break;
    case JOB_PREPARE_START:
        beginStartChunks();
        error = loadStartChunks();
        endStartChunks();
        error = finishPreparing(error);
        break;
    case JOB_PREPARE_FULL_SCOUT:
        error = prepareFullScout();
        finishPreparing(error);
        break;
    case JOB_PREPARE_CORRIDOR:
        error = loadCorridor();
        finishPreparing(error);
        break;
    case JOB_PREPARE_GENERAL_SCOUT:
        error = prepareGeneralScout(&navJob.m_scout);
        break;
    case JOB_PREPARE_QUICK_SCOUT:
        error = prepareQuickScout(&navJob.m_scout);
        break;
    default:
        navTrace(xacTraceChannel, ungueltigerJobText, -1, 890, navJob.m_kind);
        error = -1;
        break;
    }
finish:
    navDatabase->m_removed = 0;
    unlockPartNumber();
    navTrace(*(const CNavTraceChannel *)0, jobVomTypIstFertigText, navJob.m_kind, error);
    navCoreLock();
    error = getJobError(error);
    if (error)
        navJob.m_status = JOB_FAILED;
    else
        navJob.m_status = JOB_DONE;
    if ((unsigned int)(navJob.m_kind - JOB_EXTERNAL_POI_INDEX) <= 1)
        navJob.m_error = error;
    else
        navJob.m_error = error ? -1 : 0;
    isNavJobActive = 0;
    navCoreUnlock();
    confirmDatabaseJob(&navJob);
    checkJobMemory(jobFertigText);
    return error;
}
