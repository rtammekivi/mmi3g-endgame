#include <stdio.h>
#include <string.h>
#include "navlibs.h"

namespace Sensors {

const char *UbxAckAck::getName()
{
    return "ACK-ACK";
}

const char *UbxAckNak::getName()
{
    return "ACK-NAK";
}

const char *UbxUpdUpload::getName()
{
    return "UPD-UPLOAD";
}

const char *UbxCfgNAV::getName()
{
    return "CFG-NAV";
}

const char *UbxCfgNAV5::getName()
{
    return "CFG-NAV5";
}

const char *UbxCfgNAVX5::getName()
{
    return "CFG-NAVX5";
}

const char *UbxCfgNAV2::getName()
{
    return "CFG-NAV2";
}

const char *UbxCfgSBAS::getName()
{
    return "CFG-SBAS";
}

const char *UbxCfgINF::getName()
{
    return "CFG-INF";
}

const char *UbxCfgMSG::getName()
{
    return "CFG-MSG";
}

const char *UbxCfgANT::getName()
{
    return "CFG-ANT";
}

const char *UbxCfgDAT::getName()
{
    return "CFG-DAT";
}

const char *UbxCfgFXN::getName()
{
    return "CFG-FXN";
}

const char *UbxCfgNMEA::getName()
{
    return "CFG-NMEA";
}

const char *UbxCfgPRT::getName()
{
    return "CFG-PRT";
}

const char *UbxCfgRATE::getName()
{
    return "CFG-RATE";
}

const char *UbxCfgRXMOSC::getName()
{
    return "CFG-RXMOSC";
}

const char *UbxCfgRXM::getName()
{
    return "CFG-RXM";
}

const char *UbxCfgRST::getName()
{
    return "CFG-RST";
}

const char *UbxCfgTP::getName()
{
    return "CFG-TP";
}

const char *UbxCfgTM::getName()
{
    return "CFG-TM";
}

const char *UbxMonVER::getName()
{
    return "MON-VER";
}

const char *UbxNavPOSLLH::getName()
{
    return "NAV-POSLLH";
}

const char *UbxNavDOP::getName()
{
    return "NAV-DOP";
}

const char *UbxNavSOL::getName()
{
    return "NAV-SOL";
}

const char *UbxNavTIMEUTC::getName()
{
    return "NAV-TIMEUTC";
}

const char *UbxNavVELNED::getName()
{
    return "NAV-VELNED";
}

const char *UbxNavSVINFO::getName()
{
    return "NAV-SVINFO";
}

const char *UbxMonHW::getName()
{
    return "MON-HW";
}

int UbxCreator::lookup(const char *config, const char *name, const char *type, unsigned char *out, unsigned int size)
{
    Util::Tokenizer lines;
    char buf[100];
    Util::Tokenizer line;

#line 231 "H:/perforce/flexgps/qnx/hb/Vdev/vdev-flexgps/release/vdev-flexgps-mmi3g/libsensors/../import/Lib/NavLibs/Sensors/private/GpsUblox.cpp"
    NAVLIBS_ASSERT(size >= 4);
    if (config != 0 && name != 0 && type != 0 && out != 0) {
        lines.init(config, 0, 0);
        lines.setDelimiters("\r\n");
        while (lines.m_cur != 0 && !lines.isEnd()) {
            line.init(lines.getToken(buf, 100), 0, 0);
            if (line.find(name)) {
                unsigned int v = line.getInt();
                if (strcmp("%U1", type) == 0) {
                    out[0] = v;
                    return 1;
                }
                if (strcmp("%U4", type) == 0) {
                    out[0] = v;
                    out[1] = v >> 8;
                    out[2] = v >> 16;
                    out[3] = v >> 24;
                    return 4;
                }
#line 262
                NAVLIBS_ASSERT(0);
            }
        }
    }
    return 0;
}

static unsigned char s_ubxBuf[200];

UbxGps *UbxCreator::createFromString(const char *line, const char *config)
{
    Util::Tokenizer t;
    char name[100];
    char type[50];

    if (line == 0)
        return 0;
    if (*line == '#')
        return 0;
    t.init(line, 0, 0);
    t.skip();
    t.skip();
    int n = 0;
    int cls = t.getHex();
    int id = t.getHex();
    int lo = t.getHex();
    int len = t.getHex() * 256 + lo;
    t.setDelimiters(" :\t\r\n");
    while (t.m_cur != 0 && !t.isEnd() && n < 200) {
        if (t.peek() == '$') {
            t.skipChar();
            char *nm = t.getToken(name, 100);
            char *ty = t.getToken(type, 50);
            int k = lookup(config, nm, ty, s_ubxBuf + n, 200 - n);
            if (k == 0)
                k = lookup(getDefaultConfig(), nm, ty, s_ubxBuf + n, 200 - n);
            n += k;
        } else {
            *(s_ubxBuf + n) = t.getHex();
            n++;
        }
    }
    if (len != n)
        return 0;
    UbxGps *ubxcmd = create(cls, id, s_ubxBuf, n);
#line 343
    NAVLIBS_ASSERT(0 != ubxcmd);
    return ubxcmd;
}

UbxGps *UbxCreator::create(int cls, int id, const unsigned char *data, int len)
{
    switch (cls) {
    case 1:
        switch (id) {
        case 2:
            return new (m_buf) UbxNavPOSLLH(data, len);
        case 4:
            return new (m_buf) UbxNavDOP(data, len);
        case 6:
            return new (m_buf) UbxNavSOL(data, len);
        case 18:
            return new (m_buf) UbxNavVELNED(data, len);
        case 33:
            return new (m_buf) UbxNavTIMEUTC(data, len);
        case 48:
            return new (m_buf) UbxNavSVINFO(data, len);
        default:
            return 0;
        }
    case 5:
        switch (id) {
        case 0:
            return new (m_buf) UbxAckNak(data, len);
        case 1:
            return new (m_buf) UbxAckAck(data, len);
        default:
            return 0;
        }
    case 6:
        switch (id) {
        case 26:
            return new (m_buf) UbxCfgNAV2(data, len);
        case 19:
            return new (m_buf) UbxCfgANT(data, len);
        case 22:
            return new (m_buf) UbxCfgSBAS(data, len);
        case 23:
            return new (m_buf) UbxCfgNMEA(data, len);
        case 36:
            return new (m_buf) UbxCfgNAV5(data, len);
        case 35:
            return new (m_buf) UbxCfgNAVX5(data, len);
        case 14:
            return new (m_buf) UbxCfgFXN(data, len);
        case 7:
            return new (m_buf) UbxCfgTP(data, len);
        case 8:
            return new (m_buf) UbxCfgRATE(data, len);
        case 13:
            return new (m_buf) UbxCfgRXMOSC(data, len);
        case 16:
            return new (m_buf) UbxCfgTM(data, len);
        case 17:
            return new (m_buf) UbxCfgRXM(data, len);
        case 3:
            return new (m_buf) UbxCfgNAV(data, len);
        case 0:
            return new (m_buf) UbxCfgPRT(data, len);
        case 1:
            return new (m_buf) UbxCfgMSG(data, len);
        case 2:
            return new (m_buf) UbxCfgINF(data, len);
        case 4:
            return new (m_buf) UbxCfgRST(data, len);
        case 6:
            return new (m_buf) UbxCfgDAT(data, len);
        default:
            return 0;
        }
    case 9:
        if (id == 1)
            return new (m_buf) UbxUpdUpload(data, len);
        return 0;
    case 10:
        if (id == 4)
            return new (m_buf) UbxMonVER(data, len);
        return 0;
    }
    return 0;
}

char *UbxGps::toString(char *buf, int size, int verbose)
{
    if (buf == 0)
        return 0;
    *buf = 0;
    if ((int)strlen(getName()) >= size)
        return buf;
    int n = sprintf(buf, "%s", getName());
    if (verbose) {
        if (size - n < 20)
            return buf;
        int lo = m_len % 256;
        int hi = m_len / 256;
        n += sprintf(buf + n, " - %02X %02X %02X %02X", getClass(), getId(), lo, hi);
        for (int i = 0; i < m_len; i++) {
            if (size - n < 5)
                return buf;
            n += sprintf(buf + n, " %02X", m_data[i]);
        }
    }
    return buf;
}

}
