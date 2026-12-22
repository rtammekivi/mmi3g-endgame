/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcJobs.h"

extern const char s_error[] __asm__("s_0942e400");
extern const char s_reserved[] __asm__("s_0942e408");
extern const char s_availableLocationTables[] __asm__("s_0942e3e8");
extern const char s_messageDirectoryMaxResult[] __asm__("s_0942e8b8");
extern const char s_messageDirectoryResult[] __asm__("s_0942e414");
extern const char s_messageLocationStart[] __asm__("s_0942e42c");
extern const char s_messageLocationResult[] __asm__("s_0942e3d0");
extern const char s_messageEventStart[] __asm__("s_0942e478");
extern const char s_messageEventResult[] __asm__("s_0942e464");
extern const char s_posCurrentCountryResult[] __asm__("s_0942e48c");
extern const char s_setRequestedTMCSourcesStart[] __asm__("s_0942e444");
extern const char s_setRequestedTMCSourcesResult[] __asm__("s_0942e8f4");
extern const char s_availableTMCSourcesResult[] __asm__("s_0942e4a8");
extern const char s_functionalTMCSourcesResult[] __asm__("s_0942e4c4");
extern const char s_requestedTMCSourcesResult[] __asm__("s_0942e3b4");
extern const char s_selectedTMCSourcesResult[] __asm__("s_0942e518");
extern const char s_getAffectedLocationsStart[] __asm__("s_0942e534");
extern const char s_getAffectedLocationsResult[] __asm__("s_0942e4fc");
extern const char s_getPositionInformationStart[] __asm__("s_0942e8d4");
extern const char s_getPositionInformationResult[] __asm__("s_0942e550");
extern const char s_getSourceInformationStart[] __asm__("s_0942e570");
extern const char s_getSourceInformationResult[] __asm__("s_0942e4e0");
extern const char s_getReceptionInformationStart[] __asm__("s_0942e948");
extern const char s_getReceptionInformationResult[] __asm__("s_0942e5a4");
extern const char s_controlTMCSourceStart[] __asm__("s_0942e5c4");
extern const char s_controlTMCSourceResult[] __asm__("s_0942e58c");
extern const char s_messageRouteAnalysisResult[] __asm__("s_0942e92c");
extern const char s_currentRouteIDResult[] __asm__("s_0942e5dc");
extern const char s_getRouteInformationStart[] __asm__("s_0942e5f4");
extern const char s_getRouteInformationResult[] __asm__("s_0942e398");
extern const char s_tMCSourceEventResult[] __asm__("s_0942e64c");
extern const char s_tMCRemoveMessagesStart[] __asm__("s_0942e664");
extern const char s_tMCRemoveMessagesResult[] __asm__("s_0942e630");
extern const char s_setTMCSourceTableStart[] __asm__("s_0942e914");
extern const char s_getTMCSourceTableStart[] __asm__("s_0942e67c");
extern const char s_setGetTMCSourceTableResult[] __asm__("s_0942e694");
extern const char s_tmcLast[] __asm__("s_0942e628");
extern const char s_tMCShmNotification[] __asm__("s_0942e6f0");
extern const char s_tMCShmParameterStart[] __asm__("s_0942e6c4");
extern const char s_tMCShmComandStart[] __asm__("s_0942e6dc");
extern const char s_tMCShmComandResult[] __asm__("s_0942e6b0");
extern const char s_tMCShmMessageStream[] __asm__("s_0942e968");
extern const char s_tMCShmMessageDetailStart[] __asm__("s_0942e704");
extern const char s_tMCShmMessageDetailResult[] __asm__("s_0942e720");
extern const char s_tMCShmLocationStart[] __asm__("s_0942e610");
extern const char s_tMCShmLocationResult[] __asm__("s_0942e97c");
extern const char s_tMCShmEventStart[] __asm__("s_0942e77c");
extern const char s_tMCShmEventResult[] __asm__("s_0942e790");
extern const char s_tMCShmPositionInformationStart[] __asm__("s_0942e75c");
extern const char s_tMCShmPositionInformationResult[] __asm__("s_0942e994");
extern const char s_tMCShmAffectedLocationsStart[] __asm__("s_0942e7a4");
extern const char s_tMCShmAffectedLocationsResult[] __asm__("s_0942e7c4");
extern const char s_tMCShmRouteInformationStart[] __asm__("s_0942e73c");
extern const char s_tMCShmRouteInformationResult[] __asm__("s_0942e9b8");
extern const char s_tMCShmCurrentRouteIDResult[] __asm__("s_0942e80c");
extern const char s_tMCShmGetReceptionInformationStart[] __asm__("s_0942e828");
extern const char s_tMCShmGetReceptionInformationResult[] __asm__("s_0942e7e4");
extern const char s_tMCShmGetSourceInformationStart[] __asm__("s_0942e870");
extern const char s_tMCShmGetSourceInformationResult[] __asm__("s_0942e84c");
extern const char s_tMCSharedMemorySiriusStateResult[] __asm__("s_0942e894");
extern const char s_unknown[] __asm__("s_0942e9d8");

enum {
    JOB_ERROR = -1,
    JOB_RESERVED = 0,
    JOB_AVAILABLE_LOCATION_TABLES = 0x13ec,
    JOB_MESSAGE_DIRECTORY_MAX_RESULT = 0x13ed,
    JOB_MESSAGE_DIRECTORY_RESULT = 0x13ee,
    JOB_MESSAGE_LOCATION_START = 0x13ef,
    JOB_MESSAGE_LOCATION_RESULT = 0x13f0,
    JOB_MESSAGE_EVENT_START = 0x13f1,
    JOB_MESSAGE_EVENT_RESULT = 0x13f2,
    JOB_POS_CURRENT_COUNTRY_RESULT = 0x13f4,
    JOB_SET_REQUESTED_TMC_SOURCES_START = 0x13f5,
    JOB_SET_REQUESTED_TMC_SOURCES_RESULT = 0x13f6,
    JOB_AVAILABLE_TMC_SOURCES_RESULT = 0x13f7,
    JOB_FUNCTIONAL_TMC_SOURCES_RESULT = 0x13f8,
    JOB_REQUESTED_TMC_SOURCES_RESULT = 0x13f9,
    JOB_SELECTED_TMC_SOURCES_RESULT = 0x13fa,
    JOB_GET_AFFECTED_LOCATIONS_START = 0x13fb,
    JOB_GET_AFFECTED_LOCATIONS_RESULT = 0x13fc,
    JOB_GET_POSITION_INFORMATION_START = 0x13fd,
    JOB_GET_POSITION_INFORMATION_RESULT = 0x13fe,
    JOB_GET_SOURCE_INFORMATION_START = 0x13ff,
    JOB_GET_SOURCE_INFORMATION_RESULT = 0x1400,
    JOB_GET_RECEPTION_INFORMATION_START = 0x1401,
    JOB_GET_RECEPTION_INFORMATION_RESULT = 0x1402,
    JOB_CONTROL_TMC_SOURCE_START = 0x1403,
    JOB_CONTROL_TMC_SOURCE_RESULT = 0x1404,
    JOB_MESSAGE_ROUTE_ANALYSIS_RESULT = 0x1405,
    JOB_CURRENT_ROUTE_ID_RESULT = 0x1406,
    JOB_GET_ROUTE_INFORMATION_START = 0x1407,
    JOB_GET_ROUTE_INFORMATION_RESULT = 0x1408,
    JOB_TMC_SOURCE_EVENT_RESULT = 0x1409,
    JOB_TMC_REMOVE_MESSAGES_START = 0x140a,
    JOB_TMC_REMOVE_MESSAGES_RESULT = 0x140b,
    JOB_SET_TMC_SOURCE_TABLE_START = 0x140c,
    JOB_GET_TMC_SOURCE_TABLE_START = 0x140d,
    JOB_SET_GET_TMC_SOURCE_TABLE_RESULT = 0x140e,
    JOB_TMC_LAST = 0x140f,
    JOB_TMC_SHM_NOTIFICATION = 0x1482,
    JOB_TMC_SHM_PARAMETER_START = 0x1483,
    JOB_TMC_SHM_COMAND_START = 0x1484,
    JOB_TMC_SHM_COMAND_RESULT = 0x1485,
    JOB_TMC_SHM_MESSAGE_STREAM = 0x1486,
    JOB_TMC_SHM_MESSAGE_DETAIL_START = 0x1487,
    JOB_TMC_SHM_MESSAGE_DETAIL_RESULT = 0x1488,
    JOB_TMC_SHM_LOCATION_START = 0x1489,
    JOB_TMC_SHM_LOCATION_RESULT = 0x148a,
    JOB_TMC_SHM_EVENT_START = 0x148b,
    JOB_TMC_SHM_EVENT_RESULT = 0x148c,
    JOB_TMC_SHM_POSITION_INFORMATION_START = 0x148d,
    JOB_TMC_SHM_POSITION_INFORMATION_RESULT = 0x148e,
    JOB_TMC_SHM_AFFECTED_LOCATIONS_START = 0x148f,
    JOB_TMC_SHM_AFFECTED_LOCATIONS_RESULT = 0x1490,
    JOB_TMC_SHM_ROUTE_INFORMATION_START = 0x1491,
    JOB_TMC_SHM_ROUTE_INFORMATION_RESULT = 0x1492,
    JOB_TMC_SHM_CURRENT_ROUTE_ID_RESULT = 0x1493,
    JOB_TMC_SHM_GET_RECEPTION_INFORMATION_START = 0x1494,
    JOB_TMC_SHM_GET_RECEPTION_INFORMATION_RESULT = 0x1495,
    JOB_TMC_SHM_GET_SOURCE_INFORMATION_START = 0x1496,
    JOB_TMC_SHM_GET_SOURCE_INFORMATION_RESULT = 0x1497,
    JOB_TMC_SHARED_MEMORY_SIRIUS_STATE_RESULT = 0x15b2
};

const char *jobName(const int type)
{
    switch (type) {
    case JOB_ERROR:
        return s_error;
    case JOB_RESERVED:
        return s_reserved;
    case JOB_AVAILABLE_LOCATION_TABLES:
        return s_availableLocationTables;
    case JOB_MESSAGE_DIRECTORY_RESULT:
        return s_messageDirectoryResult;
    case JOB_MESSAGE_LOCATION_START:
        return s_messageLocationStart;
    case JOB_MESSAGE_LOCATION_RESULT:
        return s_messageLocationResult;
    case JOB_MESSAGE_EVENT_START:
        return s_messageEventStart;
    case JOB_MESSAGE_EVENT_RESULT:
        return s_messageEventResult;
    case JOB_POS_CURRENT_COUNTRY_RESULT:
        return s_posCurrentCountryResult;
    case JOB_SET_REQUESTED_TMC_SOURCES_START:
        return s_setRequestedTMCSourcesStart;
    case JOB_AVAILABLE_TMC_SOURCES_RESULT:
        return s_availableTMCSourcesResult;
    case JOB_FUNCTIONAL_TMC_SOURCES_RESULT:
        return s_functionalTMCSourcesResult;
    case JOB_REQUESTED_TMC_SOURCES_RESULT:
        return s_requestedTMCSourcesResult;
    case JOB_SELECTED_TMC_SOURCES_RESULT:
        return s_selectedTMCSourcesResult;
    case JOB_GET_AFFECTED_LOCATIONS_START:
        return s_getAffectedLocationsStart;
    case JOB_GET_AFFECTED_LOCATIONS_RESULT:
        return s_getAffectedLocationsResult;
    case JOB_GET_POSITION_INFORMATION_RESULT:
        return s_getPositionInformationResult;
    case JOB_GET_SOURCE_INFORMATION_START:
        return s_getSourceInformationStart;
    case JOB_GET_SOURCE_INFORMATION_RESULT:
        return s_getSourceInformationResult;
    case JOB_GET_RECEPTION_INFORMATION_RESULT:
        return s_getReceptionInformationResult;
    case JOB_CONTROL_TMC_SOURCE_START:
        return s_controlTMCSourceStart;
    case JOB_CONTROL_TMC_SOURCE_RESULT:
        return s_controlTMCSourceResult;
    case JOB_CURRENT_ROUTE_ID_RESULT:
        return s_currentRouteIDResult;
    case JOB_GET_ROUTE_INFORMATION_START:
        return s_getRouteInformationStart;
    case JOB_GET_ROUTE_INFORMATION_RESULT:
        return s_getRouteInformationResult;
    case JOB_TMC_SOURCE_EVENT_RESULT:
        return s_tMCSourceEventResult;
    case JOB_TMC_REMOVE_MESSAGES_START:
        return s_tMCRemoveMessagesStart;
    case JOB_TMC_REMOVE_MESSAGES_RESULT:
        return s_tMCRemoveMessagesResult;
    case JOB_GET_TMC_SOURCE_TABLE_START:
        return s_getTMCSourceTableStart;
    case JOB_SET_GET_TMC_SOURCE_TABLE_RESULT:
        return s_setGetTMCSourceTableResult;
    case JOB_TMC_LAST:
        return s_tmcLast;
    case JOB_TMC_SHM_NOTIFICATION:
        return s_tMCShmNotification;
    case JOB_TMC_SHM_PARAMETER_START:
        return s_tMCShmParameterStart;
    case JOB_TMC_SHM_COMAND_START:
        return s_tMCShmComandStart;
    case JOB_TMC_SHM_COMAND_RESULT:
        return s_tMCShmComandResult;
    case JOB_TMC_SHM_MESSAGE_DETAIL_START:
        return s_tMCShmMessageDetailStart;
    case JOB_TMC_SHM_MESSAGE_DETAIL_RESULT:
        return s_tMCShmMessageDetailResult;
    case JOB_TMC_SHM_LOCATION_START:
        return s_tMCShmLocationStart;
    case JOB_TMC_SHM_EVENT_START:
        return s_tMCShmEventStart;
    case JOB_TMC_SHM_EVENT_RESULT:
        return s_tMCShmEventResult;
    case JOB_TMC_SHM_POSITION_INFORMATION_START:
        return s_tMCShmPositionInformationStart;
    case JOB_TMC_SHM_AFFECTED_LOCATIONS_START:
        return s_tMCShmAffectedLocationsStart;
    case JOB_TMC_SHM_AFFECTED_LOCATIONS_RESULT:
        return s_tMCShmAffectedLocationsResult;
    case JOB_TMC_SHM_ROUTE_INFORMATION_START:
        return s_tMCShmRouteInformationStart;
    case JOB_TMC_SHM_CURRENT_ROUTE_ID_RESULT:
        return s_tMCShmCurrentRouteIDResult;
    case JOB_TMC_SHM_GET_RECEPTION_INFORMATION_START:
        return s_tMCShmGetReceptionInformationStart;
    case JOB_TMC_SHM_GET_RECEPTION_INFORMATION_RESULT:
        return s_tMCShmGetReceptionInformationResult;
    case JOB_TMC_SHM_GET_SOURCE_INFORMATION_START:
        return s_tMCShmGetSourceInformationStart;
    case JOB_TMC_SHM_GET_SOURCE_INFORMATION_RESULT:
        return s_tMCShmGetSourceInformationResult;
    case JOB_TMC_SHARED_MEMORY_SIRIUS_STATE_RESULT:
        return s_tMCSharedMemorySiriusStateResult;
    case JOB_MESSAGE_DIRECTORY_MAX_RESULT:
        return s_messageDirectoryMaxResult;
    case JOB_GET_POSITION_INFORMATION_START:
        return s_getPositionInformationStart;
    case JOB_SET_REQUESTED_TMC_SOURCES_RESULT:
        return s_setRequestedTMCSourcesResult;
    case JOB_SET_TMC_SOURCE_TABLE_START:
        return s_setTMCSourceTableStart;
    case JOB_MESSAGE_ROUTE_ANALYSIS_RESULT:
        return s_messageRouteAnalysisResult;
    case JOB_GET_RECEPTION_INFORMATION_START:
        return s_getReceptionInformationStart;
    case JOB_TMC_SHM_MESSAGE_STREAM:
        return s_tMCShmMessageStream;
    case JOB_TMC_SHM_LOCATION_RESULT:
        return s_tMCShmLocationResult;
    case JOB_TMC_SHM_POSITION_INFORMATION_RESULT:
        return s_tMCShmPositionInformationResult;
    case JOB_TMC_SHM_ROUTE_INFORMATION_RESULT:
        return s_tMCShmRouteInformationResult;
    default:
        return s_unknown;
    }
}
