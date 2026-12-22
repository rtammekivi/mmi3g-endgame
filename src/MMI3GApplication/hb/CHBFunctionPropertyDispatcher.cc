/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN29CHBFunctionPropertyDispatcher14readSETMessageEP16CHBMessageStreami=0x080985ec _ZN29CHBFunctionPropertyDispatcher17readSETGETMessageEP16CHBMessageStreami=0x0809867c _ZN29CHBFunctionPropertyDispatcher14readGETMessageEP16CHBMessageStreami=0x0809870c */
#include "CHBFunctionPropertyDispatcher.h"

extern const unsigned char opTypeSet __asm__("d_093d82f0");
extern const unsigned char opTypeSetGet __asm__("d_093d82ef");
extern const unsigned char opTypeGet __asm__("d_093d82ee");

void CHBFunctionPropertyDispatcher::readSETMessage(CHBMessageStream *stream, int receiver)
{
    if (m_handler && !m_handler->onSet(m_functionId, stream)) {
        CHBMessageStream info;
        info.writeByte(opTypeSet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    }
}

void CHBFunctionPropertyDispatcher::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    if (m_handler && !m_handler->onSetGet(m_functionId, stream)) {
        CHBMessageStream info;
        info.writeByte(opTypeSetGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    }
}

void CHBFunctionPropertyDispatcher::readGETMessage(CHBMessageStream *stream, int receiver)
{
    if (m_handler && !m_handler->onGet(m_functionId, stream)) {
        CHBMessageStream info;
        info.writeByte(opTypeGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    }
}
