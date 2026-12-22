/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBFunctionWindowMethod.h"
#include "CHBString.h"

class CHBRemoteWindowBase {
public:
    virtual void vf00();

private:
    int m_4[103];
};

class CHBLocalWindowBase {
public:
    virtual void vf00();

private:
    int m_4[128];
};

class CHBRemoteWindowFunction : public CHBRemoteWindowBase, public CHBWindowFunction {
public:
    void request(long long handle, unsigned short window, unsigned char column, const CHBString &text)
        __asm__("FUN_0923b5c4");
};

class CHBLocalWindowFunction : public CHBLocalWindowBase, public CHBWindowFunction {
public:
    int search(unsigned short window, unsigned char column, const CHBString &text) __asm__("FUN_0923e6a0");
};

class CHBFunctionSearchArrayWindow : public CHBFunctionWindowMethod {
public:
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0923b234");

private:
    unsigned short windowId(long long handle) __asm__("FUN_0923b148");
    unsigned char column(long long handle) __asm__("FUN_0923b188");
    CHBString text(long long handle) __asm__("FUN_0923b1c8");
};

extern const CHBTraceInfo traceStartResultAck __asm__("d_09d835c0");
extern const char sSenderhandleCouldnTBeRead[] __asm__("s_099ef044");

void CHBFunctionSearchArrayWindow::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartResultAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(sSenderhandleCouldnTBeRead);
        return;
    }
    long long handle = sessionHandle(sender.value(), receiver);
    if (hasSession(handle)) {
        CHBMethodSession *current = session(handle);
        if (current) {
            CHBParameterList *parameters = &current->m_statusParameters;
            if (areReadable(stream, parameters, receiver)) {
                stream->m_position = 0;
                if (sender.read(stream, 0))
                    readParameters(stream, parameters);
            }
            unsigned short window = windowId(handle);
            unsigned char position = column(handle);
            CHBString value = text(handle);
            if (m_block) {
                CHBWindowFunction *function = m_block->find(window);
                if (function) {
                    if (function->isRemote()) {
                        static_cast<CHBRemoteWindowFunction &>(*function).request(handle, window, position, value);
                    } else if (static_cast<CHBLocalWindowFunction &>(*function).search(window, position, value) != -1) {
                        endSession(handle);
                    } else {
                        setError(handle, 7);
                        endSession(handle);
                    }
                }
            }
        }
    }
}
