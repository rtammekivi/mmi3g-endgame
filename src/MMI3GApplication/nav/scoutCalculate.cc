/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "CNavTrace.h"

void *clearMemory(void *to, int value, unsigned int size) __asm__("memset");

extern const CNavTraceChannel scoutTrace __asm__("d_09bf0114");
extern const CNavTraceChannel scoutFileTrace __asm__("d_09bf0124");
extern const CNavTraceChannel scoutStateTrace __asm__("d_09c41614");
extern const char s_layerFilter[] __asm__("s_09426708");
extern const char s_dynamic[] __asm__("s_09426718");
extern const char s_dynamicShort[] __asm__("s_09426728");
extern const char s_wayReady[] __asm__("s_0942673c");

struct CScoutLink;

struct CScoutPath {
    CScoutLink *m_first;
    int m_values[3];
    int m_mode;
};

struct CScoutOptions {
    int m_value;
    int m_isDynamic;
    int m_values[41];
    short m_layerFilter;
};

class CWayStream {
public:
    void init(int handle) __asm__("FUN_08eccb5c");
    void close() __asm__("FUN_08eccc1c");

private:
    int m_values[222];
};

struct CScoutRequest {
    int m_way;
    int m_handle;
    int m_result;
    int m_error;
    int m_values[5];
    int (*m_receiver)(CWayStream *stream, int context);
    int m_context;
};

struct CRouteFlags {
    unsigned int m_isValid : 1;
    unsigned int m_unused : 4;
    unsigned int m_usesTraffic : 1;
    unsigned int m_isScout : 1;
    unsigned int m_avoidsFerries : 1;
    unsigned int m_hasTolls : 1;
    unsigned int m_hasMotorways : 1;
    unsigned int m_avoidsMotorways : 1;
    unsigned int m_avoidsTolls : 1;
    unsigned int m_unused2 : 20;
};

class CWayListWriter {
public:
    void init(int handle) __asm__("FUN_0823d474");
    void reset() __asm__("FUN_0823cbf0");
    void setFlags(CRouteFlags flags) __asm__("FUN_0823cc64");
    int appendNext(int way) __asm__("FUN_0823ce14");
    void finishPart() __asm__("FUN_0823d200");
    void skipPart() __asm__("FUN_0823d1b4");
    int isComplete() __asm__("FUN_0823cb40");
    int write() __asm__("FUN_0823ca58");
};

extern CWayListWriter wayListWriter __asm__("d_09c4251c");
extern const CScoutOptions *scoutOptions __asm__("d_09c452c4");
extern int scoutHandle __asm__("d_09c452c0");
extern int scoutStartTime __asm__("d_09c41608");
extern int scoutPartTime __asm__("d_09c415f0");
extern int scoutStartTicks __asm__("d_09c41604");
extern int scoutPathTime __asm__("d_09c415ec");
extern int scoutEndTime __asm__("d_09c415f8");
extern int scoutEndTicks __asm__("d_09c415f4");
extern const CNavTraceChannel *activeScoutTrace __asm__("d_09a32ac4");
extern short keepsScoutFile __asm__("d_09a32a88");
extern char scoutFileName[] __asm__("d_09c43f7e");
extern int cachedWay __asm__("d_09c41cd0");
extern char isDynamicShort __asm__("d_09a5b278");
extern short hasTraffic __asm__("d_09c41cd4");
extern short isTrafficLocked __asm__("d_09c41cd6");
extern int scoutCopyError __asm__("d_09c4528c");
extern CScoutPath *scoutPath __asm__("d_09c41600");
extern CScoutLink *scoutFirst __asm__("d_09c415fc");
extern int offroadWay __asm__("d_09c43fb0");
extern short usesTraffic __asm__("d_09c43f3a");
extern char avoidsFerries __asm__("d_09c43e76");
extern char avoidsTolls __asm__("d_09c43e75");
extern char avoidsMotorways __asm__("d_09c43e74");

int openWay(int way) __asm__("FUN_08ecfe04");
int setScoutState(int isFinished) __asm__("FUN_082389c0");
int getLayerFilter(unsigned char *filter) __asm__("FUN_08272798");
int setLayerFilter(unsigned char filter) __asm__("FUN_0827275c");
int getScoutTime() __asm__("FUN_08e882c4");
int getScoutTicks() __asm__("FUN_08e8825c");
int hasFile(const char *name) __asm__("FUN_08e84250");
void deleteFile(const char *name) __asm__("FUN_08e84354");
int lockTraffic(int timeout) __asm__("FUN_0824af9c");
void unlockTraffic() __asm__("FUN_0824afd8");
int readTraffic() __asm__("FUN_0824b12c");
int getTraceLevel(int channel) __asm__("FUN_08e854cc");
void printTraffic() __asm__("FUN_0824d708");
void updateScoutError() __asm__("FUN_082390c8");
CScoutPath *searchScoutPath() __asm__("FUN_0823dba4");
void readRouteFlags(CRouteFlags *flags) __asm__("FUN_0823bd84");
int copyScoutPath(CScoutLink *link, int mode) __asm__("FUN_08238634");

inline int isEither(bool first, bool second)
{
    return first | second;
}

inline int copyOffroadWay()
{
    int error = 0;
    CRouteFlags flags;
    clearMemory(&flags, 0, sizeof(flags));
    readRouteFlags(&flags);
    flags.m_usesTraffic = usesTraffic != 0;
    flags.m_isValid = 1;
    if (avoidsFerries)
        flags.m_avoidsFerries = 1;
    if (avoidsTolls) {
        flags.m_avoidsTolls = 1;
        flags.m_hasTolls = 1;
    }
    if (avoidsMotorways) {
        flags.m_hasMotorways = 1;
        flags.m_avoidsMotorways = 1;
    }
    flags.m_isScout = 1;
    wayListWriter.setFlags(flags);
    if (!wayListWriter.appendNext(offroadWay))
        error = 48;
    return error;
}

void calculateScout(const CScoutOptions *options, CScoutRequest *request) __asm__("FUN_08238b88");
void calculateScout(const CScoutOptions *options, CScoutRequest *request)
{
    unsigned char filter = 0;
    if (isEither(!options, !request))
        return;
    scoutOptions = options;
    if (request->m_handle)
        scoutHandle = request->m_handle;
    else
        scoutHandle = openWay(request->m_way);
    setScoutState(0);
    if (options->m_layerFilter) {
        if (!getLayerFilter(&filter)) {
            navTrace(scoutStateTrace, s_layerFilter, options->m_layerFilter);
            setLayerFilter(options->m_layerFilter);
        } else {
            filter = 0;
        }
    }
    scoutPartTime = scoutStartTime = getScoutTime();
    scoutStartTicks = getScoutTicks();
    activeScoutTrace = &scoutFileTrace;
    if (!keepsScoutFile && hasFile(scoutFileName))
        deleteFile(scoutFileName);
    cachedWay = 0;
    navTrace(scoutStateTrace, s_dynamic, scoutOptions->m_isDynamic);
    navTrace(scoutStateTrace, s_dynamicShort, isDynamicShort != 0);
    if (scoutOptions->m_isDynamic) {
        if (lockTraffic(100)) {
            isTrafficLocked = 1;
            hasTraffic = readTraffic() != 0;
            if (getTraceLevel(4) > 1)
                printTraffic();
            if (!hasTraffic) {
                unlockTraffic();
                isTrafficLocked = 0;
            }
        } else {
            isTrafficLocked = 0;
            hasTraffic = 0;
            scoutCopyError = 58;
            updateScoutError();
            goto finished;
        }
    } else {
        isTrafficLocked = 0;
        hasTraffic = 0;
    }
    wayListWriter.init(scoutHandle);
    do {
        scoutPath = searchScoutPath();
        if (!scoutPath)
            scoutFirst = 0;
        else
            scoutFirst = scoutPath->m_first;
        scoutPathTime = getScoutTime();
        if (scoutFirst || offroadWay) {
            wayListWriter.reset();
            int error;
            if (scoutFirst)
                error = copyScoutPath(scoutFirst, scoutPath->m_mode);
            else
                error = copyOffroadWay();
            wayListWriter.finishPart();
            if (error) {
                scoutCopyError = error;
                updateScoutError();
                goto finished;
            }
        } else {
            wayListWriter.skipPart();
        }
    } while (!wayListWriter.isComplete());
    if (!wayListWriter.write()) {
        scoutCopyError = 51;
        updateScoutError();
        goto finished;
    }
    navTrace(scoutTrace, s_wayReady);
    if (request->m_receiver) {
        CWayStream stream;
        stream.init(scoutHandle);
        if (request->m_receiver(&stream, request->m_context)) {
            scoutCopyError = 61;
            updateScoutError();
        }
        stream.close();
    }
finished:
    if (isTrafficLocked)
        unlockTraffic();
    scoutEndTime = getScoutTime();
    scoutEndTicks = getScoutTicks();
    activeScoutTrace = 0;
    if (filter)
        setLayerFilter(filter);
    setScoutState(1);
    request->m_error = scoutCopyError;
    switch (scoutCopyError) {
    case 0:
        request->m_result = 0;
        break;
    case 2:
        request->m_result = -2;
        break;
    case 54:
        request->m_result = -3;
        break;
    default:
        request->m_result = -1;
        break;
    }
}
