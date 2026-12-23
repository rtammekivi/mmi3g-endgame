/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionArrayWindows.h"

extern const CHBTraceInfo traceStartResultAck __asm__("d_09d83698");
extern const char sCouldnTReadSenderhandle[] __asm__("s_099f0020");
extern const char sCHBFunctionDestroyArrayWindowCpp[] __asm__("s_099f003c");

void CHBFunctionDestroyArrayWindow::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartResultAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(sCouldnTReadSenderhandle);
        return;
    }
    long long handle = sessionHandle(sender.value(), receiver);
    if (hasSession(handle)) {
        CHBParameterList *parameters = &session(handle)->m_statusParameters;
        if (areReadable(stream, parameters, receiver)) {
            stream->m_position = 0;
            if (sender.read(stream, 0))
                readParameters(stream, parameters);
        }
        unsigned short window = windowId(handle);
        if (!m_block) {
            hbAssertFailed(194, sCHBFunctionDestroyArrayWindowCpp);
        } else {
            CHBDynArrayFunction *function = static_cast<CHBArrayFunctionBlock *>(m_block)->findWindow(window);
            if (function)
                function->destroyWindow(handle, window);
        }
    }
}
