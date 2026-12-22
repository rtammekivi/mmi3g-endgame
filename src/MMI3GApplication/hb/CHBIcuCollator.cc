/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 u_strFromUTF8_3_5=0x08049ad0 _ZN7icu_3_56LocaleC1EPKcS2_S2_S2_=0x0804adbc _ZN7icu_3_56LocaleD1Ev=0x0804ba50 _ZN7icu_3_58Collator14createInstanceERKNS_6LocaleERi=0x0804a2b0 stricmp=0x0804a764 getenv=0x08049494 _ZN11CHBCollatorC2ERK9CHBStringS2_S2_i=0x08c79860 _ZN17CHBSharedCollatorC1EPN7icu_3_58CollatorE=0x08c78c10 _ZTV14CHBIcuCollator=0x098063f8 _ZN14CHBIcuCollatorC1ERK9CHBStringS2_S2_i=0x08c79710 _ZN14CHBIcuCollatorC2ERK9CHBStringS2_S2_i=0x08c796cc _ZN20CHBCollatorReferenceD1Ev=0x08c790f0 _ZdlPv=0x0807e414 atomic_sub_value=0x0804aac8 */
#include "CHBIcuCollator.h"
#include "CHBTrace.h"

using namespace icu_3_5;

extern "C" int stricmp(const char *a, const char *b);
extern "C" char *getenv(const char *name);
extern "C" unsigned atomic_sub_value(volatile unsigned *location, unsigned value);

extern const CHBTraceInfo traceCompare __asm__("d_09d0ad90");
extern const CHBTraceInfo traceCreate __asm__("d_09d0ad78");
extern const CHBTraceInfo traceSetLocale __asm__("d_09d0ad84");
extern const CHBTraceInfo traceInitialize __asm__("d_09d0ad9c");
extern const char msgConvertFailed[] __asm__("s_0980643c");
extern const char msgConvertErrors[] __asm__("s_098064ac");
extern const char msgCompareFailed[] __asm__("s_09806554");
extern const char msgNoLocale[] __asm__("s_098065f4");
extern const char msgBogusLocale[] __asm__("s_09806610");
extern const char separator[] __asm__("s_09806674");
extern const char msgUnknownLocale[] __asm__("s_09806678");
extern const char msgOtherLocale[] __asm__("s_0980670c");
extern const char msgCreateFailed[] __asm__("s_09806788");
extern const char dataFileVariable[] __asm__("s_0980681c");
extern const char msgNoDataFile[] __asm__("s_0980682c");
extern const char msgDefaultLocale[] __asm__("s_098068a8");
extern const char msgNoDefaultLocale[] __asm__("s_09806914");
extern const char msgNoCollator[] __asm__("s_09806940");
extern const char msgOpenFailed[] __asm__("s_0980695c");
extern const char msgWrongVersion[] __asm__("s_09806990");
extern const char msgUsingDefault[] __asm__("s_098069c4");
extern const char msgUsingFallback[] __asm__("s_098069dc");
extern const char msgMissingResource[] __asm__("s_098069f8");

enum {
    U_USING_FALLBACK_WARNING = -128,
    U_USING_DEFAULT_WARNING = -127,
    U_ZERO_ERROR = 0,
    U_MISSING_RESOURCE_ERROR = 2,
    U_FILE_ACCESS_ERROR = 4,
    ULOC_VALID_LOCALE = 1,
    BUFFER_SIZE = 128
};

struct CHBStringHeader {
    int m_references;
    int m_capacity;
    char m_8[9];
};

inline int capacityOf(const CHBString &string)
{
    return ((const CHBStringHeader *)(string.c_str() - 17))->m_capacity;
}

inline UBool isFailure(UErrorCode status)
{
    return (UBool)(status > U_ZERO_ERROR);
}

inline int isMissing(const void *a, const void *b)
{
    return !a || !b;
}

int CHBIcuCollator::compare(const CHBString &first, const CHBString &second, Collator *collator)
{
    int result = 0;
    CHBTrace trace(&traceCompare);
    if (collator) {
        bool firstAllocated = false;
        bool secondAllocated = false;
        int firstLength = 0;
        int secondLength = 0;
        UChar firstBuffer[BUFFER_SIZE];
        UChar secondBuffer[BUFFER_SIZE];
        UChar *firstText = firstBuffer;
        UChar *secondText = secondBuffer;
        int firstSize = capacityOf(first);
        int secondSize = capacityOf(second);
        if (firstSize > BUFFER_SIZE - 1) {
            firstText = new UChar[firstSize + 1];
            firstAllocated = true;
        }
        if (secondSize > BUFFER_SIZE - 1) {
            secondText = new UChar[secondSize + 1];
            secondAllocated = true;
        }
        UErrorCode firstStatus = U_ZERO_ERROR;
        UErrorCode secondStatus = U_ZERO_ERROR;
        UErrorCode status = U_ZERO_ERROR;
        UChar *firstResult = u_strFromUTF8_3_5(firstText, firstSize, &firstLength, first.c_str(), firstSize, &firstStatus);
        UChar *secondResult = u_strFromUTF8_3_5(secondText, secondSize, &secondLength, second.c_str(), secondSize, &secondStatus);
        if (isMissing(firstResult, secondResult) || isFailure(firstStatus) || isFailure(secondStatus)) {
            trace.error(msgConvertFailed, first.c_str(), second.c_str());
            trace.error(msgConvertErrors, firstStatus, secondStatus);
        }
        result = collator->compare(firstText, firstLength, secondText, secondLength, status);
        if (isFailure(status))
            trace.error(msgCompareFailed, status);
        if (firstAllocated && firstText)
            delete[] firstText;
        if (secondAllocated && secondText)
            delete[] secondText;
    }
    return result;
}

int CHBIcuCollator::compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, Collator *collator)
{
    int result = 0;
    CHBTrace trace(&traceCompare);
    if (collator) {
        bool firstAllocated = false;
        bool secondAllocated = false;
        int firstLength = 0;
        int secondLength = 0;
        UChar firstBuffer[BUFFER_SIZE];
        UChar secondBuffer[BUFFER_SIZE];
        UChar *firstText = firstBuffer;
        UChar *secondText = secondBuffer;
        if (firstSize > BUFFER_SIZE - 1) {
            firstText = new UChar[firstSize + 1];
            firstAllocated = true;
        }
        if (secondSize > BUFFER_SIZE - 1) {
            secondText = new UChar[secondSize + 1];
            secondAllocated = true;
        }
        UErrorCode firstStatus = U_ZERO_ERROR;
        UErrorCode secondStatus = U_ZERO_ERROR;
        UErrorCode status = U_ZERO_ERROR;
        UChar *firstResult = u_strFromUTF8_3_5(firstText, firstSize, &firstLength, first, firstSize, &firstStatus);
        UChar *secondResult = u_strFromUTF8_3_5(secondText, secondSize, &secondLength, second, secondSize, &secondStatus);
        if (isMissing(firstResult, secondResult) || isFailure(firstStatus) || isFailure(secondStatus)) {
            trace.error(msgConvertFailed, first, second);
            trace.error(msgConvertErrors, firstStatus, secondStatus);
        }
        result = collator->compare(firstText, firstLength, secondText, secondLength, status);
        if (isFailure(status))
            trace.error(msgCompareFailed, status);
        if (firstAllocated && firstText)
            delete[] firstText;
        if (secondAllocated && secondText)
            delete[] secondText;
    }
    return result;
}

Collator *CHBIcuCollator::createCollator(const CHBString &language, const CHBString &country)
{
    CHBTrace trace(&traceCreate);
    Locale *locale = new Locale(language.c_str(), country.c_str(), 0, 0);
    if (!locale) {
        trace.error(msgNoLocale);
        return 0;
    }
    if (locale->isBogus()) {
        trace.info(msgBogusLocale);
        delete locale;
        return 0;
    }
    {
        CHBString name(language);
        name.append(separator);
        name.append(country);
        if (stricmp(name.c_str(), locale->getName())) {
            trace.info(msgUnknownLocale, language.c_str(), country.c_str());
            delete locale;
            return 0;
        }
    }
    UErrorCode status = U_ZERO_ERROR;
    Collator *collator = Collator::createInstance(*locale, status);
    if (!isFailure(status) && status != U_ZERO_ERROR) {
        UErrorCode localeStatus = U_ZERO_ERROR;
        const Locale used = collator->getLocale(ULOC_VALID_LOCALE, localeStatus);
        if (locale != &used && stricmp(used.getLanguage(), locale->getLanguage())) {
            trace.info(msgOtherLocale, used.getLanguage(), locale->getLanguage());
            delete collator;
            delete locale;
            return 0;
        }
    }
    delete locale;
    if (isFailure(status)) {
        trace.info(msgCreateFailed, status);
        delete collator;
    } else
        return collator;
    return 0;
}

int CHBIcuCollator::compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize)
{
    Collator *collator = m_collator.get();
    return compare(first, firstSize, second, secondSize, collator);
}

int CHBIcuCollator::compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength, const CHBString &language, const CHBString &country)
{
    int result = 0;
    if (language == m_language && m_country == country && m_strength == strength) {
        Collator *collator = m_collator.get();
        result = compare(first, firstSize, second, secondSize, collator);
    } else {
        Collator *collator;
        if (language != m_language || m_country != country) {
            collator = createCollator(language, country);
            if (collator) {
                applyStrength(strength, collator);
                result = compare(first, firstSize, second, secondSize, collator);
            }
        } else {
            collator = m_collator.get() ? m_collator.get()->clone() : createCollator(language, country);
            if (collator) {
                applyStrength(strength, collator);
                result = compare(first, firstSize, second, secondSize, collator);
            }
        }
        delete collator;
    }
    return result;
}

int CHBIcuCollator::compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength)
{
    int result = 0;
    if (strength != m_strength) {
        Collator *collator = m_collator.get() ? m_collator.get()->clone() : createCollator(m_language, m_country);
        if (collator) {
            applyStrength(strength, collator);
            result = compare(first, firstSize, second, secondSize, collator);
            delete collator;
        }
    } else {
        Collator *collator = m_collator.get();
        result = compare(first, firstSize, second, secondSize, collator);
    }
    return result;
}

int CHBIcuCollator::compare(const CHBString &first, const CHBString &second, int strength)
{
    int result = 0;
    if (strength != m_strength) {
        Collator *collator = m_collator.get() ? m_collator.get()->clone() : createCollator(m_language, m_country);
        if (collator) {
            applyStrength(strength, collator);
            result = compare(first, second, collator);
            delete collator;
        }
    } else
        result = compare(first, second);
    return result;
}

int CHBIcuCollator::compare(const CHBString &first, const CHBString &second, int strength, const CHBString &language, const CHBString &country)
{
    int result = 0;
    if (language == m_language && m_country == country && m_strength == strength) {
        Collator *collator = m_collator.get();
        result = compare(first, second, collator);
    } else {
        Collator *collator;
        if (language != m_language || m_country != country) {
            collator = createCollator(language, country);
            if (collator) {
                applyStrength(strength, collator);
                result = compare(first, second, collator);
            }
        } else {
            collator = m_collator.get() ? m_collator.get()->clone() : createCollator(language, country);
            if (collator) {
                applyStrength(strength, collator);
                result = compare(first, second, collator);
            }
        }
        delete collator;
    }
    return result;
}

int CHBIcuCollator::setLocale(const CHBString &language, const CHBString &country)
{
    CHBTrace trace(&traceSetLocale);
    if (language == m_language && m_country == country)
        return 1;
    int result = 0;
    Collator *collator = createCollator(language, country);
    if (collator) {
        m_language = language;
        m_country = country;
        applyStrength(m_strength, collator);
        m_collator = collator;
        result = 1;
    }
    return result;
}

void CHBIcuCollator::initialize()
{
    CHBTrace trace(&traceInitialize);
    if (m_dataFile.isEmpty()) {
        m_dataFile = getenv(dataFileVariable);
        if (m_dataFile.isEmpty()) {
            trace.error(msgNoDataFile);
            return;
        }
    }
    UErrorCode status = U_ZERO_ERROR;
    if (!s_dataLoaded)
        loadData(m_dataFile.c_str());
    if (m_language.isEmpty())
        m_language = m_defaultLanguage;
    if (m_country.isEmpty())
        m_country = m_defaultCountry;
    Locale *locale = new Locale(m_language.c_str(), m_country.c_str(), 0, 0);
    if (!locale || locale->isBogus()) {
        delete locale;
        m_language = m_defaultLanguage;
        m_country = m_defaultCountry;
        locale = new Locale(m_language.c_str(), m_country.c_str(), 0, 0);
        if (!locale) {
            trace.error(msgDefaultLocale, m_language.c_str());
            return;
        }
        if (locale->isBogus()) {
            trace.error(msgNoDefaultLocale);
            delete locale;
            return;
        }
        trace.error(msgDefaultLocale, m_language.c_str());
    }
    m_collator = Collator::createInstance(*locale, status);
    if (!m_collator.get())
        trace.error(msgNoCollator);
    if (isFailure(status))
        trace.error(msgOpenFailed, m_dataFile.c_str());
    if (status == U_FILE_ACCESS_ERROR)
        trace.error(msgWrongVersion);
    if (status == U_USING_DEFAULT_WARNING)
        trace.info(msgUsingDefault);
    if (status == U_USING_FALLBACK_WARNING)
        trace.info(msgUsingFallback);
    if (status == U_MISSING_RESOURCE_ERROR)
        trace.info(msgMissingResource);
    if (isFailure(status) && m_collator.get())
        m_collator = 0;
    else if (m_collator.get()) {
        Collator *collator = m_collator.get();
        applyStrength(m_strength, collator);
    }
    delete locale;
}

CHBIcuCollator::CHBIcuCollator(const CHBString &dataFile, const CHBString &language, const CHBString &country, int strength)
    : CHBCollator(dataFile, language, country, strength), m_collator(0)
{
    initialize();
}

inline int isShared(volatile unsigned &count)
{
    return atomic_sub_value(&count, 1) != 1;
}

void CHBCollatorReference::release()
{
    if (!isShared(m_count)) {
        delete m_collator;
        delete this;
    }
}

void CHBIcuCollator::applyStrength(int strength, Collator *collator)
{
    int value = 3;
    if (strength == 0)
        value = 0;
    else if (strength == 1)
        value = 1;
    else if (strength == 2)
        value = 2;
    if (collator)
        collator->setStrength(value);
}
