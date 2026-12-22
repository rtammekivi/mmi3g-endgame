#ifndef CNAVREQUEST_H
#define CNAVREQUEST_H

#pragma interface

#include "CGNavRTX.h"
#include "CMostProperty.h"

class CNavRequest {
public:
    CNavRequest(int type, int id, unsigned mask, SNavRequestHandler handler, const CMostPayload &payload);
    ~CNavRequest();

    int m_type;
    int m_id;
    unsigned m_mask;
    SNavRequestHandler m_handler;
    CMostPayload m_payload;
};

#endif
