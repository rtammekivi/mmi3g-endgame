/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI13CPlaybackModeEixEi=0x0878541c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 sprintf=0x0804bf58 */
#pragma interface
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo t0879bbe0 __asm__("d_09cf9238");
extern const char m0879bbe0[] __asm__("s_095fecc0");
extern const char q0879bbe0[] __asm__("s_095febb0");
extern const CHBTraceInfo t0879b260 __asm__("d_09cf92e0");
extern const char m0879b260a[] __asm__("s_095fe80c");
extern const char m0879b260b[] __asm__("s_095fe82c");
extern const char m0879b260c[] __asm__("s_095fe848");
extern const char m0879b260d[] __asm__("s_095fe864");
extern const char m0879b260e[] __asm__("s_095fe888");
extern const char m0879b260f[] __asm__("s_095fe8b0");
extern const char m0879b260g[] __asm__("s_095fe8d4");
extern const char m0879b260h[] __asm__("s_095fe8fc");

extern const CHBTraceInfo t0879b394 __asm__("d_09cf92bc");
extern const char m0879b394a[] __asm__("s_095fe91c");
extern const char m0879b394b[] __asm__("s_095fe93c");
extern const char m0879b394c[] __asm__("s_095fe968");
extern const char m0879b394d[] __asm__("s_095fe9a4");
const char *playStateName0879b394(int state) __asm__("FUN_08f75518");
int sessionStateFromPlayState0879b394(int state) __asm__("FUN_087adb58");
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int TraceEvent0879b394(int code, ...) __asm__("FUN_0804b9c4");


extern const CHBTraceInfo t0879acd8 __asm__("d_09cf92ec");
extern const char m0879acd8a[] __asm__("s_095fe504");
extern const char m0879acd8b[] __asm__("s_095fe52c");
const char *skipModeName(const int &mode) __asm__("FUN_0879e4ac");
void skipFolder0879acd8(char *sub, CPFolderPath *path, char *position, int direction) __asm__("FUN_08794164");

class C0879bbe0;
void sf0879bbe0(char *sub, int *mode, const long long &folderID, const unsigned long long &entryID, int b, int c,
                const long long &contentType, const CHBString &query) __asm__("FUN_08793cec");

class C0879bbe0 : public C_095fb50c_0 {
public:
    void setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                              const long long &contentType) __asm__("FUN_0879bbe0");
    void setPlaybackMode(const CPlaybackMode &mode) __asm__("FUN_0879b260");
    void requestSkip(const int &mode) __asm__("FUN_0879acd8");
    int mmePlayState() __asm__("FUN_0879b394");
    char m_pad[0x5bc - 0x20];
    int m_playmode[16];
};

void C0879bbe0::setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                     const long long &contentType)
{
    CHBTrace trace(&t0879bbe0);
    trace.info(m0879bbe0, entryID, contentType);
    CHBString query(q0879bbe0);
    sf0879bbe0((char *)this + 48, &m_playmode[15], folderID, entryID, b, c, contentType, query);
    m_model->vf16(m_playmode[15]);
    m_tracksessions->setFolderForPlayMode(&m_model->modes()[m_playmode[15]], m_playmode[15], entryID, query);
    setPlaybackMode(m_model->modes()[m_playmode[15]]);
}

void C0879bbe0::setPlaybackMode(const CPlaybackMode &mode)
{
    CHBTrace trace(&t0879b260);
    int random;
    int off;
    int all;
    int one;
    int two;
    if (mode.m_random == 2) {
        if (mode.m_repeat == 4) {
            trace.info(m0879b260a);
            random = 100;
        } else {
            trace.info(m0879b260b);
            random = 1;
        }
    } else {
        trace.info(m0879b260c);
        random = 0;
    }
    m_player->setRandom(random);
    switch (mode.m_repeat) {
    case 2:
        trace.info(m0879b260d);
        off = 0;
        m_player->setRepeat(off);
        break;
    case 4:
        if (mode.m_random == 2)
            trace.info(m0879b260e);
        else
            trace.info(m0879b260f);
        all = 100;
        m_player->setRepeat(all);
        break;
    case 1:
        trace.info(m0879b260g);

        m_player->setRepeat(one = 2);
        break;
    default:
        trace.info(m0879b260h);
        two = 1;
        m_player->setRepeat(two);
        break;
    }
}

int C0879bbe0::mmePlayState()
{
    int state = 0;
    CHBTrace trace(&t0879b394);
    if (m_player->m_124 == 2) {
        {
            CPlayerStatus status(m_player->m_status);
            if (trace.isEnabled(64))
                trace.debug(m0879b394a, status.m_state, playStateName0879b394(status.m_state));
            state = sessionStateFromPlayState0879b394(status.m_state);
        }
    } else {
        trace.info(m0879b394b);
    }
    if (state == 3) {
        if (m_model->m_playmode != m_playmode[15] || m_model->m_228 != 2) {
            trace.info(m0879b394c);
            requestSetPlaybackMode(m_playmode[15]);
        }
    }
    char text[200];
    sprintf(text, m0879b394d, sessionStateName(state));
    TraceEvent0879b394(0x30000020, 501, text);
    return state;
}

void C0879bbe0::requestSkip(const int &mode)
{
    CHBTrace trace(&t0879acd8);
    if (trace.isEnabled(64))
        trace.debug(m0879acd8a, mode, skipModeName(mode));
    switch (mode) {
    case 0:
        m_dvd->sendKey(15);
        break;
    case 1:
        m_dvd->sendKey(16);
        break;
    case 2:
        m_dvd->sendKey(16);
        break;
    case 3:
        skipFolder0879acd8((char *)this + 48, &m_model->m_folderPath, (char *)this + 0x5cc, 0);
        break;
    case 4:
        skipFolder0879acd8((char *)this + 48, &m_model->m_folderPath, (char *)this + 0x5cc, 1);
        break;
    default:
        trace.warning(m0879acd8b);
        break;
    }
}
