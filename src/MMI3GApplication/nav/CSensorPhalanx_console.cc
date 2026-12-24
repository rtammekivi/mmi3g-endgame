/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-builtin-strlen -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: snprintf=0x080492f0 _ZN10CTextInputC1EPKcii=0x08e7d8d0 strncpy=0x0804b1ac strcpy=0x08048cd0 strlen=0x0804cc08 */
#include "CSensorPhalanx.h"

extern "C" {
char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
unsigned strlen(const char *text);
}

int formatText(char *text, unsigned size, const char *format, ...) __asm__("snprintf");
int compareIgnoringCase(const char *left, const char *right) __asm__("FUN_08e7c9e4");
int compareStart(const char *left, const char *right, int size) __asm__("FUN_08e7ca38");
int decodeText(const char *text, char *target, int size) __asm__("FUN_09387260");

extern const char formatPair[] __asm__("s_09a1b4ec");
extern const char textEmpty[] __asm__("s_09a1b4f8");
extern const char wordMileage[] __asm__("s_09a1b4fc");
extern const char wordReset[] __asm__("s_09a1b504");
extern const char wordTimer[] __asm__("s_09a1b50c");
extern const char formatMileage[] __asm__("s_09a1b514");
extern const char traceMileage[] __asm__("s_09a1b520");
extern const char wordClear[] __asm__("s_09a1b534");
extern const char wordAll[] __asm__("s_09a1b538");
extern const char textOk[] __asm__("s_09a1b53c");
extern const char wordAdd[] __asm__("s_09a1b540");
extern const char wordGet[] __asm__("s_09a1b544");
extern const char formatValue[] __asm__("s_09a1b548");
extern const char formatNoValue[] __asm__("s_09a1b558");
extern const char wordPrint[] __asm__("s_09a1b564");
extern const char wordPlan[] __asm__("s_09a1b56c");
extern const char tracePlan[] __asm__("s_09a1b574");
extern const char wordEvent[] __asm__("s_09a1b58c");
extern const char traceEvent[] __asm__("s_09a1b594");
extern const char textUnknown[] __asm__("s_09a1b5ac");
extern const char traceCommand[] __asm__("s_09a1b5c0");
extern const char commandSensor[] __asm__("s_09a1b5d4");
extern const char argumentConsole[] __asm__("s_09a1b5d8");
extern const char argumentTemperature[] __asm__("s_09a1b5dc");
extern const char argumentGpsUsage[] __asm__("s_09a1b5e0");
extern const char argumentMileage[] __asm__("s_09a1b5e4");
extern const char argumentMode[] __asm__("s_09a1b5e8");
extern const char argumentGps[] __asm__("s_09a1b5ec");
extern const char formatUnknown[] __asm__("s_09a1b5f0");
extern const char wordLoad[] __asm__("s_09a1aeac");
extern const char wordBasis[] __asm__("s_09a1afcc");
extern const char wordVersion[] __asm__("s_09a1afdc");
extern const char traceVersion[] __asm__("s_09a1afe4");
extern const char wordStatus[] __asm__("s_09a1b004");
extern const char wordInclination[] __asm__("s_09a1b010");
extern const char wordTurn[] __asm__("s_09a1b01c");
extern const char wordTemperatureSensor[] __asm__("s_09a1b024");
extern const char wordDiagnosis[] __asm__("s_09a1b02c");
extern const char traceUnknown[] __asm__("s_09a1b034");
extern const char wordGpsPulses[] __asm__("s_09a1b044");
extern const char wordGpsMode[] __asm__("s_09a1b05c");

class CTextInput {
public:
    CTextInput(const char *text, int, int);
    void skipSpaces() __asm__("FUN_08e7d984");
    int match(const char *word) __asm__("FUN_08e7de38");
    int isValid() const __asm__("FUN_08e78818");
    int isEnd() const __asm__("FUN_08e7d950");
    void skipField() __asm__("FUN_08e7d9f4");
    const char *rest() const __asm__("FUN_08e7d968");
    int readInteger() __asm__("FUN_08e78850");
    char *readField(char *buffer, int size) __asm__("FUN_08e7dd4c");
    char *readQuotedText(char *buffer, int size) __asm__("FUN_08e7dc14");

private:
    int m_0[8];
};

void CSensorPhalanx::readSimulation(const char *text)
{
    enum { WordSize = 256 };

    CTextInput input(text, 0, 0);
    if (input.match(wordLoad)) {
        const char *rest = input.rest();
        char *buffer = 0;
        int length = 0;
        calibrationBuffer(buffer, length);
        int isReady = buffer && rest;
        if (isReady) {
            decodeText(rest, buffer, length);
            loadCalibration();
            m_isLoaded = 1;
        }
    }
    if (input.match(wordBasis)) {
        while (input.isValid() && !input.isEnd()) {
            if (input.match(wordVersion)) {
                trace(TRACE_INFO, traceVersion, input.readInteger());
            } else if (input.match(wordStatus)) {
                m_savedState = m_calibrationState = input.readInteger();
            } else if (input.match(wordInclination)) {
                input.skipField();
            } else if (input.match(wordTurn)) {
                input.skipField();
            } else if (input.match(wordTemperatureSensor)) {
                m_temperatureSensor = input.readInteger();
            } else if (input.match(wordDiagnosis)) {
                m_manufacturerCalibration = input.readInteger();
                input.skipField();
                input.skipField();
            } else {
                char word[WordSize];
                trace(TRACE_IMPORTANT, traceUnknown, input.readField(word, WordSize));
                input.skipField();
            }
        }
        return;
    }
    if (input.match(wordGpsPulses)) {
        sensorMode = MODE_IGNORE_WHEEL;
    } else if (input.match(wordGpsMode)) {
        switch (input.readInteger()) {
        default:
            sensorMode = MODE_NORMAL;
            break;
        case MODE_IGNORE_WHEEL:
            sensorMode = MODE_IGNORE_WHEEL;
            break;
        case MODE_GPS_ONLY:
            sensorMode = MODE_GPS_ONLY;
            break;
        case MODE_GPS_ONLY_PLUS:
            sensorMode = MODE_GPS_ONLY_PLUS;
            break;
        }
    }
    if (m_quality.readSimulation(text) == 1)
        return;
    m_calibration.readSimulation(text);
}

void CSensorConsole::replace(const char *name, const char *value)
{
    int isMissing = !name || !value;
    if (isMissing)
        return;
    if (strlen(name) > NameSize - 1)
        return;
    int length = strlen(value);
    if (length > ValueSize - 1)
        return;
    int i;
    for (i = 0; name[i]; i++)
        if (name[i] == '"')
            return;
    for (i = 0; value[i]; i++)
        if (value[i] == '"')
            return;
    char text[TextSize];
    text[0] = 0;
    int isNew = 1;
    int used = 0;
    CTextInput input(m_text, 0, 0);
    while (input.isValid() && !input.isEnd()) {
        input.skipSpaces();
        char nameBuffer[NameSize];
        char valueBuffer[ValueSize];
        const char *oldName = input.readField(nameBuffer, NameSize);
        const char *oldValue = input.readQuotedText(valueBuffer, ValueSize);
        int isRead = oldName && oldValue;
        if (isRead && strlen(oldName)) {
            if (compareIgnoringCase(name, oldName) == 0) {
                if (length > 0)
                    used += formatText(text + used, TextSize - used, formatPair, name, value);
                isNew = 0;
            } else {
                used += formatText(text + used, TextSize - used, formatPair, oldName, oldValue);
            }
        }
    }
    if (isNew) {
        if (length > 0)
            formatText(text + used, TextSize - used, formatPair, name, value);
    }
    setText(text);
}

const char *CSensorPhalanx::consoleText(const char *text, int)
{
    enum { NameSize = 30, ValueSize = 100 };

    if (text) {
        CTextInput input(text + 1, 0, 0);
        input.skipSpaces();
        if (input.match(wordMileage)) {
            if (input.match(wordReset)) {
                m_savedMileage = m_mileage;
            } else if (input.match(wordTimer)) {
                m_mileageInterval = input.readInteger() * 100;
                m_nextMileage = m_elapsedTime + m_mileageInterval;
            }
            formatText(m_text, TEXT_SIZE, formatMileage, m_mileage - m_savedMileage);
            sensorPhalanx()->trace(TRACE_ALWAYS, traceMileage, m_mileage - m_savedMileage);
        } else if (input.match(wordClear)) {
            if (input.match(wordAll)) {
                m_console.setText(textEmpty);
            } else {
                char name[NameSize + 1];
                const char *key = input.readField(name, NameSize);
                m_console.remove(key);
            }
            strcpy(m_text, textOk);
        } else if (input.match(wordAdd)) {
            char name[NameSize + 1];
            char value[ValueSize];
            const char *key = input.readField(name, NameSize);
            const char *content = input.readQuotedText(value, ValueSize);
            m_console.add(key, content);
            strcpy(m_text, textOk);
        } else if (input.match(wordGet)) {
            char name[NameSize + 1];
            const char *key = input.readField(name, NameSize);
            char *value;
            if (m_console.find(key, &value))
                formatText(m_text, TEXT_SIZE, formatValue, key, value);
            else
                formatText(m_text, TEXT_SIZE, formatNoValue, key);
        } else if (input.match(wordPrint)) {
            traceConsole();
            strcpy(m_text, textOk);
        } else if (input.match(wordPlan)) {
            char value[ValueSize];
            int number = input.readInteger();
            const char *title = input.readQuotedText(value, ValueSize);
            if (!title)
                title = textEmpty;
            sensorPhalanx()->trace(TRACE_ALWAYS, tracePlan, number, title);
            strcpy(m_text, textOk);
        } else if (input.match(wordEvent)) {
            char value[ValueSize];
            int number = input.readInteger();
            const char *title = input.readQuotedText(value, ValueSize);
            if (!title)
                title = textEmpty;
            sensorPhalanx()->trace(TRACE_ALWAYS, traceEvent, number, title);
            strcpy(m_text, textOk);
        } else {
            strcpy(m_text, textUnknown);
        }
    }
    return m_text;
}

const char *CSensorPhalanx::command(const char *text, int key)
{
    const char *value = 0;
    if (text) {
        strncpy(m_command, text, 2);
        m_command[2] = 0;
        value = text + 2;
        strncpy(m_argument, value, sizeof m_argument - 1);
        m_argument[sizeof m_argument - 1] = 0;
        m_number = key;
    }
    if (key)
        m_number = key;
    trace(TRACE_INFO, traceCommand, m_command, value, key);
    if (compareIgnoringCase(commandSensor, m_command) == 0) {
        if (compareStart(argumentConsole, m_argument, 1) == 0)
            return consoleText(value, m_number);
        if (compareStart(argumentTemperature, m_argument, 2) == 0)
            return temperatureText(value, m_number);
        if (compareStart(argumentGpsUsage, m_argument, 3) == 0)
            return gpsUsageText(value, m_number);
        if (compareStart(argumentMileage, m_argument, 2) == 0)
            return mileageText(value, m_number);
        if (compareStart(argumentMode, m_argument, 2) == 0)
            return modeText(value + 2, m_number);
        if (compareStart(argumentGps, m_argument, 3) == 0)
            return modeText(value + 3, m_number);
        return statusText(value, key);
    }
    formatText(m_text, TEXT_SIZE, formatUnknown, text);
    return m_text;
}
