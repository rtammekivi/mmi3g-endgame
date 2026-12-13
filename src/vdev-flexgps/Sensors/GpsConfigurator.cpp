#include <stdio.h>
#include <string.h>
#include "navlibs.h"

namespace Sensors {

static UbxMsgEntry s_defaultList[64] = {
    {0, 0, 0x0a, 0x04, 0, {0, 0}},
    {0, 0, 0x06, 0x13, 0, {0, 0}},
    {0, 0, 0x06, 0x06, 0, {0, 0}},
    {0, 0, 0x06, 0x0e, 0, {0, 0}},
    {0, 0, 0x06, 0x02, 1, {0x00, 0}},
    {0, 0, 0x06, 0x02, 1, {0x01, 0}},
    {0, 0, 0x06, 0x02, 1, {0x03, 0}},
    {0, 0, 0x06, 0x02, 1, {0x0c, 0}},
    {0, 0, 0x06, 0x02, 1, {0x0d, 0}},
    {0, 0, 0x06, 0x02, 1, {0x0e, 0}},
    {0, 0, 0x06, 0x02, 1, {0x0f, 0}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x01}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x02}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x03}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x04}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x06}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x08}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x11}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x12}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x20}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x21}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x22}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x30}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x31}},
    {0, 0, 0x06, 0x01, 2, {0x01, 0x32}},
    {0, 0, 0x06, 0x01, 2, {0x02, 0x10}},
    {0, 0, 0x06, 0x01, 2, {0x02, 0x11}},
    {0, 0, 0x06, 0x01, 2, {0x02, 0x20}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x01}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x02}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x03}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x06}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x07}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x08}},
    {0, 0, 0x06, 0x01, 2, {0x0a, 0x09}},
    {0, 0, 0x06, 0x01, 2, {0x0b, 0x00}},
    {0, 0, 0x06, 0x01, 2, {0x0b, 0x30}},
    {0, 0, 0x06, 0x01, 2, {0x0b, 0x31}},
    {0, 0, 0x06, 0x01, 2, {0x0d, 0x01}},
    {0, 0, 0x06, 0x01, 2, {0x0d, 0x02}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x00}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x01}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x02}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x03}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x04}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x05}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x06}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x07}},
    {0, 0, 0x06, 0x01, 2, {0xf0, 0x08}},
    {0, 0, 0x06, 0x01, 2, {0xf1, 0x00}},
    {0, 0, 0x06, 0x01, 2, {0xf1, 0x01}},
    {0, 0, 0x06, 0x01, 2, {0xf1, 0x03}},
    {0, 0, 0x06, 0x01, 2, {0xf1, 0x04}},
    {0, 0, 0x06, 0x03, 0, {0, 0}},
    {0, 0, 0x06, 0x17, 0, {0, 0}},
    {0, 0, 0x06, 0x00, 1, {0x00, 0}},
    {0, 0, 0x06, 0x00, 1, {0x01, 0}},
    {0, 0, 0x06, 0x00, 1, {0x02, 0}},
    {0, 0, 0x06, 0x08, 0, {0, 0}},
    {0, 0, 0x06, 0x11, 0, {0, 0}},
    {0, 0, 0x06, 0x16, 0, {0, 0}},
    {0, 0, 0x06, 0x10, 0, {0, 0}},
    {0, 0, 0x06, 0x07, 0, {0, 0}},
    {0, 0, 0x06, 0x04, 0, {0, 0}},
};

int (*GpsConfigurator::s_rx)(const char *, int);
int (*GpsConfigurator::s_tx)(const char *, int);

GpsConfigurator::GpsConfigurator(int version)
    : m_list(0), m_count(0), m_startTime(0), m_config(0), m_lastTime(0), m_info()
{
    m_config = getUbxConfig(version);
    getUbxConfigInfo(m_config, &m_info);
}

void GpsConfigurator::setMessageList(UbxMsgEntry *list, int count)
{
    if (list == 0) {
        list = s_defaultList;
        count = 64;
        m_count = count;
        m_list = list;
    } else {
        m_list = list;
        m_count = count;
    }
    for (int i = 0; i < m_count; i++) {
        list[i].state = 0;
        list[i].time = 0;
    }
    m_startTime = getTime();
}

void GpsConfigurator::poll()
{
    if (m_count > 0 && m_list != 0) {
        for (int i = 0; i < m_count; i++) {
            if (m_list[i].state == 0) {
            int now = getTime();
            int t = m_list[i].time;
            int d = now - t;
            if (t == 0 || d > 500) {
                unsigned char buf[2] = {0};
                short n = 0;
                if (m_list[i].len > 0)
                    buf[n++] = m_list[i].data[0];
                if (m_list[i].len > 1)
                    buf[n++] = m_list[i].data[1];
                if (sendMessage(m_list[i].cls, m_list[i].id, buf, n) == 0) {
                    m_list[i].state = 1;
                } else {
                    sendUbx(m_list[i].cls, m_list[i].id, buf, n);
                    m_list[i].time = now;
                }
            }
            }
        }
        if ((unsigned int)(getTime() - m_startTime) > 1500) {
            print("#Timeout: break read config");
            listDone();
        }
    }
}

void GpsConfigurator::ubxReceived(UbxGps *msg)
{
    char buf[1000];

    if (m_count > 0 && m_list != 0) {
        int done = 0;
        for (int i = 0; i < m_count; i++) {
            if (m_list[i].cls == msg->getClass() && m_list[i].id == msg->getId()) {
                if (m_list[i].len <= 0 || msg->m_len < m_list[i].len
                    || (m_list[i].data[0] == msg->m_data[0] && (m_list[i].len == 1 || m_list[i].data[1] == msg->m_data[1]))) {
                    if (m_list[i].state == 0) {
                        const char *s = msg->toString(buf, 1000, 1);
                        if (s != 0) {
                            print(s);
                        } else {
                            sprintf(buf, "# *unknown* class=%d id=%d", msg->getClass(), msg->getId());
                            print(buf);
                        }
                    }
                    m_list[i].state = getTime();
                }
            }
            done += m_list[i].state > 0;
        }
        if (m_count == done)
            listDone();
    }
}

int GpsConfigurator::sendMessage(unsigned char cls, unsigned char id, const unsigned char *data, int len)
{
    return 1;
}

void GpsConfigurator::print(const char *msg)
{
}

void GpsConfigurator::listDone()
{
    m_count = 0;
}

int GpsConfigurator::setBaudrate(short baud, int ctx)
{
    m_config = getUbxConfig(baud);
    getUbxConfigInfo(m_config, &m_info);
    if (m_config == 0)
        return -1;
    m_lastTime = 0;
    configure(1, ctx);
    return baud;
}

void GpsConfigurator::setMode(int mode, int ctx)
{
    m_config = (const char *)mode;
    getUbxConfigInfo(m_config, &m_info);
    if (m_config != 0) {
        m_lastTime = 0;
        configure(1, ctx);
    }
}

void GpsConfigurator::configure(int full, int ctx)
{
    if (m_config == 0)
        return;
    if (!full && m_lastTime != 0 && (unsigned int)(getTime() - m_lastTime) <= 999)
        return;
    configStart();
    m_lastTime = getTime();
    Util::Tokenizer t;
    t.init(m_config, 0, 0);
    t.setDelimiters("\r\n");
    while (t.m_cur != 0 && !t.isEnd()) {
        char line[500];
        UbxGps *m = m_creator.createFromString(t.getToken(line, 500), (const char *)ctx);
        if (m == 0)
            continue;
        if (!filter(m->getClass(), m->getId(), m->getData(), m->getLength()))
            continue;
        sendUbx(m->getClass(), m->getId(), m->getData(), m->getLength());
    }
    configReady();
}

void GpsConfigurator::configStart()
{
}

int GpsConfigurator::filter(unsigned char cls, unsigned char id, const unsigned char *data, short len)
{
    if (cls == 6 || (cls == 9 && id == 1))
        return 1;
    return 0;
}

void GpsConfigurator::configReady()
{
}

void GpsConfigurator::setTxFunction(int (*tx)(const char *, int))
{
    s_tx = tx;
}

void GpsConfigurator::setRxFunction(int (*rx)(const char *, int))
{
    s_rx = rx;
}

void GpsConfigurator::tx()
{
    if (s_tx != 0)
        ((void (*)())s_tx)();
}

void GpsConfigurator::rx()
{
    if (s_rx != 0)
        ((void (*)())s_rx)();
}

void GpsConfigurator::sendUbx(unsigned char cls, unsigned char id, const void *data, short len)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, (const unsigned char *)data, len);
    if (s_tx != 0)
        s_tx(buf, n);
}

}
