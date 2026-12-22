#ifndef TMCMESSAGEDETAIL_H
#define TMCMESSAGEDETAIL_H

#include "tmcMessageStorage.h"

typedef struct TmcDetailRequest {
    int m_messageId;
    unsigned m_wanted;
    unsigned m_sent;
} TmcDetailRequest;

void tmcSendDetail(TmcMessageStorage *storage, int type, int request, const TmcDetailRequest *detail)
    __asm__("FUN_0825aed4");

#endif
