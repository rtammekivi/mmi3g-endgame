#ifndef CSYNCSINKREQUEST_H
#define CSYNCSINKREQUEST_H

#include "CGSyncSrcSRM.h"

#pragma interface

class CSyncResourceRecord {
public:
    CSyncResourceRecord(int kind);
    virtual ~CSyncResourceRecord();

private:
    unsigned short m_kind;
};

class CSyncSinkRequest : public CSyncResourceRecord {
public:
    CSyncSinkRequest(unsigned short kind, unsigned sourceKey, unsigned sinkKey, const CChannelList &channels, unsigned char delay);
    virtual ~CSyncSinkRequest();

private:
    unsigned m_sourceKey;
    unsigned m_sinkKey;
    CChannelList m_channels;
    unsigned char m_delay;
};

#endif
