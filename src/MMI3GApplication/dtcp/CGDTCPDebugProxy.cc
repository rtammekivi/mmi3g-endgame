/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"

class CDTCPDebugParams {
public:
    void setAuthentication(const int &value) { m_authentication = value; }
    void setSource(const int &value) { m_source = value; }
    void setSink(const int &value) { m_sink = value; }
    void setMode(const unsigned char &value) { m_mode = value; }
    void setSourceLogId(const unsigned short &value) { m_sourceLogId = value; }
    void setSinkLogId(const unsigned short &value) { m_sinkLogId = value; }
    void setSourceKey(const unsigned short &value) { m_sourceKey = value; }
    void setSourceKeyState(const unsigned char &value) { m_sourceKeyState = value; }
    void setSinkKey(const unsigned short &value) { m_sinkKey = value; }
    void setSinkKeyState(const unsigned char &value) { m_sinkKeyState = value; }

private:
    int m_authentication;
    int m_source;
    int m_sink;
    unsigned char m_mode;
    unsigned short m_sourceLogId;
    unsigned short m_sinkLogId;
    unsigned short m_sourceKey;
    unsigned char m_sourceKeyState;
    unsigned short m_sinkKey;
    unsigned char m_sinkKeyState;
};

struct CDTCPDebugRequest : public CHBRequestMessage {
    CDTCPDebugParams m_params;
};

class CGDTCPDebugProxy : public CHBRequestProxy {
public:
    void requestCKEWithLogIDs(const int &authentication, const int &source, const int &sink, const unsigned char mode,
                              const unsigned short sourceLogId, const unsigned short sinkLogId) __asm__("FUN_0844ea3c");
    void requestCKEWithKeys(const unsigned short sourceKey, const unsigned char sourceKeyState, const unsigned short sinkKey,
                            const unsigned char sinkKeyState, const int &sink, const unsigned char mode, const unsigned short sourceLogId,
                            const unsigned short sinkLogId) __asm__("FUN_0844eab8");

private:
    CDTCPDebugRequest *newRequest(int code) __asm__("FUN_0844e9ec");
};

void CGDTCPDebugProxy::requestCKEWithLogIDs(const int &authentication, const int &source, const int &sink,
                                            const unsigned char mode, const unsigned short sourceLogId, const unsigned short sinkLogId)
{
    CDTCPDebugRequest *request = newRequest(0);
    CDTCPDebugParams &params = request->m_params;
    params.setAuthentication(authentication);
    params.setSource(source);
    params.setSink(sink);
    params.setMode(mode);
    params.setSourceLogId(sourceLogId);
    params.setSinkLogId(sinkLogId);
    post(request);
}

void CGDTCPDebugProxy::requestCKEWithKeys(const unsigned short sourceKey, const unsigned char sourceKeyState,
                                          const unsigned short sinkKey, const unsigned char sinkKeyState, const int &sink,
                                          const unsigned char mode, const unsigned short sourceLogId, const unsigned short sinkLogId)
{
    CDTCPDebugRequest *request = newRequest(2);
    CDTCPDebugParams &params = request->m_params;
    params.setSourceKey(sourceKey);
    params.setSourceKeyState(sourceKeyState);
    params.setSinkKey(sinkKey);
    params.setSinkKeyState(sinkKeyState);
    params.setSink(sink);
    params.setMode(mode);
    params.setSourceLogId(sourceLogId);
    params.setSinkLogId(sinkLogId);
    post(request);
}
