/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 strncpy=0x0804b1ac __movstrSI12_i4=0x0804d180 atomic_set_value=0x0804b36c */
#include "navDatabase.h"

enum EJobState { JOB_IDLE, JOB_STARTED, JOB_RUNNING, JOB_CANCELED, JOB_DONE, JOB_FAILED };

enum EJobKind {
    LOAD_JOB = 11,
    LOCAL_AREA_JOB = 13,
    POSITION_JOB = 14,
    POI_INDEX_JOB = 15,
    POI_BLOCK_JOB = 16,
    INSTALL_JOB = 21,
    INSTALL_VOICE_JOB = 23,
    SYSTEM_UPDATE_JOB = 30,
    START_CHUNK_JOB = 51,
    FULL_SCOUT_JOB = 52,
    FULL_SPEECH_JOB = 53,
    GENERAL_SCOUT_JOB = 60,
    QUICK_SCOUT_JOB = 61,
    TMC_TABLE_JOB = 70
};

enum { FULL_LAYERS = 0x13fe, FULL_PARTS = 0x70013fe, ALL_PARTS = 0x13d8, UPPER_PARTS = 104, SPEECH_PARTS = 72, FULL_CHUNK = 82 };

enum { NAME_SIZE = 32, MAX_GROUPS = 128, POWER_DOWN = -111, POWER_DOWN_EVENT = 4 };

struct STmcTableJob {
    int m_kind;
    int m_4;
    char m_tables[132];
    short m_country;
    short m_table;
    int m_144;
    int m_148;
    int m_152;
};

void initDatabaseJob(SDatabaseJob *job) __asm__("FUN_08eb01d4");
void confirmDatabaseJob(const SDatabaseJob *job) __asm__("FUN_08eb04d0");
const char *getJobName(int kind) __asm__("FUN_08eb0268");
int startNavJob(const SDatabaseJob *job) __asm__("FUN_08eb03a4");
int getActiveJobState(unsigned int state) __asm__("FUN_08eb12f4");
void initTmcTableJob(STmcTableJob *job) __asm__("FUN_08eb136c");
int startTmcTableJob(const STmcTableJob *job) __asm__("FUN_08eb13d0");
void copyTmcTables(char *tables, const void *source) __asm__("FUN_08eaa368");
void copyScoutParameters(SScoutParameters *parameters, const SScoutParameters *source) __asm__("FUN_08ecb45c");
void addChunk(SChunkList *list, int chunk) __asm__("FUN_08ea9118");
int fillChunkList(SChunkList *list, int count, const short *chunks) __asm__("FUN_08ea8fd0");
int databaseVersion() __asm__("FUN_08235cbc");
int isJobVirtual() __asm__("FUN_08ebce4c");
int getLoadedLayers(int group, int chunk, int layer) __asm__("FUN_08ebd3ec");
int hasPartNumbers() __asm__("FUN_08f4a7ec");
int getPartNumber() __asm__("FUN_08ead768");
int hasPartNumber(short chunk, int number) __asm__("FUN_08f4a8fc");
void cancelRunningJob() __asm__("FUN_08ec56b8");
int areChunksComplete(int group, int count, const short *chunks, int layer, int parts) __asm__("FUN_08ebda78");
int cancelDatabaseJob(short level) __asm__("FUN_08ebc958");
int breakDatabaseJob() __asm__("FUN_08ebca54");
void copyDatabaseStatus(SNavJob *status) __asm__("FUN_08ebcaa8");
int getInsertedCd(int *isAsynchronous, int *part) __asm__("FUN_08ebcb18");
int getInsertedCdInfo(int *isAsynchronous, int *part, int *navCd) __asm__("FUN_08ebcb6c");
int getDatabaseJobState() __asm__("FUN_08ebcc00");
int getStartHeading(short *chunk, int *heading) __asm__("FUN_08ebcc84");
int getStartPosition(short *chunk, int *time, SDatabasePosition *position, int *heading) __asm__("FUN_08ebccdc");
void getDestination(SDatabasePosition *position, int *id, short *chunk, SChunkList *chunks, int *time) __asm__("FUN_08ebcd60");
int loadLocalArea(short chunk) __asm__("FUN_08ebcdec");
int loadPosition(SDatabasePosition position, int mode, short layer, unsigned int sections, unsigned int options)
    __asm__("FUN_08ebce90");
int installDatabase(int from, int to, const char *name) __asm__("FUN_08ebcf0c");
int installVoice(const char *name, int mode) __asm__("FUN_08ebcf70");
int updateSystem(const char *version) __asm__("FUN_08ebcfd0");
int prepareFullScoutJob(int startTime, int endTime) __asm__("FUN_08ebd03c");
int prepareFullSpeechJob(int size, const SScoutParameters *parameters, int count, int limit, int startTime, int endTime)
    __asm__("FUN_08ebd08c");
int prepareStartChunkJob(int startTime, int endTime) __asm__("FUN_08ebd208");
int prepareQuickScoutJob(const SScoutParameters *parameters, int startTime, int endTime) __asm__("FUN_08ebd258");
int prepareGeneralScoutJob(const SScoutParameters *parameters, int startTime, int endTime) __asm__("FUN_08ebd2c0");
int loadTmcTables(const void *tables, short country, short table, int part, int mode) __asm__("FUN_08ebd380");
int checkLoadRequest(int group, int chunk, int layer, int parts) __asm__("FUN_08ebd674");
int loadChunk(int group, int chunk, int layer, int parts, int options) __asm__("FUN_08ebd734");
int getCommonLayers(int group, int count, const short *chunks, int layer) __asm__("FUN_08ebd9b8");
int loadChunks(int group, int count, const short *chunks, int layer, int parts, int options) __asm__("FUN_08ebda98");
int areChunksLoaded(int group, int count, const short *chunks) __asm__("FUN_08ebdb94");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int loadPoiIndex(const char *name) __asm__("FUN_08ebdd24");
int loadPoiBlock(const char *name, int offset, int size) __asm__("FUN_08ebdda8");
extern "C" int atomic_set_value(int *target, int bits);
extern "C" void *memcpy(void *target, const void *source, unsigned int size);
extern "C" char *strncpy(char *target, const char *source, unsigned int size);

extern int databaseEvents __asm__("d_09d11b3c");
extern int speechScoutSize __asm__("d_09d225a8");
extern int speechScoutCount __asm__("d_09d225a4");
extern int speechScoutLimit __asm__("d_09d225a0");
extern short loadError __asm__("d_09a5be90");

extern const char acdbmJobCancelIllegalCancelText[] __asm__("s_09892de0");
extern const char acdbmJobCancelSendingConfirmationText[] __asm__("s_09892e6c");
extern const char acdbmJobCancelNewJobText[] __asm__("s_09892ea8");
extern const char acdbmGetStatusStatusPtrText[] __asm__("s_09892ed4");
extern const char jobSystemUpdateToVersionText[] __asm__("s_09893120");
extern const char illegalFeNumText[] __asm__("s_09893144");
extern const char illegalLayerNumText[] __asm__("s_098931b8");
extern const char illegalFegruppeText[] __asm__("s_09893230");
extern const char acdbmJobLoadGroupFeText[] __asm__("s_098932a4");
extern const char acdbmWhatIsLoadedMultipleText[] __asm__("s_098934d8");
extern const char acdbmJobLoadMultipleFeText[] __asm__("s_09893574");
extern const char anzFeTooMuchText[] __asm__("s_098935c8");
extern const char acdbmIsFeLoadedForText[] __asm__("s_0989363c");
extern const char requestPowerDownCancelRunningText[] __asm__("s_098936cc");
extern const char nULLPointerText[] __asm__("s_098936f4");
extern const char jobLoadExtPoiIndexText[] __asm__("s_09893764");
extern const char jobLoadExtPoiDatenText[] __asm__("s_09893780");

int cancelDatabaseJob(short level)
{
    SDatabaseJob job;
    int isCanceled = 0;
    if (level < 1 || level > 2)
        XAC_TRACE(acdbmJobCancelIllegalCancelText, -1, 194, level);
    initDatabaseJob(&job);
    navCoreLock();
    if (navJob.m_status == JOB_STARTED || __builtin_expect(navJob.m_status == JOB_RUNNING && level > 1, 1)) {
        if (isNavJobActive == 1) {
            navJob.m_status = JOB_CANCELED;
        } else {
            navJob.m_status = JOB_FAILED;
            isCanceled = 1;
            memcpy(&job, &navJob, sizeof(SDatabaseJob));
        }
    }
    int state = navJob.m_status;
    navCoreUnlock();
    if (isCanceled) {
        confirmDatabaseJob(&job);
        navTrace(navInfo, acdbmJobCancelSendingConfirmationText, job.m_kind, getJobName(job.m_kind));
    }
    navTrace(navInfo, acdbmJobCancelNewJobText, level, state);
    return state;
}

int breakDatabaseJob()
{
    navCoreLock();
    int state = getActiveJobState(navJob.m_status);
    navJob.m_status = state;
    if (!state)
        initDatabaseJob(&navJob);
    navCoreUnlock();
    return state;
}

void copyDatabaseStatus(SNavJob *status)
{
    if (!status) {
        navTrace(xacTraceChannel, acdbmGetStatusStatusPtrText, -1, 292);
        return;
    }
    navCoreLock();
    memcpy(status, &navJob, sizeof(SNavJob));
    status->m_version = databaseVersion();
    navCoreUnlock();
}

int getInsertedCd(int *isAsynchronous, int *part)
{
    navCoreLock();
    short hasNavCd = navJob.m_hasNavCd;
    if (isAsynchronous)
        *isAsynchronous = navJob.m_isAsynchronous;
    if (part)
        *part = navJob.m_part;
    navCoreUnlock();
    return hasNavCd;
}

int getInsertedCdInfo(int *isAsynchronous, int *part, int *navCd)
{
    navCoreLock();
    short hasNavCd = navJob.m_hasNavCd;
    if (isAsynchronous)
        *isAsynchronous = navJob.m_isAsynchronous;
    if (part)
        *part = navJob.m_part;
    if (navCd)
        *navCd = navJob.m_navCd;
    navCoreUnlock();
    return hasNavCd;
}

int getDatabaseJobState()
{
    navCoreLock();
    int state = navJob.m_status;
    navCoreUnlock();
    return state;
}

int getStartHeading(short *chunk, int *heading)
{
    navCoreLock();
    short start = navJob.m_chunk;
    if (chunk)
        *chunk = start;
    if (heading)
        *heading = navJob.m_heading;
    navCoreUnlock();
    if (start < 0)
        return -1;
    return 0;
}

int getStartPosition(short *chunk, int *time, SDatabasePosition *position, int *heading)
{
    navCoreLock();
    short start = navJob.m_chunk;
    if (chunk)
        *chunk = start;
    if (time)
        *time = navJob.m_time;
    if (position)
        *position = navJob.m_start;
    if (heading)
        *heading = navJob.m_heading;
    navCoreUnlock();
    if (start < 0)
        return -1;
    return 0;
}

void getDestination(SDatabasePosition *position, int *id, short *chunk, SChunkList *chunks, int *time)
{
    navCoreLock();
    if (position)
        *position = navJob.m_destination;
    if (id)
        *id = navJob.m_destinationId;
    if (chunk)
        *chunk = navJob.m_destinationChunk;
    if (chunks)
        *chunks = navJob.m_destinations;
    if (time)
        *time = navJob.m_destinationTime;
    navCoreUnlock();
}

int loadLocalArea(short chunk)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_kind = LOCAL_AREA_JOB;
    job.m_isAsynchronous = 1;
    job.m_minimum = 1;
    initChunkList(&job.m_request);
    if (chunk >= 0)
        addChunk(&job.m_request, chunk);
    return startNavJob(&job);
}

int loadPosition(SDatabasePosition position, int mode, short layer, unsigned int sections, unsigned int options)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_kind = POSITION_JOB;
    job.m_layer = layer;
    job.m_position = position;
    job.m_64 = mode;
    job.m_sections = sections;
    job.m_options = options;
    job.m_isAsynchronous = 1;
    job.m_minimum = 1;
    return startNavJob(&job);
}

int installDatabase(int from, int to, const char *name)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_kind = INSTALL_JOB;
    job.m_from = from;
    job.m_to = to;
    job.m_isAsynchronous = 1;
    job.m_minimum = 0;
    if (name)
        strncpy(job.m_name, name, NAME_SIZE);
    return startNavJob(&job);
}

int installVoice(const char *name, int mode)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_kind = INSTALL_VOICE_JOB;
    job.m_isAsynchronous = 1;
    job.m_minimum = 0;
    if (name)
        strncpy(job.m_name, name, NAME_SIZE);
    job.m_mode = mode;
    return startNavJob(&job);
}

int updateSystem(const char *version)
{
    SDatabaseJob job;
    navTrace(navInfo, jobSystemUpdateToVersionText, version);
    initDatabaseJob(&job);
    job.m_kind = SYSTEM_UPDATE_JOB;
    job.m_isAsynchronous = 1;
    job.m_minimum = 0;
    if (version)
        strncpy(job.m_name, version, NAME_SIZE);
    return startNavJob(&job);
}

int prepareFullScoutJob(int startTime, int endTime)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_startTime = startTime;
    job.m_endTime = endTime;
    job.m_kind = FULL_SCOUT_JOB;
    job.m_isAsynchronous = 2;
    job.m_minimum = 1;
    return startNavJob(&job);
}

int prepareFullSpeechJob(int size, const SScoutParameters *parameters, int count, int limit, int startTime, int endTime)
{
    SDatabaseJob job;
    navCoreLock();
    if (navJob.m_status) {
        navCoreUnlock();
        return -2;
    }
    speechScoutSize = size;
    speechScoutCount = count;
    speechScoutLimit = limit;
    initDatabaseJob(&job);
    job.m_startTime = startTime;
    job.m_endTime = endTime;
    job.m_kind = FULL_SPEECH_JOB;
    job.m_isAsynchronous = 2;
    job.m_minimum = 1;
    if (parameters)
        copyScoutParameters(&job.m_scout, parameters);
    int result = startNavJob(&job);
    navCoreUnlock();
    return result;
}

int prepareStartChunkJob(int startTime, int endTime)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_startTime = startTime;
    job.m_endTime = endTime;
    job.m_kind = START_CHUNK_JOB;
    job.m_isAsynchronous = 2;
    job.m_minimum = 1;
    return startNavJob(&job);
}

int prepareQuickScoutJob(const SScoutParameters *parameters, int startTime, int endTime)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_startTime = startTime;
    job.m_endTime = endTime;
    job.m_kind = QUICK_SCOUT_JOB;
    job.m_isAsynchronous = 2;
    job.m_minimum = 0;
    copyScoutParameters(&job.m_scout, parameters);
    return startNavJob(&job);
}

int prepareGeneralScoutJob(const SScoutParameters *parameters, int startTime, int endTime)
{
    SDatabaseJob job;
    initDatabaseJob(&job);
    job.m_startTime = startTime;
    job.m_endTime = endTime;
    job.m_kind = GENERAL_SCOUT_JOB;
    job.m_isAsynchronous = 2;
    job.m_minimum = 1;
    copyScoutParameters(&job.m_scout, parameters);
    return startNavJob(&job);
}

int loadTmcTables(const void *tables, short country, short table, int part, int mode)
{
    STmcTableJob job;
    initTmcTableJob(&job);
    job.m_148 = part;
    job.m_152 = mode;
    job.m_kind = TMC_TABLE_JOB;
    job.m_country = country;
    job.m_table = table;
    copyTmcTables(job.m_tables, tables);
    return startTmcTableJob(&job);
}

inline int isGroup(int group)
{
    if (group >= 0 && group < MAX_GROUPS)
        return 1;
    return 0;
}

int checkLoadRequest(int group, int chunk, int layer, int parts)
{
    if (chunk != -1) {
        if (chunk < 0 || xacHeader->m_chunkCount <= chunk) {
            XAC_TRACE(illegalFeNumText, -1, 1732, chunk);
            return -1;
        }
        if ((short)layer < 1 || (short)layer > 4) {
            XAC_TRACE(illegalLayerNumText, -1, 1738, layer);
            return -1;
        }
    } else if (parts & FULL_LAYERS) {
        return 0;
    }
    if (group != -1 && !isGroup(group)) {
        XAC_TRACE(illegalFegruppeText, -1, 1764, group);
        return -1;
    }
    return (parts & ~getLoadedLayers(group, chunk, layer)) == 0;
}

int loadChunk(int group, int chunk, int layer, int parts, int options)
{
    SDatabaseJob job;
    navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadGroupFeText, group, chunk, layer, parts, options);
    int result = checkLoadRequest(group, chunk, layer, parts);
    if (result < 0)
        return result;
    if (result > 0 && isJobVirtual() == 1)
        return 0;
    initDatabaseJob(&job);
    job.m_kind = LOAD_JOB;
    job.m_group = group;
    if (layer != -1) {
        initChunkList(&job.m_request);
        addChunk(&job.m_request, chunk);
    }
    job.m_layer = layer;
    job.m_sections = parts;
    job.m_options = options;
    job.m_isAsynchronous = 1;
    if ((parts | options) & FULL_PARTS)
        job.m_minimum = 1;
    else
        job.m_minimum = 0;
    return startNavJob(&job);
}

int getCommonLayers(int group, int count, const short *chunks, int layer)
{
    if (!isXacLoaded)
        return 0;
    if (!chunks) {
        navTrace(xacTraceChannel, acdbmWhatIsLoadedMultipleText, -1, 2032);
        return 0;
    }
    if ((short)layer < 1 || (short)layer > 4) {
        XAC_TRACE(illegalLayerNumText, -1, 2038, layer);
        return 0;
    }
    int layers = layer == 1 ? ALL_PARTS : UPPER_PARTS;
    for (short i = 0; i < count; i++)
        layers &= getLoadedLayers(-1, chunks[i], layer);
    return getLoadedLayers(group, -1, -1) | layers;
}

int loadChunks(int group, int count, const short *chunks, int layer, int parts, int options)
{
    SDatabaseJob job;
    navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadMultipleFeText, group, count, layer, parts, options);
    initDatabaseJob(&job);
    int error = fillChunkList(&job.m_request, count, chunks);
    if (error) {
        XAC_TRACE(anzFeTooMuchText, error, 814, count);
        return error;
    }
    int result = areChunksComplete(group, count, chunks, layer, parts);
    if (result < 0)
        return result;
    if (result > 0 && isJobVirtual() == 1)
        return 0;
    job.m_kind = LOAD_JOB;
    job.m_group = group;
    job.m_layer = layer;
    job.m_sections = parts;
    job.m_options = options;
    job.m_isAsynchronous = 1;
    job.m_minimum = 1;
    return startNavJob(&job);
}

int areChunksLoaded(int group, int count, const short *chunks)
{
    int layers;
    if (!chunks) {
        navTrace(xacTraceChannel, acdbmIsFeLoadedForText, -1, 1976);
        return -1;
    }
    if (hasPartNumbers()) {
        for (short i = 0; i < count; i++) {
            short chunk = chunks[i];
            layers = getLoadedLayers(-1, chunk, 1);
            if (hasPartNumber(chunk, getPartNumber()) > 0) {
                layers &= FULL_CHUNK;
                if (layers != FULL_CHUNK)
                    return 0;
            } else {
                layers &= SPEECH_PARTS;
                if (layers != SPEECH_PARTS)
                    return 0;
            }
        }
        return 1;
    }
    layers = getCommonLayers(group, count, chunks, 1);
    layers &= SPEECH_PARTS;
    return layers == SPEECH_PARTS;
}

inline int isEventSet(int event)
{
    return (atomic_set_value(&databaseEvents, 0) & event) != 0;
}

inline short isPowerDownRequested()
{
    return isEventSet(POWER_DOWN_EVENT);
}

int getLoadError(int error)
{
    if (!loadError && navJob.m_status == JOB_CANCELED && isNavJobActive == 1)
        loadError = 1;
    if (loadError)
        return loadError;
    if (isPowerDownRequested()) {
        navTrace(navInfo, requestPowerDownCancelRunningText);
        cancelRunningJob();
        loadError = POWER_DOWN;
        return POWER_DOWN;
    }
    return error;
}

int loadPoiIndex(const char *name)
{
    SDatabaseJob job;
    if (!name) {
        navTrace(xacTraceChannel, nULLPointerText, -1, 2254);
        return -1;
    }
    navTrace(navInfo, jobLoadExtPoiIndexText, name);
    initDatabaseJob(&job);
    job.m_kind = POI_INDEX_JOB;
    job.m_isAsynchronous = 1;
    job.m_minimum = 0;
    strncpy(job.m_name, name, NAME_SIZE);
    return startNavJob(&job);
}

int loadPoiBlock(const char *name, int offset, int size)
{
    SDatabaseJob job;
    if (!name) {
        navTrace(xacTraceChannel, nULLPointerText, -1, 2287);
        return -1;
    }
    navTrace(navInfo, jobLoadExtPoiDatenText, name, offset, size);
    initDatabaseJob(&job);
    job.m_kind = POI_BLOCK_JOB;
    job.m_isAsynchronous = 1;
    job.m_minimum = 0;
    strncpy(job.m_name, name, NAME_SIZE);
    job.m_offset = offset;
    job.m_size = size;
    return startNavJob(&job);
}
