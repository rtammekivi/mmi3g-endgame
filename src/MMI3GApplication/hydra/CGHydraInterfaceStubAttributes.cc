/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGHydraMessageC1ERKiij=0x08c8a780 memcpy=0x08049910 */
#include "CGHydraInterfaceStub.h"

void CGHydraInterfaceStub::rejectRequest(unsigned id)
{
    unsigned responseId = id;
    int type = 0;
    switch (id) {
    case 0xc0000000:
        m_layersState = Invalid;
        type = 515;
        break;
    case 0xc0000001:
        m_positionState = Invalid;
        type = 515;
        break;
    case 0xc0000002:
        m_rangeState = Invalid;
        type = 515;
        break;
    case 0xc0000003:
        m_errorState = Invalid;
        type = 515;
        break;
    case 0xc0000004:
        m_scaleState = Invalid;
        type = 515;
        break;
    case 0x80000000:
        type = 513;
        break;
    case 0x80000003:
        type = 513;
        break;
    case 0x80000001:
        type = 513;
        break;
    case 0x80000002:
        type = 513;
        break;
    case 0x80000004:
        type = 513;
        break;
    case 0x80000005:
        type = 513;
        break;
    case 0x80000006:
        type = 513;
        break;
    case 0x80000007:
        type = 513;
        break;
    case 0x80000008:
        type = 513;
        break;
    case 0x80000009:
        type = 513;
        break;
    case 0:
        responseId = 0x80000000;
        type = 516;
        break;
    case 3:
        responseId = 0x80000003;
        type = 516;
        break;
    case 1:
        responseId = 0x80000001;
        type = 516;
        break;
    case 2:
        responseId = 0x80000002;
        type = 516;
        break;
    case 4:
        responseId = 0x80000004;
        type = 516;
        break;
    case 9:
        responseId = 0x80000005;
        type = 516;
        break;
    case 10:
        responseId = 0x80000006;
        type = 516;
        break;
    case 11:
        responseId = 0x80000007;
        type = 516;
        break;
    case 12:
        responseId = 0x80000008;
        type = 516;
        break;
    case 13:
        responseId = 0x80000009;
        type = 516;
        break;
    }
    int client = findClient(responseId);
    if (client >= 0) {
        const int &address = m_clients[client].m_address;
        CGHydraMessage *message = new CGHydraMessage(address, type, id);
        sendError(client, message);
    }
}

void CGHydraInterfaceStub::updateErrorPending(const SGErrorPending &error)
{
    if (m_errorState == Valid && m_error == error)
        return;
    m_error = error;
    notifyAttribute(0xc0000003);
}

void CGHydraInterfaceStub::updateMatchedPosition(const SGMatchedPosition &position)
{
    if (m_positionState == Valid && m_position == position)
        return;
    m_position = position;
    notifyAttribute(0xc0000001);
}

bool SGNavigableRange::operator==(const SGNavigableRange &other) const
{
    return m_0 == other.m_0 && m_4 == other.m_4 && m_8 == other.m_8 && m_16 == other.m_16
        && m_24 == other.m_24;
}

bool SGMatchedPosition::operator==(const SGMatchedPosition &other) const
{
    return m_valid == other.m_valid && m_4 == other.m_4 && m_8 == other.m_8 && m_24 == other.m_24
        && m_28 == other.m_28 && m_68 == other.m_68 && m_76 == other.m_76;
}
