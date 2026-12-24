/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
#include "debprot.h"

enum {
    HasPrefix = 1,
    StartsLine = 2,
    HasSeverity = 4,
    HasNameSeverity = 8,
    HasTaskSeverity = 16,
    HasTime = 32
};

enum { Mark = 0xa7, FirstCharacter = 37, CharacterBits = 7, CharacterMask = 127, SeverityMask = 63 };

extern int g_binaryTimeMode __asm__("d_09a5b6b4");
extern const char g_lineStart[] __asm__("d_09a1e0ec");
extern const char g_taskStart[] __asm__("d_09a1e0f0");
extern const char g_prefixEnd[] __asm__("d_09a1e0f4");

int getTaskSeverity(const char *name) __asm__("FUN_09389220");
int compareText(const char *text, const char *other) __asm__("FUN_08e85694");
unsigned getMilliseconds() __asm__("FUN_08e882c4");
void printBinaryPrefix(CDebprotStream *stream, unsigned number) __asm__("FUN_093889e0");

static inline int isAny(int first, int second)
{
    int isSet = first | second;
    return isSet;
}

void printBinaryPrefix(CDebprotStream *stream, unsigned number)
{
    char text[20];
    unsigned value = 0;
    int bits = 0;
    int severity = getTaskSeverity(stream->m_config->m_name);
    int taskSeverity = 0;
    const char *task = 0;
    if (severity && !stream->m_config->m_hidesTask) {
        task = getTaskName();
        if (task && compareText(task, stream->m_config->m_name))
            taskSeverity = getTaskSeverity(task);
    }
    int showsTime = g_binaryTimeMode != -1;
    int startsLine = stream->m_config->m_startsLine;
    int hasPrefix = 0;
    if (startsLine || (showsTime || (isAny(stream->m_config->m_severity != 0, severity > 0) || taskSeverity > 0)))
        hasPrefix = 1;
    int isUnknown = severity < 0;
    int isTaskUnknown = taskSeverity < 0;
    isUnknown |= isTaskUnknown;
    if (isUnknown) {
        int hasText = 0;
        if (startsLine)
            stream->write(g_lineStart, 1);
        if (stream->m_config->m_name[0]) {
            stream->write(stream->m_config->m_name, -1);
            hasText = 1;
        }
        const int hasTask = task != 0;
        const int isTaskShown = isTaskUnknown & hasTask;
        if (isTaskShown) {
            stream->write(g_taskStart, 1);
            hasText = 1;
            stream->write(task, -1);
        }
        if (printDebprotTime(stream))
            hasText = 1;
        severity = 0;
        taskSeverity = 0;
        startsLine = 0;
        hasPrefix = stream->m_config->m_severity != 0;
        if (!hasPrefix) {
            if (hasText)
                stream->write(g_prefixEnd, 1);
        }
    }
    char *position = text;
    *position++ = Mark;
    if (hasPrefix) {
        int parts = HasPrefix;
        if (startsLine)
            parts = HasPrefix | StartsLine;
        if (stream->m_config->m_severity) {
            parts |= HasSeverity;
            bits = 3;
            value = stream->m_config->m_severity;
        }
        if (severity > 0) {
            parts |= HasNameSeverity;
            bits += 6;
            value <<= 6;
            value |= severity & SeverityMask;
        }
        const int hasTaskSeverity = taskSeverity > 0 && taskSeverity != severity;
        if (hasTaskSeverity) {
            parts |= HasTaskSeverity;
            bits += 6;
            value <<= 6;
            value |= taskSeverity & SeverityMask;
        }
        if (showsTime) {
            parts |= HasTime;
            bits += 7;
            value <<= 7;
            value |= getMilliseconds() & CharacterMask;
        }
        *position++ = (parts & CharacterMask) + FirstCharacter;
    } else {
        bits = 1;
    }
    while (bits >= CharacterBits) {
        *position++ = (value & CharacterMask) + FirstCharacter;
        value >>= CharacterBits;
        bits -= CharacterBits;
    }
    if (bits) {
        value |= number << bits;
        *position++ = (value & CharacterMask) + FirstCharacter;
        number >>= CharacterBits - bits;
    }
    while (number) {
        *position++ = (number & CharacterMask) + FirstCharacter;
        number >>= CharacterBits;
    }
    *position++ = '\t';
    *position = 0;
    stream->write(text, position - text);
}
