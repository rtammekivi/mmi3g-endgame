/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN34CSPHSplashscreenCtrlRequestFailureC1ERK10CHBProcessij=0x088d443c */
void *operator new(unsigned size) throw();

struct CHBProcess {
    int m_0[2];
};

struct CHBStubClient {
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0[4];
};

class CSPHSplashscreenCtrlRequestFailure {
public:
    CSPHSplashscreenCtrlRequestFailure(const CHBProcess &process, int result, unsigned id);
    int m_0[15];
};

class CSPHSplashscreenCtrlStub {
public:
    void requestFailed(unsigned id) __asm__("FUN_088d3864");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int index, CSPHSplashscreenCtrlRequestFailure *event) __asm__("FUN_0806f2a0");

    int m_0[4];
    CHBStubClientList m_clients;
};

void CSPHSplashscreenCtrlStub::requestFailed(unsigned id)
{
    int result = 0;
    if (id == 0x80000000)
        result = 0x201;
    int index = findClient(id);
    if (index >= 0)
        send(index, new CSPHSplashscreenCtrlRequestFailure(m_clients.at(index).m_process, result, id));
}
