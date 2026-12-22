/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 atoi=0x0804c9d8 */
#include "CMediaLauncher.h"

extern "C" int atoi(const char *text);

void hbWarning(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char s_file[] __asm__("s_0971cd88");
extern const char s_unknownMessage[] __asm__("s_0971cd9c");
extern const char s_separator[] __asm__("d_0971cdb4");
extern const char s_unknownSlot[] __asm__("s_0971cdb8");
extern const char s_unknownType[] __asm__("s_0971cdd0");
extern const char s_noMountPath[] __asm__("s_0971cdec");
extern const char s_bus[] __asm__("d_0971ce04");
extern const char s_noBus[] __asm__("s_0971ce08");
extern const char s_device[] __asm__("d_0971ce24");
extern const char s_noDevice[] __asm__("s_0971ce28");
extern const char s_empty[] __asm__("d_0971ce44");
extern const char s_noNetwork[] __asm__("s_0971ce48");
extern const char s_ignored[] __asm__("s_0971ce68");
extern const char s_noErrorCode[] __asm__("s_0971ce70");
extern const char s_invalidIgnored[] __asm__("s_0971ce88");
extern const char s_slot[] __asm__("s_0971cea8");
extern const char s_noSlot[] __asm__("s_0971ceb0");

static inline int isIgnored(int event)
{
    return event == 3 || event == 4;
}

static inline void skipField(CHBString &text)
{
    CHBStringIterator it = text.find(CHBString(s_separator));
    text = text.mid(it + 1);
}

static inline int takeEvent(CHBString &text)
{
    int event = 0;
    bool ignored = text.charAt(12) == 'I';
    if (text.charAt(0) == 'A')
        event = ignored ? 3 : 1;
    else if (text.charAt(0) == 'R')
        event = ignored ? 4 : 2;
    else if (text.charAt(0) == 'D')
        event = 5;
    else
        hbWarning(0x108, s_file, s_unknownMessage);
    if (event != 0)
        skipField(text);
    return event;
}

static inline int takeSlot(CHBString &text)
{
    int slot = 0;
    if (text.charAt(0) == 'U')
        slot = 1;
    else if (text.charAt(0) == 'S')
        slot = 2;
    else if (text.charAt(0) == 'P')
        slot = 3;
    else if (text.charAt(0) == 'A')
        slot = 4;
    else
        hbWarning(0x130, s_file, s_unknownSlot);
    if (slot != 0)
        skipField(text);
    return slot;
}

static inline int takeType(CHBString &text)
{
    int type = 0;
    if (text.charAt(0) == 'M' && text.charAt(1) == 'S')
        type = 1;
    else if (text.charAt(0) == 'E' && text.charAt(1) == 'T')
        type = 2;
    else if (text.charAt(0) == 'S' && text.charAt(1) == 'E')
        type = 3;
    else if (text.charAt(0) == 'H' && text.charAt(1) == 'U')
        type = 4;
    else if (text.charAt(0) == 'M' && text.charAt(1) == 'T')
        type = 5;
    else if (text.charAt(0) == 'P' && text.charAt(1) == 'F')
        type = 6;
    else if (text.charAt(0) == 'X' && text.charAt(1) == 'X')
        type = 7;
    else if (text.charAt(0) == 'D' && text.charAt(1) == 'E')
        type = 8;
    else
        hbWarning(0x168, s_file, s_unknownType);
    if (type != 0)
        skipField(text);
    return type;
}

static inline CHBString takePath(CHBString &text, int line, const char *warning)
{
    CHBString path;
    CHBStringIterator it = text.find(CHBString(s_separator));
    if (it != text.end())
        path = text.left(it);
    else
        path = text;
    if (path.isEmpty())
        hbWarning(line, s_file, warning);
    text = text.mid(it + 1);
    return path;
}

static inline unsigned char takeNumber(CHBString &text, const char *name, int line, const char *warning)
{
    unsigned char number = 0;
    CHBStringIterator it = text.find(CHBString(name));
    if (it != text.end()) {
        text = text.mid(it + 3);
        number = text.charAt(0) - '0';
        it = text.find(CHBString(s_separator));
        text = text.mid(it + 1);
    } else {
        hbWarning(line, s_file, warning);
    }
    return number;
}

static inline unsigned char takeSlotNumber(CHBString &text)
{
    unsigned char number = 0;
    CHBStringIterator it = text.find(CHBString(s_slot));
    if (it != text.end()) {
        text = text.mid(it + 5);
        number = text.charAt(0) - '0';
    } else {
        hbWarning(0x206, s_file, s_noSlot);
    }
    return number;
}

static inline int takeError(CHBString &text, int &reason, int &code)
{
    int taken = 0;
    CHBStringIterator it = text.find(CHBString(s_ignored));
    if (it != text.end()) {
        text = text.mid(it + 4);
        reason = text.charAt(0) - '0';
        it = text.find(CHBString(s_separator));
        text = text.mid(it + 1);
        if (reason == 6) {
            it = text.find(CHBString(s_separator));
            CHBString number = text.left(it + 1);
            if (!number.isEmpty()) {
                code = atoi(number.c_str());
                it = text.find(CHBString(s_separator));
                text = text.mid(it + 1);
                taken = 1;
            } else {
                hbWarning(0x1b5, s_file, s_noErrorCode);
                reason = 0;
                code = 0;
            }
        } else {
            code = 0;
            taken = 1;
        }
    } else {
        hbWarning(0x1ca, s_file, s_invalidIgnored);
        reason = 0;
        code = 0;
    }
    return taken;
}

int CMediaLauncherWorker::splitLine(const CHBString &line, int &event, int &slot, int &type, CHBString &device, CHBString &path, int &reason, int &code, unsigned char &slotNumber, unsigned char &upstreamPort, unsigned char &upstreamDevice, unsigned char &number, unsigned char &bus)
{
    int result;
    CHBString text(line);
    event = takeEvent(text);
    if (event != 0) {
        if (event != 5) {
            slot = takeSlot(text);
            if (slot != 0) {
                type = takeType(text);
                if (type != 0) {
                    if (!isIgnored(event)) {
                        if (type != 2) {
                            if (type != 4) {
                                device = takePath(text, 0x188, s_noMountPath);
                                if (device.length() != 0) {
                                    reason = 0;
                                    code = 0;
                                    slotNumber = 0;
                                    upstreamPort = 0;
                                    upstreamDevice = 0;
                                    number = 0;
                                    bus = 0;
                                    result = 1;
                                } else {
                                    result = 0;
                                }
                            } else {
                                bus = takeNumber(text, s_bus, 0x222, s_noBus);
                                number = takeNumber(text, s_device, 0x23e, s_noDevice);
                                device = CHBString(s_empty);
                                reason = 0;
                                code = 0;
                                slotNumber = 0;
                                upstreamPort = 0;
                                upstreamDevice = 0;
                                result = 1;
                            }
                        } else {
                            path = takePath(text, 0x1eb, s_noNetwork);
                            if (path.length() != 0) {
                                device = CHBString(s_empty);
                                reason = 0;
                                code = 0;
                                slotNumber = 0;
                                upstreamPort = 0;
                                upstreamDevice = 0;
                                number = 0;
                                bus = 0;
                                result = 1;
                            } else {
                                result = 0;
                            }
                        }
                    } else {
                        device = CHBString(s_empty);
                        path = CHBString(s_empty);
                        upstreamPort = 0;
                        upstreamDevice = 0;
                        number = 0;
                        bus = 0;
                        result = takeError(text, reason, code);
                        if (slot == 2)
                            slotNumber = takeSlotNumber(text);
                        else
                            slotNumber = 0;
                    }
                } else {
                    result = 0;
                }
            } else {
                result = 0;
            }
        } else {
            slot = 0;
            type = 0;
            device = CHBString(s_empty);
            reason = 0;
            code = 0;
            slotNumber = 0;
            upstreamPort = 0;
            upstreamDevice = 0;
            number = 0;
            bus = 0;
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}
