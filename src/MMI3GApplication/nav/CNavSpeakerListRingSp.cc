/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN11CNavSpeakerC1EihhtRK9CHBString=0x08e33208 _ZN11CNavSpeakerD1Ev=0x08e33248 */
#include "CSNCNavSpeechOutputImpl.h"

extern const CHBTraceInfo traceReadNavCoreMessage __asm__("d_09a769a0");
extern const char speakerListFile[] __asm__("s_0941586c");
extern const char textReadNavCoreMessage[] __asm__("s_09415888");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { MAX_SPEAKERS = 512 };

int CNavSpeakerListRingSp::readNavCoreMessage(const SNavSpeakerList *list)
{
    CHBTrace trace(&traceReadNavCoreMessage);
    unsigned count = list->m_count;
    if (count > MAX_SPEAKERS) {
        if ((int)count < 0)
            hbAssertFailed(72, speakerListFile);
        if (list->m_count > MAX_SPEAKERS)
            hbAssertFailed(73, speakerListFile);
    } else if (count) {
        CHBString name;
        trace.info(textReadNavCoreMessage, count);
        unsigned char language = 0;
        unsigned char region = 0;
        unsigned short variant = 0;
        int id = 0;
        const SNavSpeakerEntry *entry = list->first();
        int i = 0;
        while (i < (int)count) {
            unsigned code = entry->m_language;
            variant = code;
            code >>= 16;
            region = code;
            code >>= 8;
            language = code;
            id = entry->m_id;
            name = entry->m_name;
            if (i == 0)
                m_language.set(language, region, variant);
            append(CNavSpeaker(id, language, region, variant, name));
            i++;
            entry = entry->next();
        }
    }
    return 0;
}
