/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 sscanf=0x0804b4d8 getenv=0x08049494 memset=0x0804b7cc fopen=0x0804b778 fclose=0x0804b98c fgets=0x080497a4 strlen=0x0804cc08 _ZN9CHBStringC1EPKcj=0x08078018 */
#define CHBSTRING_SIZED_CTOR
#include "CHBTrace.h"
#include "CHBString.h"

struct CFile;

extern "C" {
char *getenv(const char *);
int sscanf(const char *, const char *, ...);
void *memset(void *, int, unsigned);
unsigned strlen(const char *);
CFile *fopen(const char *, const char *);
int fclose(CFile *);
char *fgets(char *, int, CFile *);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void toUpper(CHBString &text) __asm__("FUN_08c79a3c");

const CHBString &trim(CHBString &text) __asm__("FUN_08078b58");
CHBString leftOf(const CHBString &text, const CHBStringIterator &to) __asm__("FUN_080792ec");

class CStringMap {
public:
    void set(const CHBString &key, const CHBString &value) __asm__("FUN_08823df8");
    int find(const CHBString &key) const __asm__("FUN_0868b0b0");
    const CHBString &at(int index) const __asm__("FUN_0868acb4");
};

class CBrowserConfig {
public:
    enum ESource { SOURCE_NONE, SOURCE_DEFAULT, SOURCE_CONFIG, SOURCE_ENVIRONMENT };

    const char *sourceName(ESource source) __asm__("FUN_088236e0");
    ESource getValue(const char *name, CHBString &value, const char *defaultValue) __asm__("FUN_0882387c");
    bool getBool(const char *name, bool defaultValue) __asm__("FUN_0882397c");
    int getInt32(const char *name, int defaultValue) __asm__("FUN_08823b70");
    CHBString getString(const char *name, const char *defaultValue) __asm__("FUN_08823d18");
    bool readFromFile(const char *fileName, int level) __asm__("FUN_08823e5c");

private:
    int m_0;
    CStringMap m_values;
};

extern const char sourceFile[] __asm__("s_096587f8");
extern const char nameConfig[] __asm__("s_096587ec");
extern const char nameDefault[] __asm__("s_096587f0");
extern const char nameEnvironment[] __asm__("s_096587f4");
extern const char nameUnknown[] __asm__("s_0965880c");

const char *CBrowserConfig::sourceName(ESource source)
{
    switch (source) {
    case SOURCE_DEFAULT:
        return nameDefault;
    case SOURCE_CONFIG:
        return nameConfig;
    case SOURCE_ENVIRONMENT:
        return nameEnvironment;
    default:
        hbAssertFailed(95, sourceFile);
        return nameUnknown;
    }
}

extern const CHBTraceInfo traceGetValue __asm__("d_09cfc9e0");
extern const char msgNoName[] __asm__("s_09658810");

CBrowserConfig::ESource CBrowserConfig::getValue(const char *name, CHBString &value, const char *defaultValue)
{
    CHBTrace trace(&traceGetValue);
    if (name == 0) {
        trace.info(msgNoName);
        return SOURCE_DEFAULT;
    }
    int index = m_values.find(CHBString(name));
    if (index != -1) {
        value = m_values.at(index);
        return SOURCE_CONFIG;
    }
    const char *text = getenv(name);
    if (text) {
        value = CHBString(text);
        return SOURCE_ENVIRONMENT;
    }
    value = CHBString(defaultValue);
    return SOURCE_DEFAULT;
}

extern const CHBTraceInfo traceGetBool __asm__("d_09cfc9c8");
extern const char textTrue[] __asm__("s_09658828");
extern const char textFalse[] __asm__("s_09658830");
extern const char textOne[] __asm__("d_09658838");
extern const char textZero[] __asm__("d_0965883c");
extern const char msgGetBool[] __asm__("s_09658840");
extern const char msgUnknownBool[] __asm__("s_09658864");

bool CBrowserConfig::getBool(const char *name, bool defaultValue)
{
    CHBTrace trace(&traceGetBool);
    CHBString defaultText;
    defaultText = defaultValue ? textTrue : textFalse;
    CHBString value;
    ESource source = getValue(name, value, defaultText.c_str());
    if (source == SOURCE_NONE)
        return defaultValue;
    toUpper(value);
    bool result = defaultValue;
    bool known = true;
    if (value == CHBString(textTrue)) {
        result = true;
    } else if (value == CHBString(textOne)) {
        result = true;
    } else if (value == CHBString(textFalse)) {
        result = false;
    } else if (value == CHBString(textZero)) {
        result = false;
    } else {
        known = false;
    }
    if (!known) {
        trace.error(msgUnknownBool, name, defaultText.c_str(), defaultText.c_str(), sourceName(source), value.c_str());
    } else {
    if (trace.isEnabled(64))
        trace.debug(msgGetBool, name, defaultText.c_str(), result ? textTrue : textFalse, sourceName(source));
    return result;
    }
    return result;
}

extern const CHBTraceInfo traceGetInt32 __asm__("d_09cfc9d4");
extern const char formatDecimal[] __asm__("d_096588a0");
extern const char formatHex[] __asm__("d_096588c8");
extern const char msgGetDecimal[] __asm__("s_096588a4");
extern const char msgGetHex[] __asm__("s_096588cc");
extern const char msgUnknownInt32[] __asm__("s_096588f4");

int CBrowserConfig::getInt32(const char *name, int defaultValue)
{
    CHBTrace trace(&traceGetInt32);
    CHBString defaultText;
    defaultText.format(formatDecimal, defaultValue);
    CHBString value;
    ESource source = getValue(name, value, defaultText.c_str());
    if (source == SOURCE_NONE)
        return defaultValue;
    int number;
    if (sscanf(value.c_str(), formatDecimal, &number) == 1) {
        if (trace.isEnabled(64))
            trace.debug(msgGetDecimal, name, defaultValue, number, sourceName(source));
        return number;
    }
    if (sscanf(value.c_str(), formatHex, &number) == 1) {
        if (trace.isEnabled(64))
            trace.debug(msgGetHex, name, defaultValue, number, sourceName(source));
        return number;
    }
    number = 0;
    if (trace.isEnabled(64))
        trace.debug(msgUnknownInt32, name, defaultValue, number, sourceName(source), defaultText.c_str());
    return number;
}

extern const char msgGetString[] __asm__("s_09658930");

CHBString CBrowserConfig::getString(const char *name, const char *defaultValue)
{
    CHBTrace trace(&traceGetValue);
    CHBString value;
    ESource source = getValue(name, value, defaultValue);
    if (source == SOURCE_NONE)
        return CHBString(defaultValue);
    if (trace.isEnabled(64))
        trace.debug(msgGetString, name, defaultValue, value.c_str(), sourceName(source));
    return value;
}

extern const CHBTraceInfo traceReadFromFile __asm__("d_09cfc9ec");
extern const char textRead[] __asm__("d_096589d8");
extern const char textComment[] __asm__("d_09658a28");
extern const char textEqual[] __asm__("d_09658a2c");
extern const char keyImport[] __asm__("s_09658a98");
extern const char textReplaced[] __asm__("s_09658aa8");
extern const char textStored[] __asm__("s_09658ab4");
extern const char msgReadFromFile[] __asm__("s_0965895c");
extern const char msgNestedTooDeep[] __asm__("s_09658978");
extern const char msgNoFile[] __asm__("s_096589b4");
extern const char msgNotOpened[] __asm__("s_096589dc");
extern const char msgOpened[] __asm__("s_09658a08");
extern const char msgNoEqual[] __asm__("s_09658a30");
extern const char msgNoKey[] __asm__("s_09658a64");
extern const char msgStored[] __asm__("s_09658abc");

bool CBrowserConfig::readFromFile(const char *fileName, int level)
{
    CHBTrace trace(&traceReadFromFile);
    trace.info(msgReadFromFile, fileName, level);
    if (level > 3) {
        trace.error(msgNestedTooDeep, 3);
        return false;
    }
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    if (fileName == 0) {
        trace.info(msgNoFile);
        return false;
    }
    CFile *file = fopen(fileName, textRead);
    if (file == 0) {
        trace.error(msgNotOpened, fileName);
        return false;
    }
    trace.info(msgOpened, fileName);
    CHBString comment(textComment);
    CHBString equal(textEqual);
    int line = -1;
    while (fgets(buffer, sizeof(buffer), file)) {
        CHBString text(buffer, strlen(buffer));
        line++;
        text = trim(text);
        if (text.find(comment) == text.begin())
            continue;
        if (text.find(comment) != text.end())
            text = leftOf(text, text.find(comment));
        if (text.find(equal) == text.end()) {
            trace.warning(msgNoEqual, line, equal.c_str(), text.c_str());
            continue;
        }
        CHBString key = leftOf(text, text.find(equal));
        key = trim(key);
        if (key.length() == 0) {
            trace.warning(msgNoKey, line, text.c_str());
            continue;
        }
        CHBStringIterator position = text.find(equal);
        position++;
        CHBString value = text.mid(position);
        value = trim(value);
        if (key == CHBString(keyImport)) {
            readFromFile(value.c_str(), level++);
        } else {
            m_values.set(key, value);
            if (trace.isEnabled(64))
                trace.debug(msgStored, line, key.c_str(), value.c_str(),
                            m_values.find(key) > -1 ? textReplaced : textStored);
        }
    }
    fclose(file);
    return true;
}
