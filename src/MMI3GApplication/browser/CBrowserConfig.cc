/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 sscanf=0x0804b4d8 getenv=0x08049494 */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" char *getenv(const char *);
extern "C" int sscanf(const char *, const char *, ...);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void toUpper(CHBString &text) __asm__("FUN_08c79a3c");

class CStringMap {
public:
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
