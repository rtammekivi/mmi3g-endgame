/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV6ACSink=0x094e2d60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CStateUnusedC1Eii=0x08383bc4 _ZN28CStatePendingResourceRequestC1Eii=0x08383c48 _ZN15CStateConnectedC1Eii=0x08383ccc _ZN26CStatePendingAudioSettingsC1Eii=0x08383d50 _ZN14CStateFadedOutC1Eii=0x08383dd4 _ZN19CStatePendingFadeInC1Eii=0x08383e58 _ZN13CStateFadedInC1Eii=0x08383edc _ZN20CStatePendingFadeOutC1Eii=0x08383fe4 _ZN32CStatePendingChangeAudioSettingsC1Eii=0x08383f60 _ZN13CStateStoppedC1Eii=0x08384068 _ZN19CStatePendingRejectC1Eii=0x083840ec _ZN12ACTransitionC1EM6ACSinkFvvEP7ACState=0x08383a38 _ZN6ACSinkC1Ei=0x083844b4 */
#pragma interface

void *operator new(unsigned n) throw();

class ACSink;
typedef void (ACSink::*ACAction)();

extern const ACAction act8386030 __asm__("d_094e2eb4");
extern const ACAction act8386580 __asm__("d_094e2ebc");
extern const ACAction act8385efc __asm__("d_094e2ec4");
extern const ACAction act8385f0c __asm__("d_094e2ecc");
extern const ACAction act8385f48 __asm__("d_094e2ed4");
extern const ACAction act8385fd0 __asm__("d_094e2edc");
extern const ACAction act8386628 __asm__("d_094e2ee4");
extern const ACAction act83864b0 __asm__("d_094e2eec");
extern const ACAction act8386140 __asm__("d_094e2ef4");
extern const ACAction act8386182 __asm__("d_094e2efc");
extern const ACAction act8386124 __asm__("d_094e2f04");
extern const ACAction act8386132 __asm__("d_094e2f0c");
extern const ACAction act8386174 __asm__("d_094e2f14");
extern const ACAction act83863b8 __asm__("d_094e2f1c");
extern const ACAction act83860f8 __asm__("d_094e2f24");
extern const ACAction act8385ed0 __asm__("d_094e2f2c");
extern const ACAction act838614e __asm__("d_094e2f34");

class ACState {
public:
    virtual ~ACState();
    virtual void exit();
    virtual void enter();
    virtual ACState *next(int event, unsigned short id);
    struct ACTransition **m_trans;
    int m_volume;
    int m_id;
};

struct ACTransition {
    ACTransition(ACAction action, ACState *target);
    ACAction m_action;
    ACState *m_target;
};

class CStateUnused : public ACState {
public:
    CStateUnused(int id, int volume);
};

class CStatePendingResourceRequest : public ACState {
public:
    CStatePendingResourceRequest(int id, int volume);
};

class CStateConnected : public ACState {
public:
    CStateConnected(int id, int volume);
};

class CStatePendingAudioSettings : public ACState {
public:
    CStatePendingAudioSettings(int id, int volume);
};

class CStateFadedOut : public ACState {
public:
    CStateFadedOut(int id, int volume);
};

class CStatePendingFadeIn : public ACState {
public:
    CStatePendingFadeIn(int id, int volume);
};

class CStateFadedIn : public ACState {
public:
    CStateFadedIn(int id, int volume);
};

class CStatePendingFadeOut : public ACState {
public:
    CStatePendingFadeOut(int id, int volume);
};

class CStatePendingChangeAudioSettings : public ACState {
public:
    CStatePendingChangeAudioSettings(int id, int volume);
};

class CStateStopped : public ACState {
public:
    CStateStopped(int id, int volume);
};

class CStatePendingReject : public ACState {
public:
    CStatePendingReject(int id, int volume);
};

class ACSink {
public:
    ACSink(int id);
    virtual ~ACSink();

private:
    ACState *m_state;
    CStateUnused m_unused;
    CStatePendingResourceRequest m_pendingResource;
    CStateConnected m_connected;
    CStatePendingAudioSettings m_pendingSettings;
    CStateFadedOut m_fadedOut;
    CStatePendingFadeIn m_pendingFadeIn;
    CStateFadedIn m_fadedIn;
    CStatePendingFadeOut m_pendingFadeOut;
    CStatePendingChangeAudioSettings m_pendingChange;
    CStateStopped m_stopped;
    CStatePendingReject m_pendingReject;
    unsigned short m_id;
    int m_connection;
};

ACSink::ACSink(int id)
    : m_state(0),
      m_unused(0, 1),
      m_pendingResource(1, 0),
      m_connected(2, 1),
      m_pendingSettings(3, 0),
      m_fadedOut(4, 1),
      m_pendingFadeIn(5, 0),
      m_fadedIn(6, 1),
      m_pendingFadeOut(7, 0),
      m_pendingChange(9, 0),
      m_stopped(10, 1),
      m_pendingReject(11, 0),
      m_id(id),
      m_connection(-1)
{
    m_unused.m_trans[0] = new ACTransition(act8386030, &m_pendingResource);
    m_unused.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_unused.m_trans[2] = new ACTransition(act8385efc, &m_connected);
    m_pendingResource.m_trans[1] = new ACTransition(act8385efc, &m_connected);
    m_pendingResource.m_trans[3] = new ACTransition(act8385f0c, &m_unused);
    m_pendingResource.m_trans[4] = new ACTransition(act8385f48, &m_pendingReject);
    m_pendingResource.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingResource.m_trans[22] = new ACTransition(act8385fd0, &m_pendingReject);
    m_connected.m_trans[5] = new ACTransition(act8386628, &m_pendingSettings);
    m_connected.m_trans[6] = new ACTransition(0, &m_stopped);
    m_connected.m_trans[22] = new ACTransition(act8385fd0, &m_pendingReject);
    m_connected.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingSettings.m_trans[8] = new ACTransition(act83864b0, &m_stopped);
    m_pendingSettings.m_trans[17] = new ACTransition(0, &m_stopped);
    m_pendingSettings.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_fadedOut.m_trans[11] = new ACTransition(act8386140, &m_pendingFadeIn);
    m_fadedOut.m_trans[21] = new ACTransition(act8386182, &m_stopped);
    m_fadedOut.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingFadeIn.m_trans[12] = new ACTransition(act8386124, &m_fadedIn);
    m_pendingFadeIn.m_trans[13] = new ACTransition(0, &m_fadedOut);
    m_pendingFadeIn.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_fadedIn.m_trans[14] = new ACTransition(act8386628, &m_pendingChange);
    m_fadedIn.m_trans[11] = new ACTransition(0, &m_pendingFadeIn);
    m_fadedIn.m_trans[18] = new ACTransition(act8386132, &m_pendingFadeOut);
    m_fadedIn.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingFadeOut.m_trans[19] = new ACTransition(act8386174, &m_fadedOut);
    m_pendingFadeOut.m_trans[20] = new ACTransition(0, &m_fadedIn);
    m_pendingFadeOut.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingChange.m_trans[15] = new ACTransition(act83863b8, &m_pendingChange);
    m_pendingChange.m_trans[14] = new ACTransition(0, &m_pendingChange);
    m_pendingChange.m_trans[17] = new ACTransition(act83860f8, &m_fadedIn);
    m_pendingChange.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_stopped.m_trans[10] = new ACTransition(act8385ed0, &m_fadedOut);
    m_stopped.m_trans[7] = new ACTransition(0, &m_connected);
    m_stopped.m_trans[22] = new ACTransition(act8385fd0, &m_pendingReject);
    m_stopped.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_pendingReject.m_trans[23] = new ACTransition(act838614e, &m_unused);
    m_pendingReject.m_trans[4] = new ACTransition(act838614e, &m_unused);
    m_pendingReject.m_trans[3] = new ACTransition(act838614e, &m_unused);
    m_pendingReject.m_trans[24] = new ACTransition(act8386580, &m_unused);
    m_state = &m_unused;
}
