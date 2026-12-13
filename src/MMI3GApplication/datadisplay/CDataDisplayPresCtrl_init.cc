/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDDOrderC1Ev=0x088bc9e0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

struct CDDOrder {
    CDDOrder();
    ~CDDOrder() {}
    int m_param;
    int m_order;
};

template <> void CHBList<CDDOrder>::append(const CDDOrder &value) __asm__("FUN_088bfb9c");
template <> void CHBList<CDDOrder>::remove(int first, int last) __asm__("FUN_088bf5c0");

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");
int hbStringAt(const CHBString *s, int i) __asm__("FUN_08077918");

class CDDAttribute {
public:
    int send(bool now) __asm__("FUN_08c5ae20");
    CDDAttribute *setFrame(int frame) __asm__("FUN_088bc27c");
    CDDAttribute *setPowerMask(int mask) __asm__("FUN_088bc1f4");
    CDDAttribute *setPower(int power) __asm__("FUN_088bc238");
    CDDAttribute *setLength(unsigned char len) __asm__("FUN_088bc44c");
    CDDAttribute *setSymbolType(int type) __asm__("FUN_088bc48c");
    CDDAttribute *setSymbolPos(int pos) __asm__("FUN_088bc4cc");
    CDDAttribute *setSymbol(const CHBString &s) __asm__("FUN_088bc50c");
};

class CDDModel {
public:
    CDDAttribute *power() __asm__("FUN_09203e70");
    CDDAttribute *version() __asm__("FUN_09203e82");
    CDDAttribute *frameRequest() __asm__("FUN_09203e96");
    CDDAttribute *fieldStrength() __asm__("FUN_09203f0e");
};

class CDDBase0 {
public:
    virtual ~CDDBase0();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void dumpStatus();
    char m_pad[16];
};

class CDataDisplayPresCtrl : public CDDBase0 {
public:
    void handleStoreToVector(const CDDOrder &order) __asm__("FUN_088c0030");
    void processFrameRequest(const int &frame, bool fromQueue) __asm__("FUN_088c015c");
    void processVersionRequest(bool fromQueue) __asm__("FUN_088c02cc");
    void processPowerRequest(const int &power, bool fromQueue) __asm__("FUN_088c03a0");
    void processInit() __asm__("FUN_088c04a0");
    void processSetPhoneFieldStrength(const CHBString &symbol, bool fromQueue) __asm__("FUN_088c0694");
    void requestSetPhoneFieldStrength(const CHBString &symbol) __asm__("FUN_088c07f8");

    int getTitleCell() __asm__("FUN_088bc95c");
    void administrateTxBuffer() __asm__("FUN_088bca14");
    void activateFrame(const int &frame) __asm__("FUN_088bcc84");
    void initComplete() __asm__("FUN_088bcd64");
    static int toFrameId(const int &frame) __asm__("FUN_088bcdcc");
    const char *orderName(const int &order) __asm__("FUN_088bd21c");
    const char *orderFrameName(const CDDOrder &order) __asm__("FUN_088bd374");
    void startTimer(int timer, int ms) __asm__("FUN_088bd5ac");
    void processGetTxBufferFreeElements() __asm__("FUN_088bd628");
    bool canSendToFBlock(bool fromQueue) __asm__("FUN_088bd6b4");
    void processResetMembers() __asm__("FUN_088bfd2c");
    const int &combiPowerState() const { return m_combiPowerState; }

    char m_pad14[0x80 - 0x14];
    int m_combiPowerState;
    char m_pad84[0x198 - 0x84];
    CDDModel *m_model;
    char m_pad19c[0x1ac - 0x19c];
    int m_fieldStrengthSet;
    char m_pad1b0[0x1e0 - 0x1b0];
    CHBString m_fieldStrength;
    char m_pad1e4[0x21c - 0x1e4];
    int m_mainState;
    int m_initState;
    char m_pad224[0x228 - 0x224];
    CHBList<CDDOrder> m_queue;
    int m_pending[28];
    char m_pad2ac[0x2bc - 0x2ac];
    int m_power;
    char m_pad2c0[0x2e4 - 0x2c0];
};

extern const CHBTraceInfo traceHandleStoreToVector __asm__("d_09d00e24");
extern const CHBTraceInfo traceProcessFrameRequest __asm__("d_09d00f2c");
extern const CHBTraceInfo traceProcessVersionRequest __asm__("d_09d00f38");
extern const CHBTraceInfo traceProcessPowerRequest __asm__("d_09d00f44");
extern const CHBTraceInfo traceProcessInit __asm__("d_09d00f5c");
extern const CHBTraceInfo traceProcessSetPhoneFieldStrength __asm__("d_09d00f8c");
extern const CHBTraceInfo traceRequestSetPhoneFieldStrength __asm__("d_09d01034");
extern const char s_empty[] __asm__("d_096997b8");
extern const char s_09699c84[] __asm__("s_09699c84");
extern const char s_09699ca0[] __asm__("s_09699ca0");
extern const char s_09699cd4[] __asm__("s_09699cd4");
extern const char s_09699cf8[] __asm__("s_09699cf8");
extern const char s_09699d18[] __asm__("s_09699d18");
extern const char s_09699d40[] __asm__("s_09699d40");
extern const char s_09699d60[] __asm__("s_09699d60");
extern const char s_09699d80[] __asm__("s_09699d80");
extern const char s_09699da8[] __asm__("s_09699da8");
extern const char s_09699de0[] __asm__("s_09699de0");
extern const char s_09699e10[] __asm__("s_09699e10");
extern const char s_09699e3c[] __asm__("s_09699e3c");
extern const char s_09699e80[] __asm__("s_09699e80");
extern const char s_09699ea4[] __asm__("s_09699ea4");
extern const char s_09699ec4[] __asm__("s_09699ec4");
extern const char s_09699ee4[] __asm__("s_09699ee4");
extern const char s_09699f00[] __asm__("s_09699f00");
extern const char s_09699f20[] __asm__("s_09699f20");
extern const char s_09699f44[] __asm__("s_09699f44");
extern const char s_09699f60[] __asm__("s_09699f60");
extern const char s_09699f9c[] __asm__("s_09699f9c");
extern const char s_09699fc0[] __asm__("s_09699fc0");
extern const char s_09699fe0[] __asm__("s_09699fe0");
extern const char s_0969a008[] __asm__("s_0969a008");
extern const char s_0969a040[] __asm__("s_0969a040");
extern const char s_0969a068[] __asm__("s_0969a068");
extern const char s_0969a07c[] __asm__("s_0969a07c");
extern const char s_0969a0ac[] __asm__("s_0969a0ac");

void CDataDisplayPresCtrl::handleStoreToVector(const CDDOrder &order)
{
    CHBTrace trace(&traceHandleStoreToVector);
    trace.info(s_09699c84);
    if (m_queue.count() > 29) {
        trace.warning(s_09699ca0, m_queue.count());
        dumpStatus();
        processResetMembers();
        startTimer(0, 500);
    } else if (m_pending[order.m_order] == 1) {
        if (trace.isEnabled(32))
            traceNotice(&trace, s_09699cd4, orderName(order.m_order), orderFrameName(order));
    } else {
        m_queue.append(order);
        m_pending[order.m_order] = 1;
        if (trace.isEnabled(32))
            traceNotice(&trace, s_09699cf8, orderName(order.m_order), orderFrameName(order));
    }
}

void CDataDisplayPresCtrl::processFrameRequest(const int &frame, bool fromQueue)
{
    CHBTrace trace(&traceProcessFrameRequest);
    CDDOrder order;
    order.m_param = frame;
    switch (frame) {
    case 1:
        trace.warning(s_09699d18);
        order.m_order = 3;
        break;
    case 2:
        trace.warning(s_09699d40);
        order.m_order = 4;
        break;
    case 3:
        trace.warning(s_09699d60);
        order.m_order = 5;
        break;
    default:
        trace.warning(s_09699d80);
        order.m_order = 0;
        return;
    }
    if (!canSendToFBlock(fromQueue)) {
        if (!fromQueue)
            handleStoreToVector(order);
        return;
    }
    administrateTxBuffer();
    m_model->frameRequest()->setFrame(toFrameId(frame));
    m_model->frameRequest()->send(true);
    if (fromQueue) {
        m_queue.remove(0, 0);
        int z = 0;
        m_pending[order.m_order] = z;
        trace.warning(s_09699da8, order.m_order);
    }
}

void CDataDisplayPresCtrl::processVersionRequest(bool fromQueue)
{
    CHBTrace trace(&traceProcessVersionRequest);
    CDDOrder order;
    order.m_param = 0;
    order.m_order = 2;
    if (!canSendToFBlock(fromQueue)) {
        if (!fromQueue)
            handleStoreToVector(order);
        return;
    }
    administrateTxBuffer();
    m_model->version()->send(true);
    if (fromQueue) {
        m_queue.remove(0, 0);
        m_pending[2] = 0;
        trace.warning(s_09699de0);
    }
}

void CDataDisplayPresCtrl::processPowerRequest(const int &power, bool fromQueue)
{
    CHBTrace trace(&traceProcessPowerRequest);
    CDDOrder order;
    order.m_param = 0;
    order.m_order = 1;
    if (!canSendToFBlock(fromQueue)) {
        if (!fromQueue)
            handleStoreToVector(order);
        return;
    }
    administrateTxBuffer();
    m_model->power()->setPowerMask(63);
    m_model->power()->setPower(power);
    m_model->power()->send(false);
    if (fromQueue) {
        m_queue.remove(0, 0);
        m_pending[1] = 0;
        trace.warning(s_09699e10);
    }
}

void CDataDisplayPresCtrl::processInit()
{
    CHBTrace trace(&traceProcessInit);
    trace.info(s_09699e3c);
    switch (m_initState) {
    case 0:
        trace.warning(s_09699e80);
        m_initState = 1;
        processGetTxBufferFreeElements();
        break;
    case 2:
        trace.warning(s_09699ea4);
        m_initState = 3;
        m_power = 2;
        processPowerRequest(2, false);
        break;
    case 4:
        trace.warning(s_09699ec4);
        m_initState = 5;
        m_power = 1;
        processPowerRequest(1, false);
        break;
    case 6:
        trace.warning(s_09699ee4);
        m_initState = 7;
        processVersionRequest(false);
        break;
    case 8:
        trace.warning(s_09699f00);
        m_initState = 9;
        processFrameRequest(1, false);
        break;
    case 10:
        trace.warning(s_09699f20);
        m_initState = 11;
        processFrameRequest(2, false);
        break;
    case 12:
        trace.warning(s_09699f44);
        m_initState = 13;
        processFrameRequest(3, false);
        break;
    case 14:
        if (trace.isEnabled(32))
            traceNotice(&trace, s_09699f60, combiPowerState());
        m_mainState = 4;
        m_initState = 14;
        trace.warning(s_09699f9c);
        initComplete();
        break;
    default:
        trace.error(s_09699fc0);
        break;
    }
}

void CDataDisplayPresCtrl::processSetPhoneFieldStrength(const CHBString &symbol, bool fromQueue)
{
    CHBTrace trace(&traceProcessSetPhoneFieldStrength);
    m_fieldStrength = symbol;
    m_fieldStrengthSet = 1;
    CDDOrder order;
    order.m_param = 1;
    order.m_order = 27;
    if (!canSendToFBlock(fromQueue)) {
        if (!fromQueue)
            handleStoreToVector(order);
        return;
    }
    activateFrame(1);
    trace.info(s_09699fe0);
    administrateTxBuffer();
    m_model->fieldStrength()->setLength(m_fieldStrength.size());
    m_model->fieldStrength()->setSymbolType(4);
    m_model->fieldStrength()->setSymbolPos(0);
    m_model->fieldStrength()->setSymbol(m_fieldStrength);
    m_model->fieldStrength()->send(false);
    if (fromQueue) {
        m_queue.remove(0, 0);
        int z = 0;
        m_pending[27] = z;
        trace.info(s_0969a008);
    }
}

void CDataDisplayPresCtrl::requestSetPhoneFieldStrength(const CHBString &symbol)
{
    CHBTrace trace(&traceRequestSetPhoneFieldStrength);
    trace.info(s_0969a040);
    if (getTitleCell() == 5 && combiPowerState() == 2) {
        int ok = 0;
        {
            CHBString empty(s_empty);
            if (symbol == empty || hbStringAt(&symbol, 0) == 0xe000 || hbStringAt(&symbol, 0) == 0xe001 ||
                hbStringAt(&symbol, 0) == 0xe002 || hbStringAt(&symbol, 0) == 0xe003 ||
                hbStringAt(&symbol, 0) == 0xe004 || hbStringAt(&symbol, 0) == 0xe005)
                ok = 1;
        }
        if (ok) {
            trace.info(s_0969a068);
            processSetPhoneFieldStrength(symbol, false);
        } else {
            trace.warning(s_0969a07c);
        }
    } else if (combiPowerState() != 2) {
        trace.warning(s_0969a0ac);
    }
}
