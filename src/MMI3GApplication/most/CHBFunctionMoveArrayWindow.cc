/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionWindowMethod.h"

class CHBFunctionMoveArrayWindow : public CHBFunctionWindowMethod {
public:
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0923f6ac");
    void readSTARTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0923f8b4");

private:
    unsigned short windowId(long long handle) __asm__("FUN_0923f5ac");
    int columnPosition(long long handle) __asm__("FUN_0923f5ec");
    int moveDirection(long long handle) __asm__("FUN_0923f62c");
    int stepCount(long long handle) __asm__("FUN_0923f66c");
};

extern const CHBTraceInfo traceStartResultAck __asm__("d_09d83638");
extern const CHBTraceInfo traceStartAck __asm__("d_09d8362c");
extern const char senderHandleUnreadable[] __asm__("s_099ef984");
extern const char sSenderhandleCouldnTBeRead[] __asm__("s_099ef944");
extern const char sCHBFunctionMoveArrayWindowCpp[] __asm__("s_099ef964");
extern const char sSessionCouldnTBeDeleted[] __asm__("s_099ef9a4");

static inline void writeFunctionId(CHBMessageStream &stream, unsigned short functionId)
{
    unsigned char byte = functionId >> 8;
    stream.writeByte(byte);
    byte = functionId;
    stream.writeByte(byte);
}

void CHBFunctionMoveArrayWindow::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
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
            int steps = stepCount(handle);
            int position = columnPosition(handle);
            int direction = moveDirection(handle);
            if (!m_block) {
                hbAssertFailed(408, sCHBFunctionMoveArrayWindowCpp);
            } else {
                CHBWindowFunction *function = m_block->find(window);
                if (function) {
                    function->moveWindow(handle, window, position, steps, direction, 1);
                } else {
                    CHBMessageStream info;
                    unsigned char code = 2;
                    info.writeByte(code);
                    writeFunctionId(info, window);
                    sendErrorAck(handle, 7, info);
                }
            }
        }
    }
}

void CHBFunctionMoveArrayWindow::readSTARTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(senderHandleUnreadable);
        return;
    }
    long long handle = sessionHandle(sender.value(), receiver);
    if (hasSession(handle)) {
        CHBMethodSession *current = session(handle);
        if (current) {
            CHBParameterList *parameters = &current->m_resultParameters;
            if (areReadable(stream, parameters, receiver)) {
                stream->m_position = 0;
                if (sender.read(stream, 0))
                    readParameters(stream, parameters);
            }
            unsigned short window = windowId(handle);
            int steps = stepCount(handle);
            int position = columnPosition(handle);
            int direction = moveDirection(handle);
            if (!m_block) {
                hbAssertFailed(475, sCHBFunctionMoveArrayWindowCpp);
            } else {
                CHBWindowFunction *function = m_block->find(window);
                if (function) {
                    function->moveWindow(handle, window, position, steps, direction, 0);
                    if (!deleteSession(handle))
                        trace.error(sSessionCouldnTBeDeleted);
                } else {
                    CHBMessageStream info;
                    unsigned char code = 2;
                    info.writeByte(code);
                    writeFunctionId(info, window);
                    sendErrorAck(handle, 7, info);
                }
            }
        }
    }
}
