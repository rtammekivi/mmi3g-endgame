/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
class CSPHDisplayMgmtInternalCtrlRequestEvent {
public:
    int m_0[14];
    int m_state;
    int m_context;
};

struct CSPHNotificationEvent {
    int m_0[8];
    int m_result;
    unsigned m_id;
    int m_sequence;
};

class CSPHDisplayMgmtInternalCtrlBroker {
public:
    void requestState(const int &state, int context) __asm__("FUN_088d2bcc");
    void processNotification(const CSPHNotificationEvent &event) __asm__("FUN_088d3f44");

private:
    CSPHDisplayMgmtInternalCtrlRequestEvent *createRequest(unsigned id) __asm__("FUN_088d2b7c");
    void post(CSPHDisplayMgmtInternalCtrlRequestEvent *request) __asm__("FUN_08093164");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned attribute, int result, int sequence) __asm__("FUN_08093a20");
};

void CSPHDisplayMgmtInternalCtrlBroker::requestState(const int &state, int context)
{
    CSPHDisplayMgmtInternalCtrlRequestEvent *request = createRequest(0);
    request->m_state = state;
    request->m_context = context;
    post(request);
}
