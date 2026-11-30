#pragma interface
#include "media_audio_base.h"

struct INvVideo {
    struct ICallback {
        virtual ~ICallback();
        virtual void v0(), v1();
    };
};

struct CMediaVideoBase : INvRefCountImpl, CMedia, INvVideo::ICallback {
    virtual ~CMediaVideoBase();
    virtual void f0(), f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17(), f18(), f19(), f20(), f21(), f22(), m8();
};

struct CDspMediaVideoBase : CMediaVideoBase {
    CDspMediaVideoBase(const char *name, const char *tag);
    virtual ~CDspMediaVideoBase();
};
