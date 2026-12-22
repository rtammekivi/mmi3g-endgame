/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */

struct SGTmcState {
    char m_state[12];
};

class CGTmcShmDevCtrl {
public:
    void getState(SGTmcState &state) __asm__("FUN_080d5058");

private:
    char m_control[412];
    SGTmcState m_state;
};

void CGTmcShmDevCtrl::getState(SGTmcState &state)
{
    state = m_state;
}

class CGTmcMessageQueue {
public:
    void acknowledge(int message) __asm__("FUN_080e94f4");
};

class CGTmcCmdQueue {
public:
    void acknowledge(int service, int sender, int message) __asm__("FUN_080e3c84");

private:
    char m_control[428];
    CGTmcMessageQueue m_queue;
};

void CGTmcCmdQueue::acknowledge(int service, int sender, int message)
{
    m_queue.acknowledge(message);
}
