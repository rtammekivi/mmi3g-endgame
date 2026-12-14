/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12AudioManagerD1Ev=0x083803e8 _ZN12AudioManagerD0Ev=0x08380490 _ZTV12AudioManager=0x094e14ec _ZdlPv=0x0807e414 _ZN6AMBaseD2Ev=0x0838cd0c _ZN5AMOwnD1Ev=0x08386bb4 _ZN5AMMixD1Ev=0x08378bb0 _ZN5AMTabD1Ev=0x0837db68 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd955c");
extern const char msgAudioManagerDtor[] __asm__("s_094e15d4");

struct AMOwn { ~AMOwn(); };
struct AMMix { ~AMMix(); };
struct AMTab { ~AMTab(); };

class AMBase {
public:
    virtual ~AMBase();
    int m_4;
    int m_8;
};

class AudioManager : public AMBase {
public:
    virtual ~AudioManager();
    int m_12;
    AMTab *m_16;
    AMMix *m_20;
    int m_24;
    int m_28;
    AMOwn *m_32;
};

AudioManager::~AudioManager()
{
    CHBTrace trace(&traceAudioManager);
    trace.info(msgAudioManagerDtor);
    if (m_32)
        delete m_32;
    if (m_20)
        delete m_20;
    if (m_16)
        delete m_16;
    m_12 = 0;
    m_28 = 0;
}
