/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN15CTmcTraceStreamC2EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN17CMostRouteRequestC1EPKv=0x08f350b0 _ZN17CMostRouteRequestD1Ev=0x08ef8858 _ZN15CMostMapRequestC1EPKv=0x08f35014 _ZN15CMostMapRequestD1Ev=0x08ef8878 _ZN16CMostMoveRequestC1EPKv=0x08f34f94 _ZN16CMostMoveRequestD1Ev=0x08ef8898 _ZN16CMostRouteResultC1EPKv=0x08f35348 _ZN16CMostRouteResultD1Ev=0x08ef8f44 _ZN22CMostDestinationResultC1EPKv=0x08f353f8 _ZN22CMostDestinationResultD1Ev=0x08ef8f64 */
#pragma interface
#include "mmiMostOrder.h"
#include "CTmcTraceStream.h"

#define ORDER(type, index) ((const type *)&order->m_values[index])
#define ORDER_TEXT(index) ((const char *)&order->m_values[index])
#define RESULT(type, index) ((const type *)&result->m_values[index])
#define RESULT_TEXT(index) ((const char *)&result->m_values[index])

struct SMostVersion {
    int m_type;
    char m_major[16];
    char m_minor[16];
    int m_component;
};

struct SMostDisk {
    char m_active[128];
    char m_update[128];
    SMostVersion m_map;
    SMostVersion m_nav;
    SMostVersion m_headUnit;
    SMostVersion m_most;
    SMostVersion m_updates[4];
    int m_amount;
};

struct SMostPair {
    int m_id;
    int m_value;
};

struct SMostPairs {
    int m_amount;
    SMostPair m_pairs[96];
};

struct SMostMessage {
    int m_kind;
    int m_value;
    char m_text[256];
};

struct SMostTraceText {
    int m_0[4];
    char m_text[128];
};

struct SMostTraceList {
    int m_amount;
    unsigned m_flags;
    char m_data[896];
};

struct SMostValidKeys {
    int m_isComplete;
    unsigned char m_keys[32];
    char m_unique[256];
};

template <class Record>
class TMostTraceStream : public CTmcTraceStream {
public:
    TMostTraceStream(CTmcTraceLevel *level, char *buffer, unsigned size) : CTmcTraceStream(level, buffer, size) {}
};

class CMostRouteRequest : public CTmcTraceRecord {
public:
    CMostRouteRequest(const void *data);
    virtual ~CMostRouteRequest();
};

class CMostMapRequest : public CTmcTraceRecord {
public:
    CMostMapRequest(const void *data);
    virtual ~CMostMapRequest();
};

class CMostMoveRequest : public CTmcTraceRecord {
public:
    CMostMoveRequest(const void *data);
    virtual ~CMostMoveRequest();
};

class CMostRouteResult : public CTmcTraceRecord {
public:
    CMostRouteResult(const void *data);
    virtual ~CMostRouteResult();
};

class CMostDestinationResult : public CTmcTraceRecord {
public:
    CMostDestinationResult(const void *data);
    virtual ~CMostDestinationResult();
};

extern const char s_file[] __asm__("s_0991a3f0");
extern const char s_items[] __asm__("s_0991a49c");
extern const char s_empty[] __asm__("s_0991a4ac");
extern const char s_options[] __asm__("s_0991a4b0");
extern const char s_start[] __asm__("s_0991a620");
extern const char s_idFlags[] __asm__("s_0991a630");
extern const char s_nav[] __asm__("s_0991a644");
extern const char s_requestedSystem[] __asm__("s_0991a648");
extern const char s_headUnit[] __asm__("s_0991a660");
extern const char s_most[] __asm__("s_0991a664");
extern const char s_versions[] __asm__("s_0991a66c");
extern const char s_selection[] __asm__("s_0991a6a4");
extern const char s_optionLimit[] __asm__("s_0991a6b0");
extern const char s_selectionMark[] __asm__("s_0991a6c8");
extern const char s_addition[] __asm__("s_0991a6d4");
extern const char s_order[] __asm__("s_0991a6e0");
extern const char s_limit[] __asm__("s_0991a6ec");
extern const char s_handleDestination[] __asm__("s_0991a6f8");
extern const char s_handleLimit[] __asm__("s_0991a710");
extern const char s_handleDefinition[] __asm__("s_0991a73c");
extern const char s_noDeviation[] __asm__("s_0991a754");
extern const char s_nextDeviation[] __asm__("s_0991a764");
extern const char s_unknownDeviation[] __asm__("s_0991a77c");
extern const char s_finalFlag[] __asm__("s_0991a79c");
extern const char s_routeHandle[] __asm__("s_0991a7b0");
extern const char s_infoId[] __asm__("s_0991a7c4");
extern const char s_segment[] __asm__("s_0991a7d4");
extern const char s_spellSelection[] __asm__("s_0991a7f0");
extern const char s_spellList[] __asm__("s_0991a814");
extern const char s_type[] __asm__("s_0991a824");
extern const char s_version[] __asm__("s_0991a82c");
extern const char s_size[] __asm__("s_0991a834");
extern const char s_index[] __asm__("s_0991a840");
extern const char s_complete[] __asm__("s_0991a84c");
extern const char s_matrixSize[] __asm__("s_0991a85c");
extern const char s_matrix[] __asm__("s_0991a878");
extern const char s_matcher[] __asm__("s_0991a880");
extern const char s_disabled[] __asm__("s_0991a88c");
extern const char s_enabled[] __asm__("s_0991a898");
extern const char s_unknown[] __asm__("s_0991a8a0");
extern const char s_operation[] __asm__("s_0991a8a8");
extern const char s_speaker[] __asm__("s_0991a8bc");
extern const char s_quoted[] __asm__("s_0991a8cc");
extern const char s_unknownOrder[] __asm__("s_0991a8d4");
extern const char s_unknownType[] __asm__("s_0991a8e4");
extern const char s_result[] __asm__("s_0991a8f0");
extern const char s_message[] __asm__("s_0991a904");
extern const char s_activeDisk[] __asm__("s_0991a924");
extern const char s_map[] __asm__("s_0991a934");
extern const char s_updateDisk[] __asm__("s_0991a938");
extern const char s_updates[] __asm__("s_0991a948");
extern const char s_criterion[] __asm__("s_0991a950");
extern const char s_count[] __asm__("s_0991a970");
extern const char s_more[] __asm__("s_0991a97c");
extern const char s_mark[] __asm__("s_0991a994");
extern const char s_valid[] __asm__("s_0991a998");
extern const char s_deviations[] __asm__("s_0991a9b4");
extern const char s_resultValue[] __asm__("s_0991a9e4");
extern const char s_idValue[] __asm__("s_0991a9f0");
extern const char s_typeEntry[] __asm__("s_0991aa04");
extern const char s_startLength[] __asm__("s_0991aa14");
extern const char s_infoEntry[] __asm__("s_0991aa2c");
extern const char s_position[] __asm__("s_0991aa3c");
extern const char s_changeStatus[] __asm__("s_0991aa50");
extern const char s_invalidChange[] __asm__("s_0991aa64");
extern const char s_destination[] __asm__("s_0991aa88");
extern const char s_destinationFlag[] __asm__("s_0991aa94");
extern const char s_softDestination[] __asm__("s_0991aaa0");
extern const char s_softFlag[] __asm__("s_0991aab0");
extern const char s_ready[] __asm__("s_0991aac0");
extern const char s_operationId[] __asm__("s_0991aae4");
extern const char s_id[] __asm__("s_0991aafc");
extern const char s_flag[] __asm__("s_0991ab04");
extern const char s_update[] __asm__("s_0991ab0c");
extern const char s_systemEntry[] __asm__("s_0991ab14");
extern const char s_system[] __asm__("s_0991ab1c");
extern const char s_state[] __asm__("s_0991ab30");
extern const char s_insertState[] __asm__("s_0991ab40");
extern const char s_description[] __asm__("s_0991ab54");
extern const char s_operationState[] __asm__("s_0991ab68");
extern const char s_speakerStatus[] __asm__("s_0991ab80");
extern const char s_resultText[] __asm__("s_0991aba0");
extern const char s_unknownResult[] __asm__("s_0991abac");
extern const char *optionNames[3] __asm__("d_09a5c100");
extern char traceBuffer[] __asm__("d_09d32ca4");

const char *metricSystemName(int system) __asm__("FUN_08ef8800");
void dumpText(const SMostTraceText *text, CTmcTraceLevel *level) __asm__("FUN_08ef865c");
void dumpPair(const int *pair, const char *name, CTmcTraceLevel *level) __asm__("FUN_08ef86b8");
void dumpLanguageName(const SMostTraceText *text, CTmcTraceLevel *level) __asm__("FUN_08ef8768");
void dumpVersion(const char *name, const SMostVersion *version, CTmcTraceLevel *level) __asm__("FUN_08ef879c");
void mostDumpLocation(const SMostLocation *location, CTmcTraceLevel *level) __asm__("FUN_08ef8460");
void mostDumpTexts(const SMostTextList *list, CTmcTraceLevel *level) __asm__("FUN_08ef8518");
void mostDumpLanguage(const SMostLanguageId *language, CTmcTraceLevel *level) __asm__("FUN_08ef8714");
void mostDumpOrder(const SMostOrder *order, CTmcTraceLevel *level) __asm__("FUN_08ef88b8");
void mostDumpResult(const SMostOrder *result, CTmcTraceLevel *level) __asm__("FUN_08ef8f84");

static inline void listKeys(char *text, int size, const unsigned char *keys)
{
    int i = 1;
    int amount = 0;
    for (; i < size; i++) {
        if (keys[i / 8] >> i % 8 & 1)
            text[amount++] = i;
    }
    if (amount < size)
        text[amount] = 0;
}

void mostDumpOrder(const SMostOrder *order, CTmcTraceLevel *level)
{
    if ((!order || !level) != 0) {
        navTrace(&mostError, s_file, 319, -1);
        return;
    }
    navTrace(level, s_start, order->m_id, order->m_type);
    switch (order->m_type) {
    case 4:
        navTrace(level, s_idFlags, order->m_values[0], order->m_values[1]);
        dumpVersion(s_nav, ORDER(SMostVersion, 2), level);
        break;
    case 226:
    case 3011:
    case 3017:
    case 3025:
        break;
    case 12: {
        int system = order->m_values[0];
        navTrace(level, s_requestedSystem, metricSystemName(system), system);
        break;
    }
    case 16:
        dumpVersion(s_headUnit, ORDER(SMostVersion, 0), level);
        dumpVersion(s_most, ORDER(SMostVersion, 10), level);
        break;
    case 14:
        navTrace(level, s_versions, order->m_values[0], order->m_values[9], ORDER_TEXT(1), ORDER_TEXT(5));
        break;
    case 51:
        navTrace(level, s_selection, order->m_values[0]);
        break;
    case 31:
        mostDumpLocation(ORDER(SMostLocation, 5), level);
        navTrace(level, s_optionLimit, order->m_values[1], order->m_values[4]);
        navTrace(level, s_selectionMark, order->m_values[0]);
        navTrace(level, s_addition, order->m_values[2]);
        navTrace(level, s_order, order->m_values[3]);
        break;
    case 38:
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        navTrace(level, s_selectionMark, order->m_values[0]);
        break;
    case 34:
        navTrace(level, s_selection, order->m_values[0]);
        navTrace(level, s_limit, order->m_values[275]);
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        break;
    case 48:
        navTrace(level, s_selection, order->m_values[0]);
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        break;
    case 45:
        navTrace(level, s_selection, order->m_values[0]);
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        break;
    case 42:
        navTrace(level, s_selection, order->m_values[0]);
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        break;
    case 56:
        mostDumpLocation(ORDER(SMostLocation, 0), level);
        break;
    case 128: {
        TMostTraceStream<CMostRouteRequest> stream(level, traceBuffer, 512);
        CMostRouteRequest record(order->m_values);
        stream.write(&record);
        break;
    }
    case 131:
        navTrace(level, s_handleDestination, order->m_values[0], order->m_values[1]);
        break;
    case 96:
        navTrace(level, s_handleLimit, order->m_values[0], order->m_values[1], order->m_values[2], order->m_values[3]);
        mostDumpLocation(ORDER(SMostLocation, 4), level);
        break;
    case 59:
        navTrace(level, s_handleDefinition, order->m_values[2], order->m_values[3]);
        switch (order->m_values[3]) {
        case 0:
            navTrace(level, s_noDeviation);
            break;
        case 1:
            navTrace(level, s_nextDeviation, order->m_values[4]);
            break;
        case 2:
            dumpText(ORDER(SMostTraceText, 4), level);
            break;
        default:
            navTrace(level, s_unknownDeviation);
            break;
        }
        break;
    case 200: {
        TMostTraceStream<CMostMapRequest> stream(level, traceBuffer, 512);
        CMostMapRequest record(order->m_values);
        stream.write(&record);
        break;
    }
    case 202: {
        TMostTraceStream<CMostMoveRequest> stream(level, traceBuffer, 512);
        CMostMoveRequest record(order->m_values);
        stream.write(&record);
        break;
    }
    case 228:
        navTrace(level, s_finalFlag, order->m_values[274]);
        mostDumpLocation(ORDER(SMostLocation, 0), level);
        break;
    case 61:
        navTrace(level, s_routeHandle, order->m_values[0]);
        for (int i = 0; i < order->m_values[41]; i++)
            navTrace(level, s_infoId, i, order->m_values[1 + i]);
        navTrace(level, s_segment, order->m_values[42], order->m_values[43], order->m_values[44], order->m_values[45]);
        break;
    case 63:
        navTrace(level, s_routeHandle, order->m_values[0]);
        break;
    case 2300:
        navTrace(level, s_spellSelection, order->m_values[0], order->m_values[275], order->m_values[276]);
        navTrace(level, s_spellList, ORDER_TEXT(0x115));
        mostDumpLocation(ORDER(SMostLocation, 1), level);
        break;
    case 2302:
        navTrace(level, s_type, order->m_values[0]);
        dumpPair(ORDER(int, 1), s_version, level);
        navTrace(level, s_size, order->m_values[3]);
        navTrace(level, s_index, order->m_values[4]);
        navTrace(level, s_complete, order->m_values[5]);
        navTrace(level, s_matrixSize, order->m_values[256]);
        break;
    case 2304:
        dumpPair(ORDER(int, 0), s_matrix, level);
        dumpPair(ORDER(int, 2), s_matcher, level);
        break;
    case 2306:
        navTrace(level, s_operation, order->m_values[0], order->m_values[0] == 1 ? s_disabled : order->m_values[0] == 2 ? s_enabled : s_unknown);
        break;
    case 3015:
        mostDumpLanguage(ORDER(SMostLanguageId, 0), level);
        break;
    case 3019:
        mostDumpLanguage(ORDER(SMostLanguageId, 0), level);
        break;
    case 3021:
        mostDumpLanguage(ORDER(SMostLanguageId, 0), level);
        break;
    case 3023:
        navTrace(level, s_speaker, order->m_values[0]);
        break;
    case 2:
        navTrace(level, s_quoted, ORDER_TEXT(0));
        break;
    default:
        navTrace(level, s_unknownOrder, s_unknownType, order->m_type);
        break;
    }
}

void mostDumpResult(const SMostOrder *result, CTmcTraceLevel *level)
{
    if ((!result || !level) != 0) {
        navTrace(&mostError, s_file, 575, -1);
        return;
    }
    navTrace(level, s_result, result->m_id, result->m_type);
    int i;
    switch (result->m_type) {
    case -1: {
        const SMostMessage *message = RESULT(SMostMessage, 0);
        navTrace(level, s_message, message->m_value, message->m_kind, message->m_text);
        break;
    }
    case 17:
        navTrace(level, s_activeDisk, RESULT_TEXT(0));
        dumpVersion(s_nav, RESULT(SMostVersion, 74), level);
        dumpVersion(s_map, RESULT(SMostVersion, 64), level);
        dumpVersion(s_headUnit, RESULT(SMostVersion, 84), level);
        dumpVersion(s_most, RESULT(SMostVersion, 94), level);
        navTrace(level, s_updateDisk, RESULT_TEXT(32));
        for (i = 0; i < result->m_values[144]; i++)
            dumpVersion(s_updates, &RESULT(SMostDisk, 0)->m_updates[i], level);
        break;
    case 33:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 58:
        mostDumpLocation(RESULT(SMostLocation, 0), level);
        break;
    case 50: {
        const SMostPairs *pairs = RESULT(SMostPairs, 0);
        for (int i = 0; (i < pairs->m_amount && i < 96) != 0; i++)
            navTrace(level, s_criterion, i + 1, pairs->m_pairs[i].m_id, pairs->m_pairs[i].m_value);
        break;
    }
    case 36:
        navTrace(level, s_count, result->m_values[0]);
        navTrace(level, s_more, result->m_values[1]);
        break;
    case 40: {
        char text[257];
        const SMostValidKeys *keys = RESULT(SMostValidKeys, 0);
        listKeys(text, sizeof(text) - 1, keys->m_keys);
        navTrace(level, s_valid, text, keys->m_isComplete ? s_mark : s_empty, keys->m_unique);
        break;
    }
    case 130: {
        TMostTraceStream<CMostRouteResult> stream(level, traceBuffer, 512);
        CMostRouteResult record(result->m_values);
        stream.write(&record);
        break;
    }
    case 132: {
        TMostTraceStream<CMostDestinationResult> stream(level, traceBuffer, 512);
        CMostDestinationResult record(result->m_values);
        stream.write(&record);
        break;
    }
    case 97: {
        navTrace(level, s_deviations, result->m_values[0], result->m_values[1]);
        const SMostTraceList *list = RESULT(SMostTraceList, 2);
        const SMostText *text = (const SMostText *)list->m_data;
        navTrace(level, s_items, list->m_amount);
        navTrace(level, s_options, list->m_flags >> 6 & 1 ? optionNames[0] : s_empty, list->m_flags >> 5 & 1 ? optionNames[1] : s_empty,
            list->m_flags & ~96 ? optionNames[2] : s_empty);
        for (i = 0; i < list->m_amount; i++) {
            dumpText((const SMostTraceText *)&text->m_4, level);
            text = (const SMostText *)((const char *)text + text->m_size);
        }
        break;
    }
    case 60:
        navTrace(level, s_routeHandle, result->m_values[2]);
        break;
    case 201:
        navTrace(level, s_resultValue, result->m_values[0]);
        break;
    case 203:
        navTrace(level, s_resultValue, result->m_values[0]);
        break;
    case 227: {
        const int *values = result->m_values;
        for (int i = 0; (i < values[0] && i < 16) != 0; i++)
            navTrace(level, s_idValue, values[i * 2 + 1], values[i * 2 + 2]);
        break;
    }
    case 229: {
        const int *values = result->m_values;
        for (i = 0; (i < values[0] && i < 8) != 0; i++)
            navTrace(level, s_typeEntry, i, values[i + 1]);
        break;
    }
    case 62:
        navTrace(level, s_routeHandle, result->m_values[0]);
        navTrace(level, s_startLength, result->m_values[227], result->m_values[228]);
        navTrace(level, s_segment, result->m_values[229], result->m_values[230], result->m_values[231], result->m_values[232]);
        mostDumpTexts(RESULT(SMostTextList, 1), level);
        break;
    case 64:
        navTrace(level, s_routeHandle, result->m_values[0]);
        for (i = 0; i < result->m_values[11]; i++)
            navTrace(level, s_infoEntry, i, result->m_values[1 + i]);
        break;
    case 67:
        navTrace(level, s_position, result->m_values[0], result->m_values[1]);
        if (result->m_values[2]) {
            navTrace(level, s_routeHandle, result->m_values[3]);
            navTrace(level, s_changeStatus, result->m_values[4]);
        } else {
            navTrace(level, s_invalidChange);
        }
        break;
    case 68:
        navTrace(level, s_destination, result->m_values[0]);
        navTrace(level, s_destinationFlag, result->m_values[3]);
        navTrace(level, s_softDestination, result->m_values[2]);
        navTrace(level, s_softFlag, result->m_values[3]);
        break;
    case 1:
        navTrace(level, s_ready, result->m_values[1]);
        navTrace(level, s_operationId, result->m_values[0]);
        break;
    case 5:
        navTrace(level, s_id, result->m_values[0]);
        navTrace(level, s_flag, result->m_values[1]);
        dumpVersion(s_update, RESULT(SMostVersion, 2), level);
        break;
    case 11: {
        const int *systems = result->m_values;
        int i = 0;
        int system;
        do {
            system = systems[i];
            navTrace(level, s_systemEntry, i, metricSystemName(system));
            i++;
        } while ((system && i < 9) != 0);
        break;
    }
    case 13:
        navTrace(level, s_system, metricSystemName(result->m_values[0]));
        break;
    case 7:
        navTrace(level, s_state, result->m_values[0]);
        navTrace(level, s_insertState, result->m_values[1]);
        break;
    case 3026:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 805:
        mostDumpLocation(RESULT(SMostLocation, 0), level);
        break;
    case 47:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 44:
        mostDumpLocation(RESULT(SMostLocation, 0), level);
        break;
    case 52:
        navTrace(level, s_description, RESULT_TEXT(0));
        break;
    case 2301:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 2303:
        navTrace(level, s_type, result->m_values[0]);
        dumpPair(RESULT(int, 1), s_version, level);
        navTrace(level, s_size, result->m_values[3]);
        navTrace(level, s_index, result->m_values[4]);
        navTrace(level, s_complete, result->m_values[5]);
        break;
    case 2305:
        dumpPair(RESULT(int, 0), s_matrix, level);
        dumpPair(RESULT(int, 2), s_matcher, level);
        break;
    case 2307:
        navTrace(level, s_operationState, result->m_values[0]);
        break;
    case 3022:
        dumpLanguageName(RESULT(SMostTraceText, 0), level);
        break;
    case 3014:
        dumpLanguageName(RESULT(SMostTraceText, 0), level);
        break;
    case 3016:
        dumpLanguageName(RESULT(SMostTraceText, 0), level);
        break;
    case 3018:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 3012:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 3010:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 3020:
        mostDumpTexts(RESULT(SMostTextList, 0), level);
        break;
    case 3024:
        navTrace(level, s_speakerStatus, result->m_values[0], result->m_values[1]);
        break;
    case 3:
        navTrace(level, s_resultText, RESULT_TEXT(0));
        break;
    default:
        navTrace(level, s_unknownResult, s_unknownType, result->m_type);
        break;
    }
}
