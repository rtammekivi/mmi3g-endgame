/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps */
#pragma interface
#include "CTmcCountrySelection.h"
#include "CTmcSiriusDriver.h"
#include "tmcTrace.h"

extern const char textOtherStream[] __asm__("s_0943040c");
extern const char textLength[] __asm__("s_0943043c");
extern const char textSync[] __asm__("s_0943046c");
extern const char textOtherContent[] __asm__("s_09430484");
extern const char textMixed[] __asm__("s_094304b8");
extern const char textCountry[] __asm__("s_094304f8");
extern const char textSpeedFlowStream[] __asm__("s_09430514");
extern const char textIncidentStream[] __asm__("s_09430548");
extern const char textNoChannel[] __asm__("s_09430578");
extern const char textNotStored[] __asm__("s_094305a8");

int tmcChannel(int kind, int country, int stream, int table, int first, int second) __asm__("FUN_08252e44");
int tmcTime() __asm__("FUN_08261dd4");
int tmcReceiveData(const char *data, int count, int time, int channel) __asm__("FUN_0825530c");

static inline int hasBoth(bool a, bool b)
{
    return a & b;
}

int CTmcSiriusDriver::decode(unsigned psi, const char *data, unsigned size)
{
    const unsigned char *stream = (const unsigned char *)data;
    if (!data)
        return -1;
    if (size <= 14)
        return -2;
    if (*data != '~')
        return -3;
    unsigned byte = stream[1];
    int hasSize = (byte >> 6) & 1;
    int flag = (byte >> 5) & 1;
    unsigned id = (byte & 15) << 6;
    byte = stream[2];
    id |= byte >> 2;
    if (hasBoth(id != psi, psi != 0)) {
        navTrace(&tmcInfo, textOtherStream, psi, id);
        return -4;
    }
    unsigned coded = (byte & 3) << 8 | stream[3];
    unsigned length;
    if (hasSize) {
        length = coded;
        if (!coded)
            length = 1024;
    } else {
        length = 128;
        if (!flag)
            length = 1024;
    }
    if (length + 5 != size) {
        navTrace(&tmcInfo, textLength);
        return -5;
    }
    const char *market = data + 4;
    if (*market != -127) {
        navTrace(&tmcInfo, textSync);
        return -6;
    }
    byte = stream[5];
    bool isAudio = (byte >> 3) & 1;
    bool isOther = (byte >> 2) & 1;
    flag = (byte >> 1) & 1;
    bool isIncident = byte & 1;
    if (isAudio || isOther) {
        if (flag || isIncident) {
            navTrace(&tmcInfo, textOtherContent);
            return -7;
        }
        return 0;
    }
    if (flag == isIncident) {
        navTrace(&tmcInfo, textMixed);
        return -8;
    }
    market += 3;
    unsigned word = (unsigned char)*market++ << 8;
    word += (unsigned char)*market;
    word >>= 6;
    unsigned table = (unsigned char)word;
    int country = m_tables->country(table);
    if (!country) {
        navTrace(&tmcInfo, textCountry);
        return -13;
    }
    int type;
    if (flag) {
        type = 55;
        if (table + 224 != id) {
            navTrace(&tmcInfo, textSpeedFlowStream);
            return -10;
        }
    } else {
        type = 56;
        if (table + 192 != id) {
            navTrace(&tmcInfo, textIncidentStream);
            return -11;
        }
    }
    int channel = tmcChannel(64, country, type, table, 0, 0);
    if (channel <= 0) {
        navTrace(&tmcInfo, textNoChannel, channel);
        return -12;
    }
    int result = tmcReceiveData(data + 9, length / 5 - 1, tmcTime(), channel);
    if (result < 0) {
        navTrace(&tmcInfo, textNotStored, result);
        result -= 20;
    }
    return result;
}
