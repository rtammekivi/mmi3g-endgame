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

inline int isFailedResult(int type)
{
    return type != NAV_RESULT_DATA_OK && type != NAV_RESULT_OK;
}

#endif
