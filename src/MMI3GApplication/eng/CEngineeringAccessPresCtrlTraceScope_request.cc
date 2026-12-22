/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 strstr=0x0804ae2c memcpy=0x08049910 fprintf=0x0804a7f0 */
#include "CEngineeringAccessPresCtrlTraceScope.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04930");
extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04924");
extern const CHBTraceInfo traceRequestReadString __asm__("d_09d0490c");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096dc4f4");
extern const char sTraceAudioDeactivated[] __asm__("s_096dc540");
extern const char sTraceAudioActivated[] __asm__("s_096dc558");
extern const char sTraceTelephoneDeactivated[] __asm__("s_096dc570");
extern const char sTraceTelephoneActivated[] __asm__("s_096dc58c");
extern const char sTraceNavigationDeactivated[] __asm__("s_096dc5a8");
extern const char sTraceNavigationActivated[] __asm__("s_096dc5c8");
extern const char sTraceCarDeactivated[] __asm__("s_096dc5e4");
extern const char sTraceCarActivated[] __asm__("s_096dc5fc");
extern const char sTraceMediaDeactivated[] __asm__("s_096dc610");
extern const char sTraceMediaActivated[] __asm__("s_096dc628");
extern const char sTraceSwdlDeactivated[] __asm__("s_096dc640");
extern const char sTraceScopeSlider[] __asm__("s_096dc658");
extern const char sSetTraceScope[] __asm__("s_096dc66c");
extern const char sRequestWriteIntValueForTraceScopeIsToo[] __asm__("s_096dc680");
extern const char sNotInTheSwitch[] __asm__("s_096dc6e4");
extern const char sWt[] __asm__("s_096dc4e0");
extern const char sFormat[] __asm__("s_096dc4e4");
extern const char sRequestReadIntKey[] __asm__("s_096dc6f8");
extern const char sAudio[] __asm__("s_096dc738");
extern const char sTelephone[] __asm__("s_096dc744");
extern const char sNavi[] __asm__("s_096dc754");
extern const char sCar[] __asm__("s_096dc760");
extern const char sMedia[] __asm__("s_096dc76c");
extern const char sSwdl[] __asm__("s_096dc778");
extern const char sGetTraceScope[] __asm__("s_096dc784");
extern const char sRequestReadStringKey[] __asm__("s_096dca40");
extern const char sRt[] __asm__("s_096dc4dc");
extern const char sCantOpenSource[] __asm__("s_096dca84");
extern const char sBuffer[] __asm__("s_096dca98");
extern const char sFoundAnywhereComment[] __asm__("s_096dcaa4");
extern const char s1IgnorePositionCharacter[] __asm__("s_096dcabc");
extern const char sFoundCommentAtPosition[] __asm__("s_096dcae4");
extern const char s2IgnorePositionCharacter[] __asm__("s_096dcb04");
extern const char sReadPositionCharacter[] __asm__("s_096dcb2c");
extern const char sTraceVersionPointer[] __asm__("s_096dcb50");
extern const char sTraceVersionString[] __asm__("s_096dcb6c");
extern const char sThereIsNoCommentInTheFirst[] __asm__("s_096dcb88");
extern const char sInvalidKey[] __asm__("s_096dcbc4");

struct FILE;

extern "C" FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(FILE *file) __asm__("FUN_0804b98c");
extern "C" int fprintf(FILE *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" char *fgets(char *text, int size, FILE *file) __asm__("FUN_080497a4");
extern "C" char *strstr(const char *text, const char *part) __asm__("FUN_0804ae2c");
extern "C" void *memcpy(void *to, const void *from, unsigned size) __asm__("FUN_08049910");

int enableTraceLevels(int component, int levels) __asm__("FUN_0808be2c");
int disableTraceLevels(int component, int levels) __asm__("FUN_0808c044");

enum {
    ALL_TRACE_LEVELS = 0xfff
};

extern const char *traceLevelFile __asm__("d_09a50388");
extern const char *traceVersionComment __asm__("d_09a50398");
extern const char *unknownTraceVersion __asm__("d_09a5039c");
extern const char *traceClientFile __asm__("d_09a503a0");
extern const char *traceServerFile __asm__("d_09a503a4");

void CEngineeringAccessPresCtrlTraceScope::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch ((int)key) {
    case 0xa0100:
        if (value == 0) {
            trace.info(sTraceAudioDeactivated);
            m_levels[0] = 0;
            if (m_levels[1] == 0) {
                disableTraceLevels(0x2601, ALL_TRACE_LEVELS);
                disableTraceLevels(0x5001, ALL_TRACE_LEVELS);
                disableTraceLevels(0x5002, ALL_TRACE_LEVELS);
                disableTraceLevels(0x2201, ALL_TRACE_LEVELS);
                if (m_levels[4] == 0)
                    disableTraceLevels(0x5401, ALL_TRACE_LEVELS);
            }
        } else {
            trace.info(sTraceAudioActivated);
            m_levels[0] = 1;
            enableTraceLevels(0x2601, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5001, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5002, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5401, ALL_TRACE_LEVELS);
            enableTraceLevels(0x2201, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0101:
        if (value == 0) {
            trace.info(sTraceTelephoneDeactivated);
            m_levels[1] = 0;
            disableTraceLevels(0x5003, ALL_TRACE_LEVELS);
            disableTraceLevels(0x5101, ALL_TRACE_LEVELS);
            disableTraceLevels(0x5102, ALL_TRACE_LEVELS);
            if (m_levels[0] == 0) {
                disableTraceLevels(0x2601, ALL_TRACE_LEVELS);
                disableTraceLevels(0x5001, ALL_TRACE_LEVELS);
                disableTraceLevels(0x5002, ALL_TRACE_LEVELS);
                disableTraceLevels(0x2201, ALL_TRACE_LEVELS);
                if (m_levels[4] == 0)
                    disableTraceLevels(0x5401, ALL_TRACE_LEVELS);
            }
        } else {
            trace.info(sTraceTelephoneActivated);
            m_levels[1] = 1;
            enableTraceLevels(0x2601, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5001, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5002, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5003, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5101, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5102, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5401, ALL_TRACE_LEVELS);
            enableTraceLevels(0x2201, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0102:
        if (value == 0) {
            trace.info(sTraceNavigationDeactivated);
            m_levels[2] = 0;
            disableTraceLevels(0x5201, ALL_TRACE_LEVELS);
            disableTraceLevels(0x5301, ALL_TRACE_LEVELS);
        } else {
            trace.info(sTraceNavigationActivated);
            m_levels[2] = 1;
            enableTraceLevels(0x5201, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5301, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0103:
        if (value == 0) {
            trace.info(sTraceCarDeactivated);
            m_levels[3] = 0;
            disableTraceLevels(0xd901, ALL_TRACE_LEVELS);
            disableTraceLevels(0xd801, ALL_TRACE_LEVELS);
            disableTraceLevels(0xda01, ALL_TRACE_LEVELS);
            disableTraceLevels(0xdd01, ALL_TRACE_LEVELS);
        } else {
            trace.info(sTraceCarActivated);
            m_levels[3] = 1;
            enableTraceLevels(0xd901, ALL_TRACE_LEVELS);
            enableTraceLevels(0xd801, ALL_TRACE_LEVELS);
            enableTraceLevels(0xda01, ALL_TRACE_LEVELS);
            enableTraceLevels(0xdd01, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0104:
        if (value == 0) {
            trace.info(sTraceMediaDeactivated);
            m_levels[4] = 0;
            disableTraceLevels(0x3101, ALL_TRACE_LEVELS);
            disableTraceLevels(0x3102, ALL_TRACE_LEVELS);
            disableTraceLevels(0x2401, ALL_TRACE_LEVELS);
            disableTraceLevels(0x2402, ALL_TRACE_LEVELS);
            disableTraceLevels(0x3401, ALL_TRACE_LEVELS);
            if (m_levels[1] == 0 && m_levels[0] == 0)
                disableTraceLevels(0x5401, ALL_TRACE_LEVELS);
        } else {
            trace.info(sTraceMediaActivated);
            m_levels[4] = 1;
            enableTraceLevels(0x3101, ALL_TRACE_LEVELS);
            enableTraceLevels(0x3102, ALL_TRACE_LEVELS);
            enableTraceLevels(0x5401, ALL_TRACE_LEVELS);
            enableTraceLevels(0x2401, ALL_TRACE_LEVELS);
            enableTraceLevels(0x2402, ALL_TRACE_LEVELS);
            enableTraceLevels(0x3401, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0105:
        if (value == 0) {
            trace.info(sTraceSwdlDeactivated);
            m_levels[5] = 0;
            disableTraceLevels(0xc201, ALL_TRACE_LEVELS);
        } else {
            trace.info(sTraceCarActivated);
            m_levels[5] = 1;
            enableTraceLevels(0xc201, ALL_TRACE_LEVELS);
        }
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    case 0xa0002:
        trace.info(sTraceScopeSlider);
        if ((unsigned)value <= 26) {
            trace.info(sSetTraceScope, value);
            m_scope = value;
            m_listener->responseWriteInt(1, key, ENG_OK);
        } else {
            trace.error(sRequestWriteIntValueForTraceScopeIsToo, value);
            m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        }
        return;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        return;
    }
    FILE *file = fopen(traceLevelFile, sWt);
    if (file) {
        fprintf(file, sFormat, m_levels[0], m_levels[1], m_levels[2], m_levels[3], m_levels[4]);
        fclose(file);
    }
}

void CEngineeringAccessPresCtrlTraceScope::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    switch ((int)key) {
    case 0xa0100:
        trace.info(sAudio, m_levels[0]);
        m_listener->responseReadInt(1, key, m_levels[0], ENG_OK);
        break;
    case 0xa0101:
        trace.info(sTelephone, m_levels[1]);
        m_listener->responseReadInt(1, key, m_levels[1], ENG_OK);
        break;
    case 0xa0102:
        trace.info(sNavi, m_levels[2]);
        m_listener->responseReadInt(1, key, m_levels[2], ENG_OK);
        break;
    case 0xa0103:
        trace.info(sCar, m_levels[3]);
        m_listener->responseReadInt(1, key, m_levels[3], ENG_OK);
        break;
    case 0xa0104:
        trace.info(sMedia, m_levels[4]);
        m_listener->responseReadInt(1, key, m_levels[4], ENG_OK);
        break;
    case 0xa0105:
        trace.info(sSwdl, m_levels[5]);
        m_listener->responseReadInt(1, key, m_levels[5], ENG_OK);
        break;
    case 0xa0002:
        trace.info(sGetTraceScope, m_scope);
        m_listener->responseReadInt(1, key, m_scope, ENG_OK);
        break;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseReadInt(1, key, 0, ENG_INVALID_KEY);
        break;
    }
}

static inline int isBlank(char c)
{
    return (c >= '\t' && c <= '\r') || c == ' ';
}

static inline int isPrintable(char c)
{
    return c > 31 && c != 127;
}

void CEngineeringAccessPresCtrlTraceScope::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    switch (key) {
    case 0xa0001:
    case 0xa0004: {
        char line[256];
        FILE *file = fopen(key == 0xa0001 ? traceServerFile : traceClientFile, sRt);
        if (file == 0) {
            trace.info(sCantOpenSource, key == 0xa0001 ? traceServerFile : traceClientFile);
            m_listener->responseReadString(1, key, unknownTraceVersion, 4);
            return;
        }
        for (unsigned char i = 0; i <= 1; ++i)
            fgets(line, sizeof(line), file);
        fclose(file);
        trace.info(sBuffer, line);
        CHBString version(unknownTraceVersion);
        if (strstr(line, traceVersionComment)) {
            trace.info(sFoundAnywhereComment);
            int position = 0;
            while (isBlank(line[position])) {
                trace.info(s1IgnorePositionCharacter, position, line[position]);
                ++position;
            }
            char comment = *traceVersionComment;
            if (line[position] == comment) {
                trace.info(sFoundCommentAtPosition, position);
                ++position;
                while (isBlank(line[position]) || line[position] == comment) {
                    trace.info(s2IgnorePositionCharacter, position, line[position]);
                    ++position;
                }
                int length = position;
                while (isPrintable(line[length])) {
                    trace.info(sReadPositionCharacter, length, line[length]);
                    ++length;
                }
                char text[256];
                length -= position;
                memcpy(text, &line[position], length);
                text[length] = 0;
                trace.info(sTraceVersionPointer, text);
                version = text;
                if (trace.isEnabled(64))
                    trace.debug(sTraceVersionString, version.c_str());
            }
        } else {
            trace.info(sThereIsNoCommentInTheFirst);
        }
        m_listener->responseReadString(1, key, version, ENG_OK);
        break;
    }
    default: {
        CHBString version(sInvalidKey);
        m_listener->responseReadString(1, key, version, ENG_INVALID_KEY);
        break;
    }
    }
}
