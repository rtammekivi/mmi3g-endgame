/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CSGTimeImpl.h"

enum { STATE_VALID = 2 };

enum {
    ATTRIBUTE_LOCALTIME = 0xc0000000,
    ATTRIBUTE_TIMEZONE = 0xc0000001,
    ATTRIBUTE_TIMEZONE_NAME = 0xc0000002,
    ATTRIBUTE_DAYLIGHTSAVING = 0xc0000003,
    ATTRIBUTE_TIMEZONE_OFFSET = 0xc0000004,
    ATTRIBUTE_UTC = 0xc0000005,
    ATTRIBUTE_QUALITY = 0xc0000006,
    ATTRIBUTE_USER_OFFSET = 0xc0000007,
    ATTRIBUTE_LOCALTIME_TM = 0xc0000008,
    ATTRIBUTE_VALID = 0xc0000009,
    ATTRIBUTE_HOUR_BELL = 0xc000000a,
    ATTRIBUTE_MINUTE_BELL = 0xc000000b
};

void CSGTimeStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case ATTRIBUTE_LOCALTIME:
        m_state[0] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_localtime = localtime();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_TIMEZONE:
        m_state[1] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_timezone = timezone();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_TIMEZONE_NAME:
        m_state[2] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_timezoneName = timezoneName();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_TIMEZONE_OFFSET:
        m_state[3] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_timezoneOffset = timezoneOffset();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_DAYLIGHTSAVING:
        m_state[4] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_daylightsaving = daylightsaving();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_UTC:
        m_state[5] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_utc = utc();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_QUALITY:
        m_state[6] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_quality = quality();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_USER_OFFSET:
        m_state[7] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_userOffset = userOffset();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_LOCALTIME_TM:
        m_state[8] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_localtimeTM = localtimeTM();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_VALID:
        m_state[9] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_valid = valid();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_HOUR_BELL:
        m_state[10] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_hourBell = hourBell();
            sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_MINUTE_BELL:
        m_state[11] = STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CSGTimeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_minuteBell = minuteBell();
            sendAttribute(client, message);
        }
        break;
    }
}
