/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"

class CDTCPParams {
public:
    void setAuthentication(const int &value) { m_authentication = value; }
    void setSource(const int &value) { m_source = value; }
    void setSink(const int &value) { m_sink = value; }
    void setMode(const unsigned char &value) { m_mode = value; }
    void setSourceLogId(const unsigned short &value) { m_sourceLogId = value; }
    void setSinkLogId(const unsigned short &value) { m_sinkLogId = value; }

private:
    int m_authentication;
    int m_source;
    int m_sink;
    unsigned char m_mode;
    unsigned short m_sourceLogId;
    unsigned short m_sinkLogId;
};

struct CDTCPRequest : public CHBRequestMessage {
    CDTCPParams m_params;
};

class CGDTCPProxy : public CHBRequestProxy {
public:
    int requestCKE(const void *owner, const int &authentication, const int &source, const int &sink, const unsigned char mode,
                   const unsigned short sourceLogId, const unsigned short sinkLogId) __asm__("FUN_08451290");

private:
    CDTCPRequest *newRequest(int code) __asm__("FUN_08451240");
};

int CGDTCPProxy::requestCKE(const void *owner, const int &authentication, const int &source, const int &sink,
                            const unsigned char mode, const unsigned short sourceLogId, const unsigned short sinkLogId)
{
    attach(0x80000000, ++m_sequence, owner);
    CDTCPRequest *request = newRequest(0);
    CDTCPParams &params = request->m_params;
    params.setAuthentication(authentication);
    params.setSource(source);
    params.setSink(sink);
    params.setMode(mode);
    params.setSourceLogId(sourceLogId);
    params.setSinkLogId(sinkLogId);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
