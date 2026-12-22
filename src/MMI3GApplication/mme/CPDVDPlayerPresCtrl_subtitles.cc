/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CDvdSubtitleListC1ERKS_=0x08457ae0 _ZN16CDvdSubtitleListD1Ev=0x083f36c0 */
#include "CPDVDPlayerPresCtrl.h"

enum { EVENT_SUBTITLE_LIST = 0xc0000014 };
enum { SUBTITLE_OFF = 0xffffffff };

extern const CHBTraceInfo traceSubtitle __asm__("d_09cf8c70");
extern const CHBTraceInfo traceSubtitleList __asm__("d_09cf8c7c");
extern const char msgNewSubtitle[] __asm__("s_095f8290");
extern const char msgSetSubtitle[] __asm__("s_095f82dc");
extern const char msgSubtitleLanguage[] __asm__("s_095f8388");
extern const char msgListInvalid[] __asm__("s_095f83d0");

const char *extensionName(int extension) __asm__("FUN_0879e504");

void CPDVDPlayerPresCtrl::onSubtitle()
{
    CHBTrace trace(&traceSubtitle);
    const SDvdSubtitle &current = m_dvd->subtitle();
    if (m_dvd->subtitleState() == 2) {
        trace.info(msgNewSubtitle, current.m_language.m_chars[0], current.m_language.m_chars[1], current.m_language.m_chars[0], current.m_language.m_chars[1],
                   extensionName(current.m_extension));
        CDvdSubtitleList subtitles(m_dvd->subtitles());
        for (int i = 0; i < subtitles.count(); i++) {
            if (subtitles[i] == current && i < m_model->m_subtitleCount) {
                trace.info(msgSetSubtitle, i);
                m_model->setSubtitle(i);
            }
        }
    }
}

void CPDVDPlayerPresCtrl::onSubtitleList()
{
    int none = 0;
    CHBTrace trace(&traceSubtitleList);
    int state = m_dvd->subtitleListState();
    const CDvdSubtitleList &subtitles = m_dvd->subtitles();
    if (state == 2) {
        CPMediaCodeList &codes = m_model->subtitleCodes();
        codes.resize(0, none);
        codes.append(SUBTITLE_OFF);
        for (int i = 0; i < subtitles.count(); i++) {
            const SDvdSubtitle &subtitle = subtitles[i];
            trace.info(msgSubtitleLanguage, subtitle.m_index, subtitle.m_language.m_chars[0], subtitle.m_language.m_chars[1], subtitle.m_language.m_chars[0],
                       subtitle.m_language.m_chars[1], extensionName(subtitle.m_extension), subtitle.m_extension);
            codes.append(subtitle.m_extension << 16 | subtitle.m_language.m_code);
        }
        m_model->setValid(EVENT_SUBTITLE_LIST);
    } else {
        trace.info(msgListInvalid);
        m_model->notifyChanged(EVENT_SUBTITLE_LIST);
    }
}
