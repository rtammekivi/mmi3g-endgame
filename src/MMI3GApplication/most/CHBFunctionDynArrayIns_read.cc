/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionArrayWindows.h"

class CHBStreamParameter : public CHBParameter {
public:
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual const CHBMessageStream &value();
};

extern const CHBTraceInfo traceInsertAck __asm__("d_09d83674");
extern const char sErrorReadingSenderhandle[] __asm__("s_099efd78");
extern const char sCHBFunctionDynArrayInsCpp[] __asm__("s_099efd94");

CHBMessageStream CHBFunctionDynArrayIns::records(long long handle)
{
    CHBMessageStream result;
    CHBMethodSession *current = session(handle);
    if (current) {
        current->m_readMask.set(3);
        result = static_cast<CHBStreamParameter *>(current->m_statusParameters.at(3))->value();
    }
    return result;
}

void CHBFunctionDynArrayIns::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceInsertAck);
    CHBParaTag sender(0);
    if (!sender.read(stream, 0)) {
        trace.error(sErrorReadingSenderhandle);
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
            unsigned short function = functionId(handle);
            unsigned short rowTag = tag(handle);
            unsigned short rowCount = count(handle);
            CHBMessageStream rows = records(handle);
            if (!m_block) {
                hbAssertFailed(400, sCHBFunctionDynArrayInsCpp);
            } else {
                CHBDynArrayFunction *array = static_cast<CHBArrayFunctionBlock *>(m_block)->findDynArray(function);
                if (array)
                    array->insertRows(handle, rowTag, rowCount, rows);
            }
        }
    }
}
