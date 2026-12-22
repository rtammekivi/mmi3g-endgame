/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c mkfifo=0x0804a994 */
#include "CHBTrace.h"

extern "C" int mkfifo(const char *path, int mode);
extern "C" int system(const char *command) __asm__("FUN_085d08d4");

extern const CHBTraceInfo activateInfo __asm__("d_09cf6c0c");
extern const char activateText[] __asm__("d_095de2e4");
extern const char activatingText[] __asm__("d_095de320");
extern const char deactivatingText[] __asm__("d_095de32c");
extern const char shellText[] __asm__("d_095de33c");
extern const char stdinPath[] __asm__("d_095de370");
extern const char stdoutPath[] __asm__("d_095de388");
extern const char shellCommand[] __asm__("d_095de3a0");
extern const char startedText[] __asm__("d_095de3dc");
extern const char alreadyActiveText[] __asm__("d_095de418");
extern const char persistencePath[] __asm__("d_095de458");
extern const char activeText[] __asm__("d_095de468");
extern const char notStartedText[] __asm__("d_095de4a0");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
    int m_28[2];
    int m_36;
};

class CRemoteActivateProperty {
public:
    int isActive() const __asm__("FUN_0875977c");
    void setTarget(int target) __asm__("FUN_08099c64");
    int reply(int operation) __asm__("FUN_080ac1f0");
};

struct CRemoteAccessProperties {
    char m_0[1300];
    CRemoteActivateProperty m_1300;
};

class CPDebugShell {
public:
    bool isOpen() const __asm__("FUN_08743820");
    bool open(const char *path) __asm__("FUN_087436a8");

private:
    int m_0[6];
};

class CRemoteAccessDevImpl {
public:
    void processActivate(const CMostMessage &message) __asm__("FUN_087423d8");

private:
    char m_0[160];
    CRemoteAccessProperties *m_160;
    CPDebugShell m_164;
    int m_188;
};

void CRemoteAccessDevImpl::processActivate(const CMostMessage &message)
{
    CHBTrace trace(&activateInfo);
    if (trace.isEnabled(64))
        trace.debug(activateText, message.m_20, message.m_26);
    CRemoteActivateProperty &property = m_160->m_1300;
    int active = property.isActive();
    trace.info(shellText, active == 1 ? activatingText : deactivatingText);
    if (active == 1) {
        if (m_188 == 0) {
            mkfifo(stdinPath, 384);
            mkfifo(stdoutPath, 384);
            system(shellCommand);
            m_188 = active;
        }
        trace.info(startedText);
        if (m_164.isOpen())
            trace.info(alreadyActiveText);
        else if (m_164.open(persistencePath))
            trace.info(activeText);
        else
            trace.info(notStartedText);
    }
    property.setTarget(message.m_36);
    property.reply(12);
}
