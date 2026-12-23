/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmCorridor.h"
#include "dbmTrace.h"

enum { REQUEST_NOTHING = 0x100, REQUEST_ALL = 0x10, DBM_DISC_CLOSED = 1 };

extern volatile short s_externalRequests __asm__("d_09d2259e");
extern const char s_noAbortLoader[] __asm__("s_098988dc");
extern const char s_checkAbort[] __asm__("s_09898970");
extern const char s_noNews[] __asm__("s_09898994");
extern const char s_externalAbort[] __asm__("s_098989a4");
extern const char s_noInitLoader[] __asm__("s_098989c4");
extern const char s_discDisabled[] __asm__("s_09898a48");
extern const char s_invalidDatabase[] __asm__("s_09898c40");
extern const char s_illegalFe[] __asm__("s_09898cac");
extern const char s_illegalType[] __asm__("s_09898d20");

int isDbmLocked(int fe, int layer) __asm__("FUN_08ea3760");
void finishStartJob() __asm__("FUN_08ec14d0");

int externalRequests()
{
    enterNav();
    short requests = s_externalRequests;
    leaveNav();
    return requests;
}

int checkAbort(SCorridorLoader *loader, unsigned requests)
{
    if (!loader) {
        dbmTrace(&traceNavError, s_noAbortLoader, -1, 155);
        return -1;
    }
    if (loader->m_state == CORRIDOR_ABORTED)
        return -1;
    dbmTrace(0, s_checkAbort);
    if (!isExternalDiscInserted()) {
        setLoaderState(loader, CORRIDOR_ABORTED);
        return -1;
    }
    unsigned pending = externalRequests();
    if (pending & REQUEST_NOTHING && loader->m_state <= CORRIDOR_LOADING) {
        dbmTrace(&traceDbm, s_noNews);
        return 0;
    }
    if (pending & requests) {
        dbmTrace(&traceDbm, s_externalAbort);
        setLoaderState(loader, CORRIDOR_ABORTED);
        return -1;
    }
    return 0;
}

SCorridorLoader *initLoader(SCorridorLoader *loader)
{
    if (!loader) {
        dbmTrace(&traceNavError, s_noInitLoader, -1, 124);
        return 0;
    }
    loader->m_state = CORRIDOR_STARTED;
    checkAbort(loader, REQUEST_ALL);
    loader->m_isActive = 0;
    dbmTrace(0, s_discDisabled);
    loader->m_isActive = 1;
    s_dbmData->m_state = REDUCED;
    setLoaderActivity(loader, 2);
    loader->m_unknown12 = 0;
    if (loader->m_state == CORRIDOR_STARTED)
        finishStartJob();
    return loader;
}

int isLegalFe(int fe)
{
    if (!s_isDbmValid) {
        dbmTrace(&traceNavError, s_invalidDatabase, -1, 322);
        return 0;
    }
    if (fe < 0 || s_dbmHeader->m_feCount <= fe) {
        dbmTrace(&traceNavError, s_illegalFe, -1, 328, fe);
        return 0;
    }
    return 1;
}

int corridorType(int fe)
{
    if (fe < 0 || s_dbmHeader->m_feCount <= fe)
        return -1;
    if (isDbmLocked(fe, LAYER_1))
        return 5;
    if (!isFeLoaded(fe, LAYER_1))
        return -1;
    int type = s_dbmFes[fe].m_corridorType;
    switch (type) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    default:
        dbmTrace(&traceNavError, s_illegalType, -1, 421, type, fe);
        return -1;
    }
}

unsigned loadedCorridorParts(int fe)
{
    if (!isLegalFe(fe))
        return 0;
    unsigned parts = loadedParts(-1, fe, LAYER_1);
    switch (corridorType(fe)) {
    case 1:
        parts &= ~2;
        break;
    case 3:
        parts &= ~4;
        parts |= 2;
        break;
    }
    return parts;
}
