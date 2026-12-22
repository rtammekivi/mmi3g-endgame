#ifndef CGSCONNLOGDEVCTRL_H
#define CGSCONNLOGDEVCTRL_H

#include "CGGenLogDevCtrl.h"

#pragma interface

extern const CHBTraceInfo sourceConnectInfo __asm__("d_09d7d940");
extern const char sourceConnectFile[] __asm__("d_0997f9fc");

class CSourceConnectMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_090396e4");
    int setChannels(const CMostPayload &channels) __asm__("FUN_0903973c");
    int send() __asm__("FUN_0903e870");
};

class CSourceDisconnectMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_0903968c");
    int send() __asm__("FUN_0903e520");
};

class CGSConnLogDevCtrl : public CGGenLogDevCtrl {
public:
    CGSConnLogDevCtrl(int address, CLogDevDiagnostics *diagnostics);
    virtual ~CGSConnLogDevCtrl();

    int connectSource(CSourceAllocateClient *client, unsigned source, const CMostPayload &channels, int net) __asm__("FUN_090398b8");
    int disconnectSource(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_09039a50");

private:
    int raiseSourceConnect(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_09039794");
    int raiseSourceDisconnect(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_09039954");

    CMostPayload m_channels;
    CSourceConnectMethod *m_sourceConnect;
    CSourceDisconnectMethod *m_sourceDisconnect;
};

#endif
