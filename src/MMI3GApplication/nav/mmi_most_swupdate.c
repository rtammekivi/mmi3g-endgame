/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 strcpy=0x08048cd0 strchr=0x0804ce00 strncpy=0x0804b1ac memcpy=0x08049910 */
#include "mmiMostJob.h"

enum EUpdateOrder { ORDER_ACLINE = 2, ORDER_OPERATION = 4, ORDER_UPDATE = 14 };
enum { TRIPS = 8, SPACE_FLAGS = 324, UPDATE_ERROR = 14, EVENT_SIZE = 20 };

extern const short *characterTypes __asm__("d_09a610f0");
extern const char s_noCause[] __asm__("s_09a21180");
extern const char s_jobEvent[] __asm__("s_09a21184");
extern const char s_noVersion[] __asm__("s_09a21190");
extern const char s_newInterface[] __asm__("s_09a21194");
extern const char s_operation[] __asm__("s_09a211a4");
extern const char s_acline[] __asm__("s_09a211c0");
extern const char s_navigationInfo[] __asm__("s_09a213d8");
extern const char s_check[] __asm__("s_09a213e8");
extern const char s_noNavigation[] __asm__("s_09a21400");
extern const char s_mapInfo[] __asm__("s_09a21410");
extern const char s_noMap[] __asm__("s_09a21420");
extern const char s_stillNoNavigation[] __asm__("s_09a21430");
extern const char s_navigationVersion[] __asm__("s_09a21440");
extern const char s_mapVersion[] __asm__("s_09a21458");
extern const char s_unitVersion[] __asm__("s_09a21470");
extern const char s_modemVersion[] __asm__("s_09a21488");
extern const char s_requested[] __asm__("s_09a214a0");
extern const char s_errorLine[] __asm__("s_09a214b8");
extern const char s_noResult[] __asm__("s_09a21524");
extern const char s_activeDisc[] __asm__("s_09a2153c");
extern const char s_updateDisc[] __asm__("s_09a21554");
extern const char s_noVersions[] __asm__("s_09a2156c");
extern const char s_updateVersion[] __asm__("s_09a21584");
extern const char s_noUpdateVersion[] __asm__("s_09a2159c");
extern const char s_line[] __asm__("s_09a211c8");
extern const char s_updateJob[] __asm__("s_09a21240");
extern const char s_noJob[] __asm__("s_09a21254");
extern const char s_nested[] __asm__("s_09a21264");
extern const char s_startedUpdate[] __asm__("s_09a2127c");
extern const char s_failed[] __asm__("s_09a21298");
extern const char s_finished[] __asm__("s_09a212b4");
extern const char s_mainPage[] __asm__("s_09a212a8");
extern const char s_update[] __asm__("s_09a212ec");
extern const char s_errorText[] __asm__("s_09a212fc");
extern const char s_notLoaded[] __asm__("s_09a21304");

typedef struct SMostInfoIterator {
    int m_values[12];
} SMostInfoIterator;

enum { VERSION_MAP = 1, VERSION_NAVIGATION, VERSIONS_ORDER = 16, VERSIONS_RESULT, STATE_UPDATE = 8, STATE_CHECK = 13, NO_ENTRY = -102 };

char *strncpy(char *target, const char *source, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
int initDbInfoIterator(SMostInfoIterator *iterator, int disc, const char *pattern) __asm__("FUN_08e99c20");
int getNextDbInfo(SMostInfoIterator *iterator, char *text, int size) __asm__("FUN_08e99d08");
int getInsertState(void) __asm__("FUN_08e8be80");
int isDiscSet(void) __asm__("FUN_08eb3b9c");
const char *getSoftwareLabel(void) __asm__("FUN_08e99ea8");
const char *getDiscLabel(void) __asm__("FUN_08e99e7c");
int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
char *strchr(const char *text, int character);
int *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int registerXacInterface(void) __asm__("FUN_0827ce48");
void readCountries(void) __asm__("FUN_09390b74");
int selectDefaultCountry(void) __asm__("FUN_09390be8");
int isUpdateIdle(void) __asm__("FUN_093a0db4");
int waitForSpeech(int time, int mode) __asm__("FUN_09392368");
int updateSystem(const char *version) __asm__("FUN_08ebcfd0");
void logEvent(const char *text) __asm__("FUN_08ec9310");

int mostStartUpdate(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09398620");
int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09398844");
int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09398914");
int copyWord(char *target, int size, const char *source) __asm__("FUN_093989f4");
int findWord(const char *list, const char *word, int value) __asm__("FUN_09398a88");
const char *readVersion(const char *text, const char *map, const char *navigation, const char *unit, const char *modem,
    SMostVersion *version) __asm__("FUN_09398b3c");
void mostCheckVersions(SMostOwner *owner) __asm__("FUN_09398edc");
int mostSendVersions(SMostOwner *owner, SMostEvent *event, int isOrder) __asm__("FUN_093991b4");

int mostStartUpdate(SMostOwner *owner, SMostEvent *event)
{
    SMostJob job;
    SMostContext *context = owner->m_context;
    const char *cause = s_noCause;
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    data[0] = 0;
    data[4] = 0;
    data[1] = context->m_order->m_type;
    data[3] = context->m_order->m_id;
    initJob(&job, owner, event, s_jobEvent, 6, 2);
    strcpy(job.m_92, s_noVersion);
    switch (context->m_order->m_type) {
    case ORDER_UPDATE: {
        data[2] = 15;
        cause = s_newInterface;
        const char *version = strchr(context->m_order->m_data + 20, '[');
        if (version) {
            unsigned i;
            for (i = 0; i < 31 && version[i] && version[i] != ']'; i++)
                job.m_92[i] = version[i];
            job.m_92[i] = 0;
        }
        break;
    }
    case ORDER_OPERATION:
        cause = s_operation;
        data[2] = 5;
        break;
    case ORDER_ACLINE:
        cause = s_acline;
        data[2] = 3;
        break;
    default:
        navTrace(&mostError, s_line, 174, 0);
        data[2] = data[1] + 1;
        break;
    }
    if (isUpdateIdle()) {
        navTrace(&mostInfo, s_updateJob, job.m_92, cause);
        int state = startJob(jobQueue, &job);
        if (state != 1) {
            navTrace(&mostError, s_line, 182, s_noJob);
            return -1;
        }
        data[4] = state;
    } else {
    navTrace(&mostNotice, s_nested);
    waitForSpeech(500, 2);
    int result = updateSystem(job.m_92);
    if (result > 0) {
        navTrace(&mostInfo, s_startedUpdate);
        return 0;
    }
    if (result < 0) {
        navTrace(&mostWarning, s_failed);
        logEvent(s_failed);
        openPage(owner, 0, s_mainPage);
        return 0;
    }
    navTrace(&mostInfo, s_finished);
    openPage(owner, 0, s_mainPage);
    }
    return 0;
}

int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    int result = mostCheckAnswer(owner, answer);
    switch (result) {
    default:
        return -4;
    case 0:
        *data = 1;
        openPage(owner, 0, s_mainPage);
        return 0;
    case 1:
    case 2:
    case 3:
        return 1;
    }
}

int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    if (!data[0]) {
        navTrace(&mostWarning, s_update, s_errorText);
        mostSendText(owner, UPDATE_ERROR, data[3], -1, s_notLoaded);
    }
    for (int i = 0; i < TRIPS; i++) {
        mostResetTrip(&mostGlobals.m_memory->m_trips[i], 1);
        mostGlobals.m_memory->m_tripStates[i] = 0;
    }
    mostGlobals.m_memory->m_434628 = 0;
    mostGlobals.m_memory->m_state = 0;
    mostGlobals.m_memory->m_434636 = 0;
    registerXacInterface();
    readCountries();
    selectDefaultCountry();
    return 0;
}

int copyWord(char *target, int size, const char *source)
{
    int i;
    if (*source == '"') {
        source++;
        for (i = 0; i < size && source[i] && source[i] != '"'; i++)
            target[i] = source[i];
    } else {
        for (i = 0; i < size && source[i] && source[i] != ',' && !(characterTypes[source[i]] & SPACE_FLAGS); i++)
            target[i] = source[i];
    }
    if (i == size)
        target[--i] = 0;
    else
        target[i] = 0;
    return i;
}

int findWord(const char *list, const char *word, int value)
{
    char text[50];
    int length;
    int isValid = list && word;
    if (isValid) {
    while ((length = copyWord(text, sizeof(text), list)) > 0) {
        list += length;
        if (!strcmp(text, word))
            return value;
        while (*list) {
            if (*list == ',') {
                list++;
                while (characterTypes[*list] & SPACE_FLAGS)
                    list++;
                break;
            }
            if (characterTypes[*list] & SPACE_FLAGS)
                return 0;
            list++;
        }
    }
    }
    return 0;
}

static inline int hasVersions(const SMostVersions *versions)
{
    return versions->m_unit.m_major[0] && versions->m_modem.m_major[0];
}

void mostCheckVersions(SMostOwner *owner)
{
    char text[500];
    SMostInfoIterator iterator;
    const char *map;
    const char *navigation;
    const char *unit;
    const char *modem;
    int isKnown;
    SMostVersions *versions = &owner->m_context->m_versions;
    if (hasVersions(versions)) {
        isKnown = 1;
        map = versions->m_map.m_major;
        navigation = versions->m_navigation.m_major;
        unit = versions->m_unit.m_major;
        modem = versions->m_modem.m_major;
    } else {
        isKnown = 0;
        map = navigation = unit = modem = 0;
    }
    if (owner->m_context->m_versions.m_navigation.m_type != VERSION_NAVIGATION) {
        initDbInfoIterator(&iterator, 1, s_navigationInfo);
        if (getNextDbInfo(&iterator, text, sizeof(text))
            || !readVersion(text, 0, 0, 0, 0, &owner->m_context->m_versions.m_navigation)) {
            if (owner->m_context->m_versions.m_navigation.m_type) {
                navTrace(&mostWarning, s_check, s_noNavigation);
                owner->m_context->m_versions.m_navigation.m_type = 0;
            }
        }
    }
    if (owner->m_context->m_versions.m_map.m_type != VERSION_MAP || isKnown) {
        initDbInfoIterator(&iterator, 1, s_mapInfo);
        if (getNextDbInfo(&iterator, text, sizeof(text))
            || !readVersion(text, map, navigation, unit, modem, &owner->m_context->m_versions.m_map)) {
            if (owner->m_context->m_versions.m_map.m_type) {
                navTrace(&mostWarning, s_check, s_noMap);
                memcpy(&owner->m_context->m_versions.m_map, &owner->m_context->m_oldMap, sizeof(SMostVersion));
            }
        }
    }
    if (owner->m_context->m_versions.m_navigation.m_type != VERSION_NAVIGATION || isKnown) {
        initDbInfoIterator(&iterator, 1, s_navigationInfo);
        if (getNextDbInfo(&iterator, text, sizeof(text))
            || !readVersion(text, map, navigation, unit, modem, &owner->m_context->m_versions.m_navigation)) {
            if (owner->m_context->m_versions.m_navigation.m_type) {
                navTrace(&mostWarning, s_check, s_stillNoNavigation);
                memcpy(&owner->m_context->m_versions.m_navigation, &owner->m_context->m_oldNavigation, sizeof(SMostVersion));
            }
        }
    }
    navTrace(&mostInfo, s_navigationVersion, versions->m_navigation.m_major, versions->m_navigation.m_full,
        versions->m_navigation.m_type, versions->m_navigation.m_flags);
    navTrace(&mostInfo, s_mapVersion, versions->m_map.m_major, versions->m_map.m_full, versions->m_map.m_type,
        versions->m_map.m_flags);
    navTrace(&mostInfo, s_unitVersion, versions->m_unit.m_major, versions->m_unit.m_full, versions->m_unit.m_type,
        versions->m_unit.m_flags);
    navTrace(&mostInfo, s_modemVersion, versions->m_modem.m_major, versions->m_modem.m_full, versions->m_modem.m_type,
        versions->m_modem.m_flags);
}

static inline int readUpdateVersion(SMostOwner *owner, SMostVersion *version)
{
    char text[500];
    SMostInfoIterator iterator;
    SMostVersions *versions = &owner->m_context->m_versions;
    if (!versions->m_unit.m_major[0] || !versions->m_modem.m_major[0]) {
        navTrace(&mostWarning, s_noVersions);
        return 0;
    }
    initDbInfoIterator(&iterator, 0, s_navigationInfo);
    int error = getNextDbInfo(&iterator, text, sizeof(text));
    if (!error && readVersion(text, versions->m_map.m_major, versions->m_navigation.m_major, versions->m_unit.m_major,
                versions->m_modem.m_major, version)) {
        navTrace(&mostInfo, s_updateVersion, version->m_major, version->m_full, version->m_type, version->m_flags);
        return 1;
    } else if (error == NO_ENTRY) {
        memcpy(version, &owner->m_context->m_oldUpdate, sizeof(SMostVersion));
        return 1;
    }
    navTrace(&mostWarning, s_noUpdateVersion);
    return 0;
}

int mostSendVersions(SMostOwner *owner, SMostEvent *event, int isOrder)
{
    SMostContext *context = owner->m_context;
    int isNew = 0;
    int state = getInsertState();
    if (isOrder) {
        navTrace(&mostInfo, s_requested);
        if (context->m_order->m_type == VERSIONS_ORDER) {
            memcpy(&context->m_versions.m_unit, context->m_order->m_data, sizeof(SMostVersion));
            memcpy(&context->m_versions.m_modem, context->m_order->m_data + sizeof(SMostVersion), sizeof(SMostVersion));
        } else {
            navTrace(&mostError, s_line, 626, context->m_order->m_type);
        }
    }
    mostCheckVersions(owner);
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_errorLine, 633, s_noResult);
        return -4;
    }
    result->m_type = VERSIONS_RESULT;
    result->m_id = isOrder ? context->m_order->m_id : 0;
    SMostVersions *versions = (SMostVersions *)result->m_data;
    versions->m_disc[0] = 0;
    versions->m_updateDisc[0] = 0;
    memcpy(versions, &context->m_versions, sizeof(SMostVersions));
    const char *label = getSoftwareLabel();
    if (!label) {
        navTrace(&mostNotice, s_line, 646, 0);
        label = s_noCause;
    }
    strncpy(versions->m_disc, label, sizeof(versions->m_disc));
    navTrace(&mostInfo, s_activeDisc, versions->m_disc);
    if (!isDiscSet() && state == STATE_CHECK)
        isNew = 1;
    if (state == STATE_UPDATE || isNew) {
        label = getDiscLabel();
        if (!label) {
            navTrace(&mostNotice, s_line, 659, 0);
            label = s_noCause;
        }
        strncpy(versions->m_updateDisc, label, sizeof(versions->m_updateDisc));
        navTrace(&mostInfo, s_updateDisc, versions->m_updateDisc);
        versions->m_isUpdate = readUpdateVersion(owner, &versions->m_update);
    }
    mostSendResult(owner);
    return 0;
}
