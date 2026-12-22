#ifndef CSGNAVEVENTS_H
#define CSGNAVEVENTS_H

#pragma interface

enum {
    NAV_RESULT_OK = 512,
    NAV_RESULT_INVALID,
    NAV_RESULT_DATA_OK,
    NAV_RESULT_DATA_INVALID,
    NAV_RESULT_REQUEST_ERROR,
    NAV_RESULT_REQUEST_BUSY
};

class CSGNavAppNotificationEvent {
public:
    int m_0[6];
    int m_resultType;
    unsigned m_id;
};

class CNavCtrlEvent {
public:
    int m_0[6];
    int m_resultType;
    unsigned m_id;
};

class CSGNavLiPoiNotificationEvent {
public:
    int m_0[6];
    int m_resultType;
    unsigned m_id;
};

class CSGNavSdsNotificationEvent {
public:
    int m_0[6];
    int m_resultType;
    unsigned m_id;
};

class CSGNavRouteMemoryNotificationEvent {
public:
    int m_0[6];
    int m_resultType;
    unsigned m_id;
};

#define WARN_FAILED_NAV_RESULT(event, trace, nop, invalid, dataInvalid, requestError, requestBusy) \
    switch ((event).m_resultType) { \
    case 0: \
        (trace).warning(nop); \
        break; \
    case NAV_RESULT_INVALID: \
        (trace).warning(invalid); \
        break; \
    case NAV_RESULT_DATA_INVALID: \
        (trace).warning(dataInvalid); \
        break; \
    case NAV_RESULT_REQUEST_ERROR: \
        (trace).warning(requestError); \
        break; \
    case NAV_RESULT_REQUEST_BUSY: \
        (trace).warning(requestBusy); \
        break; \
    }

inline int isFailedResult(int type)
{
    return type != NAV_RESULT_DATA_OK && type != NAV_RESULT_OK;
}

#endif
