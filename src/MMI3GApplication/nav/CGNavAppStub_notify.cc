/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNavAppStub.h"

void CGNavAppStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000023: {
        m_states[0] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue0(m_data.m_value0);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000024: {
        m_states[1] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue4(m_data.m_value4);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000022: {
        m_states[2] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue8(m_data.m_value8);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002e: {
        m_states[3] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute12(m_data.m_attribute12);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_states[4] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute36(m_data.m_attribute36);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000008: {
        m_states[5] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute60(m_data.m_attribute60);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001f: {
        m_states[6] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue72(m_data.m_value72);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000000: {
        m_states[7] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue76(m_data.m_value76);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002b: {
        m_states[8] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue80(m_data.m_value80);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002d: {
        m_states[9] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue84(m_data.m_value84);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002c: {
        m_states[10] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue88(m_data.m_value88);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002a: {
        m_states[11] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue92(m_data.m_value92);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000046: {
        m_states[12] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setFlag96(m_data.m_flag96);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000013: {
        m_states[13] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute100(m_data.m_attribute100);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000010: {
        m_states[14] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute116(m_data.m_attribute116);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000018: {
        m_states[15] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue148(m_data.m_value148);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000019: {
        m_states[16] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue152(m_data.m_value152);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000050: {
        m_states[17] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue156(m_data.m_value156);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000051: {
        m_states[18] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue160(m_data.m_value160);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000012: {
        m_states[19] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue164(m_data.m_value164);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000021: {
        m_states[20] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue168(m_data.m_value168);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000020: {
        m_states[21] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue172(m_data.m_value172);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000017: {
        m_states[22] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute176(m_data.m_attribute176);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000016: {
        m_states[23] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue180(m_data.m_value180);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000052: {
        m_states[24] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute184(m_data.m_attribute184);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000014: {
        m_states[25] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue192(m_data.m_value192);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001b: {
        m_states[26] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue196(m_data.m_value196);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001e: {
        m_states[27] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue200(m_data.m_value200);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000026: {
        m_states[28] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue204(m_data.m_value204);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000027: {
        m_states[29] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue208(m_data.m_value208);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000025: {
        m_states[30] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue212(m_data.m_value212);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000028: {
        m_states[31] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue216(m_data.m_value216);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000011: {
        m_states[32] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute220(m_data.m_attribute220);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000015: {
        m_states[33] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute224(m_data.m_attribute224);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001a: {
        m_states[34] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue312(m_data.m_value312);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000044: {
        m_states[35] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue316(m_data.m_value316);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000043: {
        m_states[36] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue320(m_data.m_value320);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000042: {
        m_states[37] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue324(m_data.m_value324);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000047: {
        m_states[38] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute328(m_data.m_attribute328);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000031: {
        m_states[39] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute464(m_data.m_attribute464);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000033: {
        m_states[40] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute468(m_data.m_attribute468);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003c: {
        m_states[41] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue500(m_data.m_value500);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003d: {
        m_states[42] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute504(m_data.m_attribute504);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000002f: {
        m_states[43] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue536(m_data.m_value536);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000032: {
        m_states[44] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue540(m_data.m_value540);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000035: {
        m_states[45] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue544(m_data.m_value544);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003b: {
        m_states[46] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue548(m_data.m_value548);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000030: {
        m_states[47] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue552(m_data.m_value552);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000034: {
        m_states[48] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue556(m_data.m_value556);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000045: {
        m_states[49] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute560(m_data.m_attribute560);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003a: {
        m_states[50] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue660(m_data.m_value660);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000039: {
        m_states[51] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue664(m_data.m_value664);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000036: {
        m_states[52] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute668(m_data.m_attribute668);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000038: {
        m_states[53] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute672(m_data.m_attribute672);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000037: {
        m_states[54] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue760(m_data.m_value760);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000009: {
        m_states[55] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute764(m_data.m_attribute764);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_states[56] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute900(m_data.m_attribute900);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000049: {
        m_states[57] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute904(m_data.m_attribute904);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000005c: {
        m_states[58] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute928(m_data.m_attribute928);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_states[59] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue1308(m_data.m_value1308);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_states[60] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue1312(m_data.m_value1312);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000056: {
        m_states[61] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute1316(m_data.m_attribute1316);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000c: {
        m_states[62] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute1332(m_data.m_attribute1332);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000005b: {
        m_states[63] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute1396(m_data.m_attribute1396);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000048: {
        m_states[64] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute1776(m_data.m_attribute1776);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000005d: {
        m_states[65] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute1860(m_data.m_attribute1860);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000b: {
        m_states[66] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue2240(m_data.m_value2240);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000a: {
        m_states[67] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setFlag2244(m_data.m_flag2244);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000f: {
        m_states[68] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue2248(m_data.m_value2248);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000e: {
        m_states[69] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue2252(m_data.m_value2252);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000058: {
        m_states[70] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue2256(m_data.m_value2256);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_states[71] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2260(m_data.m_attribute2260);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_states[72] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2276(m_data.m_attribute2276);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004b: {
        m_states[73] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2300(m_data.m_attribute2300);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000041: {
        m_states[74] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue2324(m_data.m_value2324);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000057: {
        m_states[75] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2328(m_data.m_attribute2328);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000040: {
        m_states[76] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2708(m_data.m_attribute2708);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000005a: {
        m_states[77] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute2844(m_data.m_attribute2844);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004a: {
        m_states[78] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3224(m_data.m_attribute3224);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_states[79] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3248(m_data.m_attribute3248);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000d: {
        m_states[80] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3252(m_data.m_attribute3252);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000054: {
        m_states[81] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3264(m_data.m_attribute3264);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000055: {
        m_states[82] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3268(m_data.m_attribute3268);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000053: {
        m_states[83] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue3280(m_data.m_value3280);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003e: {
        m_states[84] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3284(m_data.m_attribute3284);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000003f: {
        m_states[85] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3384(m_data.m_attribute3384);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004f: {
        m_states[86] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue3396(m_data.m_value3396);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004d: {
        m_states[87] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue3400(m_data.m_value3400);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004c: {
        m_states[88] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue3404(m_data.m_value3404);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000004e: {
        m_states[89] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3408(m_data.m_attribute3408);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001c: {
        m_states[90] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3956(m_data.m_attribute3956);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000059: {
        m_states[91] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute3976(m_data.m_attribute3976);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001d: {
        m_states[92] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute4004(m_data.m_attribute4004);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000029: {
        m_states[93] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute4036(m_data.m_attribute4036);
            sendAttribute(client, msg);
        }
        break;
    }
    }
}
