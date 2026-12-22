#ifndef CHBICUCOLLATOR_H
#define CHBICUCOLLATOR_H

#pragma interface

#include "CHBString.h"

typedef signed char UBool;
typedef unsigned short UChar;
typedef int UErrorCode;

extern "C" UChar *u_strFromUTF8_3_5(UChar *target, int capacity, int *length, const char *source, int sourceLength, UErrorCode *status);

namespace icu_3_5 {

class Locale {
public:
    Locale(const char *language, const char *country, const char *variant, const char *keywords);
    virtual ~Locale();
    const char *getLanguage() const { return m_language; }
    const char *getName() const { return m_fullName; }
    UBool isBogus() const { return m_isBogus; }

private:
    char m_language[12];
    char m_script[6];
    char m_country[4];
    int m_variantBegin;
    char *m_fullName;
    char m_fullNameBuffer[112];
    char *m_baseName;
    UBool m_isBogus;
};

class Collator {
public:
    static Collator *createInstance(const Locale &locale, UErrorCode &status);
    virtual ~Collator();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual Collator *clone() const;
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual int compare(const UChar *source, int sourceLength, const UChar *target, int targetLength, UErrorCode &status) const;
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual const Locale getLocale(int type, UErrorCode &status) const;
    virtual void c16();
    virtual void setStrength(int strength);
};

}

class CHBCollatorReference {
public:
    ~CHBCollatorReference();
    void release() __asm__("FUN_08c7911c");

private:
    unsigned m_count;
    icu_3_5::Collator *m_collator;
};

class CHBSharedCollator {
public:
    CHBSharedCollator(icu_3_5::Collator *collator) __asm__("FUN_08c78c10");
    ~CHBSharedCollator();
    CHBSharedCollator &operator=(icu_3_5::Collator *collator) __asm__("FUN_08c79174");
    icu_3_5::Collator *get() const __asm__("FUN_08c78c64");

private:
    CHBCollatorReference *m_reference;
};

class CHBCollator {
public:
    CHBCollator(const CHBString &dataFile, const CHBString &language, const CHBString &country, int strength);
    virtual ~CHBCollator();
    virtual int compare(const CHBString &first, const CHBString &second) = 0;
    virtual int compare(const CHBString &first, const CHBString &second, int strength) = 0;
    virtual int compare(const CHBString &first, const CHBString &second, int strength, const CHBString &language, const CHBString &country) = 0;
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize) = 0;
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength) = 0;
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength, const CHBString &language, const CHBString &country) = 0;
    virtual const CHBString &language();
    virtual const CHBString &country();
    virtual int setLocale(const CHBString &language, const CHBString &country) = 0;
    virtual void setStrength(int strength) = 0;
    virtual int strength();

protected:
    CHBString m_dataFile;
    CHBString m_language;
    CHBString m_defaultLanguage;
    CHBString m_country;
    CHBString m_defaultCountry;
    int m_strength;
};

class CHBIcuCollator : public CHBCollator {
public:
    CHBIcuCollator(const CHBString &dataFile, const CHBString &language, const CHBString &country, int strength);
    virtual ~CHBIcuCollator();
    virtual int compare(const CHBString &first, const CHBString &second) __asm__("FUN_08c78cd0");
    virtual int compare(const CHBString &first, const CHBString &second, int strength) __asm__("FUN_08c78f1c");
    virtual int compare(const CHBString &first, const CHBString &second, int strength, const CHBString &language, const CHBString &country) __asm__("FUN_08c78fc8");
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize) __asm__("FUN_08c78c88");
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength) __asm__("FUN_08c78e50");
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, int strength, const CHBString &language, const CHBString &country) __asm__("FUN_08c78d0c");
    virtual int setLocale(const CHBString &language, const CHBString &country) __asm__("FUN_08c791dc");
    virtual void setStrength(int strength) __asm__("FUN_08c7929c");
    virtual int compare(const CHBString &first, const CHBString &second, icu_3_5::Collator *collator) __asm__("FUN_08c7863c");
    virtual int compare(const char *first, unsigned firstSize, const char *second, unsigned secondSize, icu_3_5::Collator *collator) __asm__("FUN_08c78828");

private:
    void initialize() __asm__("FUN_08c79328");
    static void loadData(const CHBString &dataFile) __asm__("FUN_08c78574");
    void applyStrength(int strength, icu_3_5::Collator *collator) __asm__("FUN_08c78604");
    icu_3_5::Collator *createCollator(const CHBString &language, const CHBString &country) __asm__("FUN_08c789f4");

    CHBSharedCollator m_collator;
    static int s_dataLoaded __asm__("d_09a583c0");
};

#endif
