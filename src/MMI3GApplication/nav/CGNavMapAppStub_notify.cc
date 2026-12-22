/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNavMapAppStub.h"

void CGNavMapAppStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_states[0] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue0(m_data.m_value0);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_states[1] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setFlag4(m_data.m_flag4);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000013: {
        m_states[2] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue8(m_data.m_value8);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_states[3] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue12(m_data.m_value12);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001b: {
        m_states[4] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute16(m_data.m_attribute16);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        m_states[5] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute36(m_data.m_attribute36);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000017: {
        m_states[6] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute64(m_data.m_attribute64);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_states[7] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute80(m_data.m_attribute80);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000021: {
        m_states[8] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue96(m_data.m_value96);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001c: {
        m_states[9] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue100(m_data.m_value100);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001a: {
        m_states[10] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue104(m_data.m_value104);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000007: {
        m_states[11] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute108(m_data.m_attribute108);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000009: {
        m_states[12] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute124(m_data.m_attribute124);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000008: {
        m_states[13] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue140(m_data.m_value140);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_states[14] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue144(m_data.m_value144);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000020: {
        m_states[15] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue148(m_data.m_value148);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000c: {
        m_states[16] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setPosition152(m_data.m_position152);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001d: {
        m_states[17] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute160(m_data.m_attribute160);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001f: {
        m_states[18] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setLevel168(m_data.m_level168);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000a: {
        m_states[19] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue172(m_data.m_value172);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000b: {
        m_states[20] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute176(m_data.m_attribute176);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000018: {
        m_states[21] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute196(m_data.m_attribute196);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000010: {
        m_states[22] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue364(m_data.m_value364);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000d: {
        m_states[23] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute368(m_data.m_attribute368);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000012: {
        m_states[24] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute388(m_data.m_attribute388);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000f: {
        m_states[25] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue408(m_data.m_value408);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000000e: {
        m_states[26] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute412(m_data.m_attribute412);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000011: {
        m_states[27] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue500(m_data.m_value500);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000016: {
        m_states[28] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue504(m_data.m_value504);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000015: {
        m_states[29] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setFactor508(m_data.m_factor508);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000019: {
        m_states[30] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute512(m_data.m_attribute512);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        m_states[31] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute532(m_data.m_attribute532);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000014: {
        m_states[32] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue556(m_data.m_value556);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc000001e: {
        m_states[33] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setValue560(m_data.m_value560);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000022: {
        m_states[34] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute564(m_data.m_attribute564);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000023: {
        m_states[35] = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavMapAppMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setAttribute616(m_data.m_attribute616);
            sendAttribute(client, msg);
        }
        break;
    }
    }
}
