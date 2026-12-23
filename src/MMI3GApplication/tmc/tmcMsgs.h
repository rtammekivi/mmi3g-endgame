#ifndef TMCMSGS_H
#define TMCMSGS_H

struct CTmcMsg {
    enum {
        ERROR = -1,
        LOCATION_TABLE = 5100,
        CURRENT_COUNTRY = 5108,
        SELECT_SOURCES = 5109,
        SELECT_SOURCES_RESULT = 5110,
        AVAILABLE_SOURCES = 5111,
        SELECTED_SOURCES = 5113,
        SOURCE_EVENT = 5129,
        SOURCE_SETTING = 5132,
        SHARED_MEMORY_PARAMETER = 5251,
        COMMAND = 5252,
        COMMAND_RESULT = 5253,
        MESSAGE_STREAM = 5254,
        MESSAGE_DETAIL = 5255,
        MESSAGE_DETAIL_RESULT = 5256,
        LOCATION = 5258,
        EVENT = 5260,
        POSITION_INFORMATION = 5262,
        AFFECTED_LOCATIONS = 5264,
        ROUTE_INFORMATION = 5266,
        CURRENT_ROUTE_ID = 5267,
        RECEPTION_INFORMATION = 5269,
        SOURCE_INFORMATION = 5271,
        SIRIUS_STATE = 5554
    };

    unsigned m_jobId;
    int m_type;
};

struct CTmcMsgError : CTmcMsg {
    unsigned m_8;
    unsigned m_orderType;
};

struct CTmcMsgLocationTable : CTmcMsg {
    unsigned m_countDown;
    unsigned m_countryCode;
    unsigned m_tableNumber;
    unsigned m_ccalpha2;
    char m_countryName[4];
};

struct CTmcMsgCurrentCountry : CTmcMsg {
    unsigned m_countryCode;
    char m_country[4];
};

struct CTmcMsgSources : CTmcMsg {
    unsigned m_sources;
};

struct CTmcMsgSourceEvent : CTmcMsg {
    unsigned m_8;
    unsigned m_12;
    unsigned char m_event;
};

struct CTmcMsgSharedMemory : CTmcMsg {
    unsigned m_pid;
    unsigned m_address;
    unsigned m_length;
    char m_path[256];
    unsigned m_offset;
};

struct CTmcMsgCommandResult : CTmcMsg {
    enum { STOP = 1, CONTINUE = 2, LANGUAGE_CHANGE = 4, METRIC_CHANGE = 8 };

    unsigned m_command;
};

struct CTmcMsgStream : CTmcMsg {
    enum { INSERT = 1, REMOVE = 2, UPDATE = 4 };

    struct Entry {
        int m_storageId;
        int m_newStorageId;
        int m_change;
    };

    int m_count;
    Entry m_entries[1];
};

struct CTmcMsgDetail : CTmcMsg {
    unsigned m_messageId;
    unsigned m_countDown;
    unsigned m_16;
    unsigned m_error;
};

struct CTmcMsgText : CTmcMsg {
    unsigned m_messageId;
    unsigned m_countDown;
    unsigned m_16;
    unsigned m_code;
    unsigned m_kind;
    char m_text[4];
};

struct CTmcMsgPositionInformation : CTmcMsg {
    unsigned m_messageId;
    unsigned m_12;
    int m_count;
    int m_begin[16];
    int m_end[16];
};

struct CTmcMsgAffectedLocations : CTmcMsg {
    struct Location {
        unsigned short m_code;
        unsigned short m_value;
    };

    unsigned m_messageId;
    unsigned m_12;
    int m_count;
    Location m_locations[1];
};

struct CTmcMsgRouteInformation : CTmcMsg {
    unsigned m_messageId;
    unsigned m_12;
    unsigned m_routeId;
    unsigned m_expectedDelay;
    unsigned m_expectedVelocity;
    unsigned m_startDistance;
    unsigned m_endDistance;
    unsigned m_lastExitPosition;
};

struct CTmcMsgSourceInformation : CTmcMsg {
    unsigned m_messageId;
    unsigned m_12;
    unsigned m_source;
    char m_provider[4];
};

struct CTmcMsgCurrentRouteId : CTmcMsg {
    unsigned m_routeId;
};

struct CTmcMsgReceptionInformation : CTmcMsg {
    unsigned m_messageId;
    unsigned m_12;
    unsigned m_firstRx;
    unsigned m_lastRx;
    unsigned m_expire;
    unsigned m_localTime;
};

struct CTmcMsgSiriusState : CTmcMsg {
    enum { NO_SUBSCRIPTION = 2, ACTIVE = 3 };

    int m_state;
};

#endif
