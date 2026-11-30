#include "encode_audio_iface.h"

struct CEncodeAudioBase : INvRefCountImpl, CBuffersFixed::ICallback {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    void b0() {}
    char m_priv[0x14];
    CBuffersFixed m_buffers;
    CNvEvent m_event;
};

struct CDspEncodeAudioBase : CEncodeAudioBase {
    CDspEncodeAudioBase(const char *name, const char *tag);
    virtual ~CDspEncodeAudioBase();
};
