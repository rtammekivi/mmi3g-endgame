/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmCorridor.h"
#include "dbmLayers.h"
#include "dbmTrace.h"

enum { LAYERS_LOADING = 2, NO_FE = -1, JOB_FAILED = -1, LAYER_FREED = -2 };

extern const char s_layersLoaded[] __asm__("s_0989d39c");
extern const char s_loadLayersFailed[] __asm__("s_0989d3b4");
extern const char s_layersFailed[] __asm__("s_0989d430");
extern const char s_noTargets[] __asm__("s_0989d818");
extern const char s_noStarts[] __asm__("s_0989d8ac");
extern int s_isLayer4Off __asm__("d_09a5bee8");

void initAreas(SAreaList *list, int fe) __asm__("FUN_08ea9080");
int loadLayer4(const SAreaList *starts, const SAreaList *targets) __asm__("FUN_08ec89e4");
int countryOfFe(int fe) __asm__("FUN_0827e02c");
int checkCountries(int country, int otherCountry, int options, int *isSplit) __asm__("FUN_08f49760");
int hasLayer4() __asm__("FUN_08eb3954");
int canSkipLayer3(int options, const SAreaList *starts, const SAreaList *targets) __asm__("FUN_08ec9248");

int loadUpperLayers()
{
    SAreaIterator iterator;
    SNavState *state = navState();
    int error = loadLayer(state->m_startFe, 2, 0);
    if (error)
        return error;
    if (jobError(0))
        return JOB_FAILED;
    if (s_wasLayerFreed)
        return LAYER_FREED;
    for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
        error = loadLayer(s_dbmData->m_targetFes.m_areas[iterator.m_index], 2, 0);
        if (error)
            return error;
        if (jobError(0))
            return JOB_FAILED;
        if (s_wasLayerFreed)
            return LAYER_FREED;
    }
    error = loadLayer(state->m_startFe, 3, 0);
    if (error)
        return error;
    if (jobError(0))
        return JOB_FAILED;
    if (s_wasLayerFreed)
        return LAYER_FREED;
    for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
        error = loadLayer(s_dbmData->m_targetFes.m_areas[iterator.m_index], 3, 0);
        if (error)
            return error;
        if (jobError(0))
            return JOB_FAILED;
        if (s_wasLayerFreed)
            return LAYER_FREED;
    }
    SAreaList starts;
    initAreas(&starts, state->m_startFe);
    error = loadLayer4(&starts, &s_dbmData->m_targetFes);
    if (error)
        return error;
    if (jobError(0))
        return JOB_FAILED;
    if (s_wasLayerFreed)
        return LAYER_FREED;
    return 0;
}

int finishLayers(int error, int state)
{
    if (!error) {
        setDbmStatus(1);
        dbmTrace(&traceDbm, s_layersLoaded);
    } else {
        error = jobError(error);
        if (s_dbmData->m_state == LAYERS_LOADING) {
            if (error)
                dbmTrace(&traceNavError, s_loadLayersFailed, error, 1262);
        } else {
            dbmTrace(&traceDbm, s_layersFailed);
        }
    }
    s_dbmData->m_state = state;
    return error;
}

int areLayersConnected(int fe, const SAreaList *fes, int options)
{
    int isSplit;
    if (s_isLayer4Off)
        return 0;
    if (!s_dbmHeader)
        return 0;
    int country = countryOfFe(fe);
    if (!country)
        return 0;
    if (checkCountries(country, country, options, &isSplit))
        return 0;
    if (isSplit)
        return 0;
    int last = country;
    if (!fes) {
        dbmTrace(&traceNavError, s_noTargets, -1, 1361);
        return 0;
    }
    SAreaIterator iterator;
    for (iterator.m_index = 0; iterator.m_index < fes->m_count; iterator.m_index++) {
        int next = countryOfFe(fes->m_areas[iterator.m_index]);
        if (isEither(!next, next != last)) {
            last = next;
            if (checkCountries(next, next, options, &isSplit))
                return 0;
            if (isSplit)
                return 0;
            if (checkCountries(country, next, options, &isSplit))
                return 0;
            if (isSplit)
                return 0;
        }
    }
    return 1;
}

int canSkipLayer3(int options, const SAreaList *starts, const SAreaList *targets)
{
    int canSkip = 0;
    int fe = NO_FE;
    if (!starts) {
        dbmTrace(&traceNavError, s_noStarts, -1, 1452);
        return 0;
    }
    SAreaIterator iterator;
    for (iterator.m_index = 0; iterator.m_index < starts->m_count; iterator.m_index++)
        fe = starts->m_areas[iterator.m_index];
    if (hasLayer4() && areLayersConnected(fe, targets, options))
        canSkip = 1;
    return canSkip;
}
