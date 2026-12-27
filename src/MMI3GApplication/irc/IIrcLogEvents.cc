/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 memcpy=0x08049910 memset=0x0804b7cc */
#include "IrcLogEntry.h"

extern "C" char *strncpy(char *dst, const char *src, unsigned n);
extern "C" unsigned strlen(const char *s);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" void *memset(void *dst, int c, unsigned n);

void logMileage(int kilometers, int time, int flags) __asm__("FUN_090279a0");
void logOperatingTime(int minutes, int time, int flags) __asm__("FUN_090279dc");
void logErrorMemory(int block, unsigned char instance, unsigned char channel, int source,
                    unsigned long long channels, int time, int flags) __asm__("FUN_09027a18");
void logConnection(int zone, int channel, bool isConnected, int time, int flags) __asm__("FUN_09027a74");
void logState(int component, int state, int value, int time, int flags) __asm__("FUN_09027ab0");
void logSystemTime(int year, int month, int day, int hour, int minute, int second, const char *ident,
                   const char *serial, int time, int flags) __asm__("FUN_09027aec");
void logDestination(const char *text, int time, int flags) __asm__("FUN_09027bd4");
void logMessage(const char *module, char id, const char *text, int time, int flags) __asm__("FUN_09027c40");
void logTelHfpActivation(const char *address, const char *imei, const char *manufacturer, const char *model,
                         const char *revision, const char *provider, int time, int flags) __asm__("FUN_09027e34");
void logTelHfpCallDrop(const char *provider, const char *cause, const char *text, int time, int flags)
    __asm__("FUN_09027d74");
void logTelCallIncoming(int time, int flags) __asm__("FUN_09027f24");
void logTelCallStart(int time, int flags) __asm__("FUN_09027f5c");
void logTelCallEnd(int seconds, int time, int flags) __asm__("FUN_09027f94");
void logTelDrop(const char *reason, const char *provider, const char *text, int time, int flags)
    __asm__("FUN_09027ff0");
void reportError(unsigned char code, const char *text, int time, int flags) __asm__("FUN_090281c8");
void logSmsError(const char *provider, const char *cause, const char *text, int time, int flags)
    __asm__("FUN_090284e4");
void logValue(int value, int time, int flags) __asm__("FUN_090284ac");
void logNamedState(char state, const char *name, int time, int flags) __asm__("FUN_090285b4");
void logIdList(int kind, const short *ids, int count, int time, int flags) __asm__("FUN_09028664");
void logEnvironment(int kind, int value, int time, int flags) __asm__("FUN_09028788");
void setPowerDownDelayActive(int active, int time, int flags) __asm__("FUN_090287bc");
void logPosition(int a, int b, int c, int d, int e, int time, int flags) __asm__("FUN_09028aa4");
void logSpeech(int kind, int code, const char *format, const char *name, int time, int flags) __asm__("FUN_09028aec");
void logTextPair(const IrcString &first, const IrcString &second, int time, int flags) __asm__("FUN_09028bec");
void logTransfer(int a, int b, int c, int d, char state, const IrcString &name, int time, int flags)
    __asm__("FUN_09028c98");
void logTransferEnd(int a, int b, char state, int time, int flags) __asm__("FUN_09028d78");

enum {
    IRC_ERROR_REPORT = 0x413,
    IRC_SYSTEM_TIME = 0x200,
    IRC_SYSTEM_VALUE = 0x404,
    IRC_ERROR_MEMORY = 0x406,
    IRC_STATE = 0x407,
    IRC_DESTINATION = 0x408,
    IRC_MESSAGE = 0x409,
    IRC_TELEPHONE_CALL = 0x410,
    IRC_TELEPHONE_DROP = 0x411,
    IRC_TELEPHONE_EVENT = 0x412,
    IRC_TRANSFER = 0x418,
    IRC_ENVIRONMENT = 0x41a,
    IRC_SPEECH = 0x41c,
    IRC_POWER_DOWN_DELAY = 0x420,
    IRC_VALUE = 0x421,
    IRC_SMS_ERROR = 0x422,
    IRC_NAMED_STATE = 0x423,
    IRC_ID_LIST = 0x425,
    IRC_POSITION = 0x426,
    IRC_TELEPHONE_HFP = 0x427,
};

void logMileage(int kilometers, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_SYSTEM_VALUE;
    entry.data[0] = 11;
    entry.values[1] = kilometers;
    ircWriteEntry(&entry, 8, time, flags);
}

void logOperatingTime(int minutes, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_SYSTEM_VALUE;
    entry.data[0] = 12;
    entry.values[1] = minutes;
    ircWriteEntry(&entry, 8, time, flags);
}

void logErrorMemory(int block, unsigned char instance, unsigned char channel, int source,
                    unsigned long long channels, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_ERROR_MEMORY;
    entry.values[0] = (block << 24) | (instance << 16) | (channel << 8) | source;
    memcpy(&entry.values[1], &channels, 8);
    ircWriteEntry(&entry, 12, time, flags);
}

void logState(int component, int state, int value, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_STATE;
    entry.values[0] = component;
    entry.values[1] = state;
    entry.values[2] = value;
    ircWriteEntry(&entry, 12, time, flags);
}

void logSystemTime(int year, int month, int day, int hour, int minute, int second, const char *ident,
                   const char *serial, int time, int flags)
{
    IrcLogEntry entry;
    char *dst;
    entry.id = IRC_SYSTEM_TIME;
    entry.values[0] = year;
    entry.values[1] = month;
    entry.values[2] = day;
    entry.values[3] = hour;
    entry.values[4] = minute;
    entry.values[5] = second;
    memset(&entry.data[24], '0', 14);
    if (serial)
        memcpy(&entry.data[24], serial, 14);
    dst = &entry.data[38];
    if (ident) {
        strncpy(dst, ident, 6);
        entry.data[43] = 0;
    } else {
        *dst = 0;
    }
    ircWriteEntry(&entry, strlen(dst) + 38, time, flags);
}

void logDestination(const char *text, int time, int flags)
{
    IrcLogEntry entry;
    if (text) {
        entry.id = IRC_DESTINATION;
        strncpy(entry.data, text, 31);
        entry.data[30] = 0;
        ircWriteEntry(&entry, strlen(entry.data), time, flags);
    }
}

void logMessage(const char *module, char id, const char *text, int time, int flags)
{
    IrcLogEntry entry;
    int n = 3;
    int length;
    entry.id = IRC_MESSAGE;
    entry.data[0] = id;
    if (strlen(module) <= 2)
        n = strlen(module);
    strncpy(&entry.data[1], module, n);
    length = n + 1;
    entry.data[length++] = 0;
    n = strlen(text) > 58 ? 59 : strlen(text);
    strncpy(&entry.data[length], text, n);
    length += n;
    entry.data[length] = 0;
    ircWriteEntry(&entry, length + 1, time, flags);
}

void logTelHfpActivation(const char *address, const char *imei, const char *manufacturer, const char *model,
                         const char *revision, const char *provider, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TELEPHONE_HFP;
    entry.data[0] = 1;
    strncpy(&entry.data[1], ircTextOrEmpty(address), 18);
    entry.data[18] = 0;
    strncpy(&entry.data[19], ircTextOrEmpty(imei), 16);
    entry.data[34] = 0;
    strncpy(&entry.data[35], ircTextOrEmpty(manufacturer), 16);
    entry.data[50] = 0;
    strncpy(&entry.data[51], ircTextOrEmpty(model), 16);
    entry.data[66] = 0;
    strncpy(&entry.data[67], ircTextOrEmpty(revision), 32);
    entry.data[98] = 0;
    strncpy(&entry.data[99], ircTextOrEmpty(provider), 16);
    entry.data[114] = 0;
    ircWriteEntry(&entry, 115, time, flags);
}

void logTelHfpCallDrop(const char *provider, const char *cause, const char *text, int time, int flags)
{
    IrcLogEntry entry;
    int length = 0;
    entry.id = IRC_TELEPHONE_HFP;
    entry.data[length] = 0;
    strncpy(&entry.data[1], ircTextOrEmpty(provider), 16);
    entry.data[16] = 0;
    strncpy(&entry.data[17], ircTextOrEmpty(cause), 8);
    entry.data[24] = 0;
    strncpy(&entry.data[25], ircTextOrEmpty(text), 30);
    entry.data[54] = 0;
    ircWriteEntry(&entry, 55, time, flags);
    entry.id = IRC_TELEPHONE_EVENT;
    entry.data[0] = 4;
    ircWriteEntry(&entry, 1, time, flags);
}

void logTelCallIncoming(int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TELEPHONE_CALL;
    entry.data[0] = 0;
    ircWriteEntry(&entry, 1, time, flags);
}

void logTelCallStart(int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TELEPHONE_CALL;
    entry.data[0] = 1;
    ircWriteEntry(&entry, 1, time, flags);
}

void logTelCallEnd(int seconds, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TELEPHONE_CALL;
    entry.data[0] = 2;
    memcpy(&entry.data[1], &seconds, 4);
    ircWriteEntry(&entry, 5, time, flags);
}

void logTelDrop(const char *reason, const char *provider, const char *text, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TELEPHONE_DROP;
    strncpy(entry.data, reason ? reason : ircDeviceData + 3, 11);
    entry.data[10] = 0;
    int length = strlen(entry.data) + 1;
    strncpy(&entry.data[length], provider ? provider : ircDeviceData + 3, 90);
    entry.data[length + 89] = 0;
    length += strlen(&entry.data[length]) + 1;
    strncpy(&entry.data[length], text ? text : ircDeviceData + 3, 29);
    entry.data[length + 28] = 0;
    length += strlen(&entry.data[length]) + 1;
    ircWriteEntry(&entry, length, time, flags);
}

void reportError(unsigned char code, const char *text, int time, int flags)
{
    IrcLogEntry entry;
    int size = 1;
    entry.id = IRC_ERROR_REPORT;
    entry.data[0] = code;
    switch (code) {
    case 0:
    case 2:
    case 3:
        size = 18;
        break;
    case 1:
        size = 36;
        break;
    }
    char *dst = &entry.data[1];
    strncpy(dst, ircTextOrEmpty(text), size);
    entry.data[size] = 0;
    ircWriteEntry(&entry, strlen(dst) + 2, time, flags);
}

void logValue(int value, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_VALUE;
    entry.values[0] = value;
    ircWriteEntry(&entry, 4, time, flags);
}

void logSmsError(const char *provider, const char *cause, const char *text, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_SMS_ERROR;
    int length = 0;
    char *p = entry.data;
    strncpy(p, provider ? provider : ircDeviceData + 3, 256);
    p[256] = 0;
    length = strlen(p);
    length++;
    p += length;
    strncpy(p, cause ? cause : ircDeviceData + 3, 90);
    char *end = p + 90;
    *end = 0;
    length += strlen(p);
    length++;
    p = entry.data;
    p += length;
    strncpy(p, text ? text : ircDeviceData + 3, 29);
    char *last = p + 29;
    *last = 0;
    length += strlen(p);
    ircWriteEntry(&entry, length + 1, time, flags);
}

void logNamedState(char state, const char *name, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_NAMED_STATE;
    entry.data[0] = state;
    char *dst = &entry.data[1];
    strncpy(dst, ircTextOrEmpty(name), 48);
    entry.data[49] = 0;
    ircWriteEntry(&entry, strlen(dst) + 2, time, flags);
}

void logIdList(int kind, const short *ids, int count, int time, int flags)
{
    IrcLogEntry entry;
    int length = 12;
    entry.id = IRC_ID_LIST;
    entry.values[0] = 1;
    entry.values[1] = kind;
    entry.values[2] = count;
    if (ids) {
        if (count > 40)
            count = 40;
        memcpy(&entry.values[3], ids, count * 2);
        length = count * 2 + 12;
    }
    ircWriteEntry(&entry, length, time, flags);
}

void logEnvironment(int kind, int value, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_ENVIRONMENT;
    entry.values[0] = kind;
    entry.values[1] = value;
    ircWriteEntry(&entry, 8, time, flags);
}

void setPowerDownDelayActive(int active, int time, int flags)
{
    IrcLogEntry entry;
    unsigned value;
    entry.id = IRC_POWER_DOWN_DELAY;
    if (active)
        value = 1;
    else
        value = 0;
    entry.values[0] = value;
    ircWriteEntry(&entry, 4, time, flags);
}

void logPosition(int a, int b, int c, int d, int e, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_POSITION;
    entry.values[0] = 0;
    entry.values[1] = a;
    entry.values[2] = b;
    entry.values[3] = c;
    entry.values[4] = d;
    entry.values[5] = e;
    ircWriteEntry(&entry, 24, time, flags);
}

void logSpeech(int kind, int code, const char *format, const char *name, int time, int flags)
{
    IrcLogEntry entry;
    int length = 8;
    entry.id = IRC_SPEECH;
    entry.values[0] = kind;
    entry.values[1] = code;
    int n = strlen(format) > 63 ? 64 : strlen(format);
    strncpy(&entry.data[length], format, n);
    memset(&entry.data[length + n], 0, 1);
    length += n + 1;
    n = strlen(name) > 63 ? 64 : strlen(name);
    strncpy(&entry.data[length], name, n);
    length += n;
    memset(&entry.data[length], 0, 1);
    ircWriteEntry(&entry, length + 1, time, flags);
}

void logTextPair(const IrcString &first, const IrcString &second, int time, int flags)
{
    IrcLogEntry entry;
    int n;
    int length;
    entry.id = IRC_TRANSFER;
    entry.data[0] = 1;
    strncpy(&entry.data[1], first.m_rep->m_text, 64);
    n = first.m_rep->m_length + 1;
    if (n > 64) {
        entry.data[64] = 0;
        length = 65;
    } else {
        length = n + 1;
    }
    strncpy(&entry.data[length], second.m_rep->m_text, 64);
    n = second.m_rep->m_length + 1;
    if (n > 64) {
        length += 64;
        entry.data[length - 1] = 0;
    } else {
        length += n;
    }
    ircWriteEntry(&entry, length, time, flags);
}

void logTransfer(int a, int b, int c, int d, char state, const IrcString &name, int time, int flags)
{
    IrcLogEntry entry;
    int n;
    int length;
    entry.id = IRC_TRANSFER;
    entry.data[0] = 4;
    memcpy(&entry.data[1], &a, 4);
    memcpy(&entry.data[5], &b, 4);
    memcpy(&entry.data[9], &c, 4);
    memcpy(&entry.data[13], &d, 4);
    memcpy(&entry.data[17], &state, 1);
    strncpy(&entry.data[18], name.m_rep->m_text, 64);
    length = name.m_rep->m_length + 1;
    if (length > 64) {
        entry.data[81] = 0;
        length = 82;
    } else {
        length += 18;
    }
    ircWriteEntry(&entry, length, time, flags);
}

void logTransferEnd(int a, int b, char state, int time, int flags)
{
    IrcLogEntry entry;
    entry.id = IRC_TRANSFER;
    entry.data[0] = 5;
    memcpy(&entry.data[1], &a, 4);
    memcpy(&entry.data[5], &b, 4);
    entry.data[9] = state;
    ircWriteEntry(&entry, 10, time, flags);
}

void logConnection(int zone, int channel, bool isConnected, int time, int flags)
{
    logErrorMemory(isConnected ? 18 : 19, zone, 0, 0, channel, time, flags);
}
