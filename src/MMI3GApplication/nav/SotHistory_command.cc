/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN14SotMostCommandC1EP17SotWayPointTracer=0x08f39438 */
#include "SotHistory.h"
#include "SotMostCommand.h"

union SotRequest {
    SotSaveRequest m_save;
    SotCleanDataRequest m_clean;
    char m_data[1192];
};

static inline int isSeparator(char character)
{
    int isFound = (character == ' ') | (character == ',');
    return isFound;
}

extern const char s_number[] __asm__("s_09924b08");
extern const char s_nextNumber[] __asm__("s_09924b0c");
extern const char s_automatic[] __asm__("s_09924b14");
extern const char s_equidistant[] __asm__("s_09924b18");
extern const char s_nextText[] __asm__("s_09924b1c");
extern const char s_unknownParameter[] __asm__("s_09924b24");
extern const char s_unknownMode[] __asm__("s_09924b40");
extern const char s_modeInactive[] __asm__("s_09924b68");
extern const char s_modeAutomatic[] __asm__("s_09924b74");
extern const char s_modeEquidistant[] __asm__("s_09924b80");
extern const char s_hex[] __asm__("s_09924b90");
extern const char s_nextHex[] __asm__("s_09924b94");
extern const char s_nextLong[] __asm__("s_09924b9c");
extern const char s_segment[] __asm__("s_09924ba4");
extern const char s_segmentPart[] __asm__("s_09924bac");
extern const char s_nextSegmentPart[] __asm__("s_09924bb4");
extern const char s_clearAll[] __asm__("s_09924bbc");
extern const char s_lengthLimit[] __asm__("s_09924bc8");
extern const char s_timeLimit[] __asm__("s_09924bd0");
extern const char s_unknownSelector[] __asm__("s_09924bd8");

int formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");
void setText(const char *text, char *output, int size) __asm__("FUN_08f37368");
void addText(const char *text, char *output, int size) __asm__("FUN_08f373b0");

int SotHistory::handleCommand(int id, const char *command, char *output, int size)
{
    char text[32];
    SotStatistics statistics;
    SotRequest request;
    int spacing = 0;
    int mode = 0;
    int trackCount = 0;
    int count = 0;
    int capacity = 0;
    memset(&statistics, 0, sizeof(statistics));
    *output = 0;
    switch (command[4]) {
    case '0':
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        formatText(text, s_number, capacity);
        addText(text, output, size);
        formatText(text, s_nextNumber, count);
        addText(text, output, size);
        formatText(text, s_nextNumber, trackCount);
        addText(text, output, size);
        formatText(text, s_nextText, mode == 1 ? s_automatic : s_equidistant);
        addText(text, output, size);
        if (mode == 2) {
            formatText(text, s_nextNumber, spacing);
            addText(text, output, size);
        }
        break;
    case '1': {
        if (command[5]) {
            const char *parameter = command + 5;
            if (!parameter) {
                setText(s_unknownParameter, output, size);
                return 0;
            }
            while (*parameter == ' ')
                parameter++;
            switch (*parameter) {
            case '0':
                m_tracer.setRecording(0);
                break;
            case '1':
                m_tracer.setRecording(1);
                break;
            }
            parameter++;
            if (!parameter) {
                setText(s_unknownParameter, output, size);
                return 0;
            }
            while (isSeparator(*parameter))
                parameter++;
            switch (*parameter) {
            case '0':
                m_tracer.setMarking(0);
                break;
            case '1':
                m_tracer.setMarking(1);
                break;
            }
        }
        m_tracer.getSwitches(&capacity, &count);
        formatText(text, s_number, capacity);
        addText(text, output, size);
        formatText(text, s_nextNumber, count);
        addText(text, output, size);
        break;
    }
    case '2': {
        const char *parameter = command + 5;
        if (*parameter) {
            if (*parameter == 'E') {
                parameter++;
                capacity = (*parameter - '0') * 100;
                m_tracer.setMode(1, capacity);
            } else if (*parameter == 'A') {
                m_tracer.setMode(1, 0);
            } else {
                addText(s_unknownMode, output, size);
            }
        }
        switch (m_tracer.modeKind()) {
        case SotOperatingMode::Inactive:
            addText(s_modeInactive, output, size);
            break;
        case SotOperatingMode::Automatic:
            addText(s_modeAutomatic, output, size);
            break;
        case SotOperatingMode::Equidistant:
            formatText(text, s_modeEquidistant, m_tracer.modeSpacing());
            break;
        }
        break;
    }
    case '3':
        m_tracer.getStatistics(&statistics, 4);
        formatText(text, s_hex, statistics.m_firstTime);
        addText(text, output, size);
        formatText(text, s_nextHex, statistics.m_lastTime);
        addText(text, output, size);
        formatText(text, s_nextLong, statistics.m_count);
        addText(text, output, size);
        formatText(text, s_nextLong, statistics.m_12);
        addText(text, output, size);
        break;
    case '4':
        m_tracer.addExamples();
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        formatText(text, s_number, capacity);
        addText(text, output, size);
        formatText(text, s_nextNumber, count);
        addText(text, output, size);
        formatText(text, s_nextNumber, trackCount);
        addText(text, output, size);
        break;
    case '5':
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        mode = count;
        m_tracer.reorganize(1);
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        formatText(text, s_number, mode);
        addText(text, output, size);
        formatText(text, s_nextNumber, count);
        addText(text, output, size);
        break;
    case '6':
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        mode = count;
        m_tracer.reorganize(2);
        m_tracer.getSizes(&capacity, &count, &trackCount, &mode, &spacing);
        formatText(text, s_number, mode);
        addText(text, output, size);
        formatText(text, s_nextNumber, count);
        addText(text, output, size);
        break;
    case '7': {
        SotFileAddress address;
        SotMostCommand most(&m_tracer);
        memset(&request, 0, sizeof(request));
        request.m_save.m_count = -1;
        request.m_save.m_maxTime = -1;
        request.m_save.m_minTime = 0;
        most.save(&request.m_save, (SotFileWriter *)&address);
        addText(s_segment, output, size);
        formatText(text, s_segmentPart, address.m_values[0]);
        addText(text, output, size);
        formatText(text, s_nextSegmentPart, address.m_values[1]);
        addText(text, output, size);
        formatText(text, s_nextSegmentPart, address.m_values[2]);
        addText(text, output, size);
        formatText(text, s_nextSegmentPart, address.m_values[3]);
        addText(text, output, size);
        break;
    }
    case '8': {
        SotWayPointRecord record;
        SotMostCommand most(&m_tracer);
        int isEmpty;
        memset(&request, 0, sizeof(request.m_clean));
        request.m_clean.m_attributes = -1;
        request.m_clean.m_last = -1;
        request.m_clean.m_first = 0;
        most.cleanData(&request.m_clean, &isEmpty);
        addText(s_clearAll, output, size);
        break;
    }
    case '9': {
        int kind = 0;
        if (command[5] == '1')
            kind = 1;
        else if (command[5] == '2')
            kind = 2;
        if (kind) {
            int limit = 0;
            const char *digit = command + 6;
            while (*digit >= '0' && *digit <= '9') {
                limit = limit * 10 + *digit - '0';
                digit++;
            }
            m_tracer.setLimit(limit, kind);
        }
        formatText(text, s_lengthLimit, m_tracer.limit(kind));
        addText(text, output, size);
        formatText(text, s_timeLimit, m_tracer.limit(kind));
        addText(text, output, size);
        break;
    }
    default:
        setText(s_unknownSelector, output, size);
        return 0;
    }
    return 1;
}
