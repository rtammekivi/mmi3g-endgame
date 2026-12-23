/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmCorridor.h"
#include "dbmLayers.h"
#include "dbmTrace.h"

enum { NO_FE = -1, TARGET_AREA = -2, MAX_STEPS = 126, HAS_RING = 4, JOB_FAILED = -1, LAYER_FREED = -2 };
enum { BASE_PARTS = 88, ZEN_PARTS = 0x1380, ALL_PARTS = 0x13d8 };
enum { LAYERS_IDLE = 1, LAYERS_LOADING = 2, LAYERS_SCOUT = 4 };

struct SExternalPoi;

extern const char s_loadLayers[] __asm__("s_0989d448");
extern const char s_illegalState[] __asm__("s_0989d468");
extern const char s_removePoi[] __asm__("s_0989d4dc");
extern const char s_walkSteps[] __asm__("s_0989d508");
extern const char s_noWalk[] __asm__("s_0989d548");
extern const char s_longDistance[] __asm__("s_0989d578");
extern const char s_noRing[] __asm__("s_0989d5a0");
extern const char s_ringLoaded[] __asm__("s_0989d5d0");
extern const char s_layer3Loaded[] __asm__("s_0989d600");
extern const char s_noLayer3Memory[] __asm__("s_0989d62c");
extern const char s_noRingMemory[] __asm__("s_0989d658");
extern const char s_reserve[] __asm__("s_0989d68c");
extern const char s_reserveFakes[] __asm__("s_0989d6b4");
extern const char s_reserveRemoves[] __asm__("s_0989d6dc");
extern const char s_removeTargetZen[] __asm__("s_0989d708");
extern const char s_removeStartZen[] __asm__("s_0989d734");
extern const char s_emergency[] __asm__("s_0989d760");
extern const char s_restoreTarget[] __asm__("s_0989d79c");
extern const char s_restoreStartZen[] __asm__("s_0989d7c0");
extern const char s_restoreTargetZen[] __asm__("s_0989d7ec");

int removeExternalPoi(SExternalPoi *poi) __asm__("FUN_08eb6f90");
int unloadCorridor() __asm__("FUN_08eb5868");
int maximumFeSteps() __asm__("FUN_08ec8544");
int firstArea(int number) __asm__("FUN_08ecbb80");
int startPosition(short *fe, int *time, void *position, int *heading) __asm__("FUN_08ebccdc");
int isDbmLocked(int fe, int layer) __asm__("FUN_08ea3760");
int removeUpperLayers() __asm__("FUN_08eaf88c");
int unloadParts(int fe, int layer, int parts) __asm__("FUN_08ec4430");
int isDatabaseStripped() __asm__("FUN_08eb3b9c");
int loadFe(int fe, int layer, int parts, int optionalParts) __asm__("FUN_08eb6678");
int loadCorridorLayers(int state) __asm__("FUN_08ec8c24");

static inline int isTargetFar()
{
    int limit = maximumFeSteps();
    int fe = s_startFe;
    if (fe == NO_FE)
        return 0;
    int targetFe = firstArea(TARGET_AREA);
    if (targetFe == NO_FE)
        return 0;
    if (limit >= cachedFeSteps(fe, targetFe, limit))
        return 0;
    return 1;
}

static inline int isWalkPossible()
{
    short startFe;
    if (startPosition(&startFe, 0, 0, 0))
        return 1;
    int targetFe = firstArea(TARGET_AREA);
    if (targetFe == NO_FE)
        return 1;
    int steps = countFeSteps(startFe, targetFe);
    if (steps > MAX_STEPS) {
        dbmTrace(&traceDbm, s_noWalk, startFe, targetFe);
        return 0;
    }
    dbmTrace(&traceDbm, s_walkSteps, startFe, targetFe, steps);
    return 1;
}

int loadCorridorLayers(int state)
{
    SAreaIterator iterator;
    short fe;
    dbmTrace(&traceDbm, s_loadLayers, state);
    if (state == LAYERS_LOADING) {
        dbmTrace(&traceNavError, s_illegalState, -1, 207);
        state = LAYERS_SCOUT;
    }
    int oldState = s_dbmData->m_state;
    s_dbmData->m_state = state;
    dbmTrace(&traceDbm, s_removePoi);
    removeExternalPoi((SExternalPoi *)&s_dbmData->m_poiBlock);
    int error = unloadCorridor();
    if (error)
        goto finish;
    if (jobError(0))
        goto failed;
    if (state == LAYERS_SCOUT) {
        if (isTargetFar() && !isWalkPossible())
            dbmTrace(&traceDbm, s_longDistance, removeUnusedFes());
    }
    s_wasLayerFreed = 0;
    error = loadUpperLayers();
    if (!error) {
        for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
            if (!isDbmLocked(fe, 1))
                continue;
            if (!areBoth(s_dbmFes[fe].m_flags, HAS_RING)) {
                dbmTrace(&traceDbm, s_noRing, fe);
                error = loadLayer(fe, 2, 0);
                if (jobError(0))
                    goto failed;
                if (error) {
                    dbmTrace(&traceDbm, s_noRingMemory, fe);
                    goto reserve;
                }
                dbmTrace(&traceDbm, s_ringLoaded, fe);
            }
            error = loadLayer(fe, 3, 0);
            if (jobError(0))
                goto failed;
            if (error) {
                dbmTrace(&traceDbm, s_noLayer3Memory, fe);
                goto reserve;
            }
            dbmTrace(&traceDbm, s_layer3Loaded, fe);
        }
        if (!s_wasLayerFreed)
            return finishLayers(0, oldState);
    }
reserve:
    if (jobError(0))
        goto failed;
    dbmTrace(&traceDbm, s_reserve);
    error = removeUnusedFes();
    if (s_wasLayerFreed) {
        if (!error) {
            error = 1;
            dbmTrace(&traceDbm, s_reserveFakes, error);
        }
    }
    if (error > 0) {
        dbmTrace(&traceDbm, s_reserveRemoves, error);
        removeUpperLayers();
        s_wasLayerFreed = 0;
        error = loadUpperLayers();
        if (jobError(!error))
            return finishLayers(error, oldState);
    }
    for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
        fe = s_dbmData->m_targetFes.m_areas[iterator.m_index];
        if (fe != navState()->m_startFe) {
            dbmTrace(&traceDbm, s_removeTargetZen, fe);
            unloadParts(fe, 1, ZEN_PARTS);
        }
    }
    error = loadUpperLayers();
    if (jobError(!error))
        return finishLayers(error, oldState);
    dbmTrace(&traceDbm, s_removeStartZen, s_startFe);
    unloadParts(s_startFe, 1, ZEN_PARTS);
    error = loadUpperLayers();
    if (jobError(!error))
        return finishLayers(error, oldState);
    dbmTrace(&traceDbm, s_emergency);
    removeUpperLayers();
    s_wasLayerFreed = 0;
    error = loadUpperLayers();
    if (error)
        return finishLayers(error, oldState);
    if (!isDatabaseStripped()) {
        SNavState *nav = navState();
        for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
            fe = s_dbmData->m_targetFes.m_areas[iterator.m_index];
            dbmTrace(&traceDbm, s_restoreTarget, fe);
            error = loadFe(fe, 1, BASE_PARTS, BASE_PARTS);
            if (error)
                goto finish;
            if (jobError(0) || s_wasLayerFreed)
                goto failed;
        }
        s_dbmData->m_state = LAYERS_IDLE;
        dbmTrace(&traceDbm, s_restoreStartZen, nav->m_startFe);
        loadFe(nav->m_startFe, 1, ALL_PARTS, ALL_PARTS);
        error = 0;
        if (jobError(0))
            goto failed;
        for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
            fe = s_dbmData->m_targetFes.m_areas[iterator.m_index];
            dbmTrace(&traceDbm, s_restoreTargetZen, fe);
            loadFe(fe, 1, ALL_PARTS, ALL_PARTS);
            error = 0;
            if (jobError(0))
                goto failed;
        }
    }
    if (s_wasLayerFreed)
        error = LAYER_FREED;
    return finishLayers(error, oldState);
failed:
    if (!error)
        error = JOB_FAILED;
finish:
    return finishLayers(error, oldState);
}
