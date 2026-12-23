/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionArrayWindows.h"

extern const CHBTraceInfo traceStartResultAck __asm__("d_09d83680");
extern const CHBTraceInfo traceStartAck __asm__("d_09d8368c");
extern const char sErrorReadingSenderhandle[] __asm__("s_099efea4");
extern const char sCHBFunctionDynArrayDelCpp[] __asm__("s_099efec0");

static inline void writeFunctionId(CHBMessageStream &stream, unsigned short functionId)
{
    unsigned char byte = functionId >> 8;
    stream.writeByte(byte);
    byte = functionId;
    stream.writeByte(byte);
}

void CHBFunctionDynArrayDel::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartResultAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(sErrorReadingSenderhandle);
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
        unsigned short function = functionId(handle);
        unsigned short rowTag = tag(handle);
        unsigned short rowCount = count(handle);
        if (!m_block) {
            hbAssertFailed(326, sCHBFunctionDynArrayDelCpp);
        } else {
            CHBDynArrayFunction *array = static_cast<CHBArrayFunctionBlock *>(m_block)->findDynArray(function);
            if (array) {
                array->removeRows(handle, rowTag, rowCount, 1);
            } else {
                CHBMessageStream info;
                unsigned char code = 2;
                info.writeByte(code);
                writeFunctionId(info, function);
                sendErrorAck(handle, 6, info);
            }
        }
    }
}

void CHBFunctionDynArrayDel::readSTARTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(sErrorReadingSenderhandle);
        return;
    }
    long long handle = sessionHandle(sender.value(), receiver);
    if (hasSession(handle)) {
        CHBParameterList *parameters = &session(handle)->m_resultParameters;
        if (areReadable(stream, parameters, receiver)) {
            stream->m_position = 0;
            if (sender.read(stream, 0))
                readParameters(stream, parameters);
        }
        unsigned short function = functionId(handle);
        unsigned short rowTag = tag(handle);
        unsigned short rowCount = count(handle);
        if (!m_block) {
            hbAssertFailed(388, sCHBFunctionDynArrayDelCpp);
        } else {
            CHBDynArrayFunction *array = static_cast<CHBArrayFunctionBlock *>(m_block)->findDynArray(function);
            if (array) {
                array->removeRows(handle, rowTag, rowCount, 0);
            } else {
                CHBMessageStream info;
                unsigned char code = 2;
                info.writeByte(code);
                writeFunctionId(info, function);
                sendErrorAck(handle, 6, info);
            }
        }
    }
}
