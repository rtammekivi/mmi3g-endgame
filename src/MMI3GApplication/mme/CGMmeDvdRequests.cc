/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDvdLanguageC1Ev=0x083f2cd0 _ZNK7CHBListI15CDvdAudioStreamEixEi=0x083f39c0 _ZNK7CHBListI12CDvdSubtitleEixEi=0x083f3858 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMmeDvdImpl.h"

extern const unsigned long long noAngleTitle __asm__("d_095023f4");
extern const unsigned long long noSubtitleTitle __asm__("d_09502404");
extern const unsigned long long noAudioTitle __asm__("d_0950240c");

void CGMmeDvdImpl::setDefaultLanguage(const CDvdLanguage &lang)
{
    m_audioLang = lang;
    if (isConnected() != 0) {
        char code[3];
        code[0] = lang.m_chars[0];
        code[1] = lang.m_chars[1];
        code[2] = 0;
        int err = mmeDvdSetAudioLanguage(mHandle, code);
        if (err == 0) {
            char actual[3];
            if (mmeDvdGetAudioLanguage(mHandle, actual) == 0) {
                m_audioLang = CDvdLanguage(actual[0], actual[1]);
                m_stub.updateDefaultLanguage(m_audioLang);
            }
        } else {
            checkError(err);
            m_stub.notifyError(3, 0, 0ULL);
        }
    } else {
        m_stub.updateDefaultLanguage(m_audioLang);
    }
}

void CGMmeDvdImpl::setAngle(const int &angle)
{
    if (isConnected() != 0) {
        if (m_title != noAngleTitle) {
            int err = mmeDvdSetAngle(mHandle, m_title, angle - 1);
            if (err == 0) {
                m_stub.angle(angle);
            } else {
                checkError(err);
                m_stub.notifyError(3, 0, 0ULL);
            }
        } else {
            m_stub.notifyError(3, 4, 0ULL);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
    }
}

void CGMmeDvdImpl::setParentalLevel(const int &level, const CDvdLanguage &country)
{
    if (isConnected() != 0) {
        char code[3];
        code[0] = country.m_chars[0];
        code[1] = country.m_chars[1];
        code[2] = 0;
        int err = mmeDvdSetSubtitleLanguage(mHandle, code, level);
        if (err == 0) {
            m_subtitleLang = country;
            m_15c = level;
            m_stub.updateParentalMode(m_15c);
        } else {
            checkError(err);
            m_stub.notifyError(3, 0, 0ULL);
        }
    } else {
        m_subtitleLang = country;
        m_15c = level;
        m_stub.updateParentalMode(m_15c);
    }
}

void CGMmeDvdImpl::pressButton(const int &button)
{
    if (isConnected() != 0) {
        int key = button;
        switch (key) {
        case 0:
            key = 11;
            break;
        case 1:
            key = 10;
            break;
        case 2:
            key = 12;
            break;
        case 3:
            key = 13;
            break;
        case 4:
            key = 14;
            break;
        case 5:
            key = 3;
            break;
        case 6:
            key = 4;
            break;
        case 7:
            key = 5;
            break;
        case 8:
            key = 6;
            break;
        case 9:
            key = 7;
            break;
        case 10:
            key = 8;
            break;
        case 11:
            key = 27;
            break;
        case 12:
            key = 26;
            break;
        case 13:
            key = 23;
            break;
        case 14:
            key = 28;
            break;
        case 15:
            key = 0;
            break;
        case 16:
            key = 1;
            break;
        case 17:
            key = 24;
            break;
        case 18:
            key = 25;
            break;
        case 19:
            key = 2;
            break;
        case 20:
            key = 9;
            break;
        case 21:
            key = 15;
            break;
        case 22:
            key = 16;
            break;
        case 23:
            key = 17;
            break;
        case 24:
            key = 18;
            break;
        case 25:
            key = 19;
            break;
        case 26:
            key = 20;
            break;
        case 27:
            key = 21;
            break;
        case 28:
            key = 22;
            break;
        default:
            if (key < 29 || key > 128) {
                m_stub.notifyError(3, 6, 0ULL);
                return;
            }
            break;
        }
        int err = mmeDvdButton(mHandle, key);
        if (err != 0) {
            checkError(err);
            m_stub.notifyError(3, 0, 0ULL);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
    }
}

void CGMmeDvdImpl::setSubtitle(const int &index)
{
    if (isConnected() != 0) {
        if (m_title != noSubtitleTitle) {
            int err = mmeDvdSetSubtitle(mHandle, m_title, index - 1);
            if (err == 0) {
                const CHBList<CDvdSubtitle> &list = m_stub.subtitles();
                CDvdSubtitle subtitle;
                if (index > 0 && index <= list.count()) {
                    subtitle = list[index - 1];
                } else {
                    subtitle.m_lang.m_code = 0;
                    subtitle.m_ext = 0;
                    subtitle.m_index = 0;
                }
                m_stub.subtitle(subtitle);
            } else {
                checkError(err);
                m_stub.notifyError(3, 0, 0ULL);
            }
        } else {
            m_stub.notifyError(3, 4, 0ULL);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
    }
}

void CGMmeDvdImpl::setAudioStream(const int &index)
{
    if (isConnected() != 0) {
        if (m_title != noAudioTitle) {
            int err = mmeDvdSetAudio(mHandle, m_title, index - 1);
            if (err == 0) {
                const CHBList<CDvdAudioStream> &list = m_stub.audioStreams();
                CDvdAudioStream stream;
                if (index > 0 && index <= list.count()) {
                    stream = list[index - 1];
                } else {
                    stream.m_lang.m_code = 0;
                    stream.m_ext = 0;
                    stream.m_coding = 0;
                    stream.m_channelFormat = 0;
                    stream.m_8 = 0;
                    stream.m_index = 0;
                }
                m_stub.audioStream(stream);
            } else {
                checkError(err);
                m_stub.notifyError(3, 0, 0ULL);
            }
        } else {
            m_stub.notifyError(3, 4, 0ULL);
        }
    } else {
        m_stub.notifyError(3, 1, 0ULL);
    }
}
