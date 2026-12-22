/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const char textYes[] __asm__("s_096b8ed4");
extern const char textNo[] __asm__("s_096b8ed8");
extern const char formatCode[] __asm__("s_096b8edc");
extern const char formatType[] __asm__("s_096b8eec");

struct SDtcName {
    int m_id;
    char m_text[4];
};

extern const SDtcName *const dtcNames[] __asm__("d_096b91c0");

void CDTCPresCtrl::formatDtc(const unsigned char *record, CPersistenceData &data)
{
    record++;
    CHBString yes(textYes);
    CHBString no(textNo);
    char buffer[30];
    unsigned char idHigh = *record++;
    unsigned char idLow = *record++;
    unsigned short id = (idHigh << 8) + idLow;
    data.appendNumber(id);
    CHBString code;
    code.format(buffer, 30, formatCode, *record++, *record++, *record++);
    data.appendString(code);
    CHBString type;
    type.format(buffer, 30, formatType, *record);
    data.appendString(type);
    const unsigned char *flags = record++;
    if ((*flags >> 4) & 1)
        data.appendString(yes);
    else
        data.appendString(no);
    if ((*flags >> 5) & 1)
        data.appendString(yes);
    else
        data.appendString(no);
    if ((*flags >> 6) & 1)
        data.appendString(yes);
    else
        data.appendString(no);
    if (*flags & 0x80)
        data.appendString(yes);
    else
        data.appendString(no);
    if (id <= 278)
        data.appendText(dtcNames[id]->m_text);
    else
        data.appendString(no);
}
