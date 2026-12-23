/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGNavAppStub9sendErrorEj=0x0816e074 _ZN15CGNavAppMessagenwEj=0x0807e738 _ZN15CGNavAppMessageC1ERK10CHBProcessij=0x08179704 */
#include "CGNavAppStub.h"

enum { NAV_STATE_ERROR = 1 };

void CGNavAppStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000023:
        m_states[0] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000024:
        m_states[1] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000022:
        m_states[2] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002e:
        m_states[3] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000007:
        m_states[4] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000008:
        m_states[5] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001f:
        m_states[6] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_states[7] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002b:
        m_states[8] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002d:
        m_states[9] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002c:
        m_states[10] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002a:
        m_states[11] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000046:
        m_states[12] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000013:
        m_states[13] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000010:
        m_states[14] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000018:
        m_states[15] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000019:
        m_states[16] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000050:
        m_states[17] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000051:
        m_states[18] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000012:
        m_states[19] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000021:
        m_states[20] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000020:
        m_states[21] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000017:
        m_states[22] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000016:
        m_states[23] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000052:
        m_states[24] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000014:
        m_states[25] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001b:
        m_states[26] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001e:
        m_states[27] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000026:
        m_states[28] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000027:
        m_states[29] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000025:
        m_states[30] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000028:
        m_states[31] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000011:
        m_states[32] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000015:
        m_states[33] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001a:
        m_states[34] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000044:
        m_states[35] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000043:
        m_states[36] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000042:
        m_states[37] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000047:
        m_states[38] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000031:
        m_states[39] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000033:
        m_states[40] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003c:
        m_states[41] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003d:
        m_states[42] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000002f:
        m_states[43] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000032:
        m_states[44] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000035:
        m_states[45] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003b:
        m_states[46] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000030:
        m_states[47] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000034:
        m_states[48] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000045:
        m_states[49] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003a:
        m_states[50] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000039:
        m_states[51] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000036:
        m_states[52] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000038:
        m_states[53] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000037:
        m_states[54] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000009:
        m_states[55] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_states[56] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000049:
        m_states[57] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000005c:
        m_states[58] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_states[59] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_states[60] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000056:
        m_states[61] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000c:
        m_states[62] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000005b:
        m_states[63] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000048:
        m_states[64] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000005d:
        m_states[65] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000b:
        m_states[66] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000a:
        m_states[67] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000f:
        m_states[68] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000e:
        m_states[69] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000058:
        m_states[70] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000005:
        m_states[71] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000006:
        m_states[72] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004b:
        m_states[73] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000041:
        m_states[74] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000057:
        m_states[75] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000040:
        m_states[76] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000005a:
        m_states[77] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004a:
        m_states[78] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_states[79] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000000d:
        m_states[80] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000054:
        m_states[81] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000055:
        m_states[82] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000053:
        m_states[83] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003e:
        m_states[84] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000003f:
        m_states[85] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004f:
        m_states[86] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004d:
        m_states[87] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004c:
        m_states[88] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000004e:
        m_states[89] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001c:
        m_states[90] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000059:
        m_states[91] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc000001d:
        m_states[92] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000029:
        m_states[93] = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x8000000c:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000d:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000a:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000009:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x8000000b:
        kind = CHBStubMessage::RequestError;
        break;
    case 29:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 31:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 30:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 32:
        request = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 79:
        request = 0x8000000c;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 33:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 80:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 28:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 4:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 5:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 1:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 81:
        request = 0x8000000d;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 82:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 27:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 64:
        request = 0x8000000a;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 23:
        request = 0x80000003;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 20:
        request = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 21:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 9:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 11:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 13:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 17:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 15:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 10:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 14:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 12:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 7:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 22:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 8:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 37:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 42:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 62:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 63:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 49:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 36:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 40:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 51:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 50:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 48:
        request = 0x80000008;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 46:
        request = 0x80000007;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 45:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 61:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 47:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 38:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 41:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 39:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 66:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 43:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 54:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 55:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 57:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 52:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 56:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 53:
        request = 0x80000009;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 70:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 72:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 74:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 75:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 69:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 76:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 73:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 77:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 71:
        request = 0x8000000b;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavAppMessage *msg = new CGNavAppMessage(process, kind, id);
        sendErrorMessage(client, msg);
    }
}
