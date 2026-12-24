#ifndef CLWTLANGUAGELIST_H
#define CLWTLANGUAGELIST_H

#pragma interface

class CISLitSearchPool;

class CLwtLanguageList {
public:
    enum { LanguageAmount = 6, LanguageSize = 8 };

    CLwtLanguageList();
    virtual ~CLwtLanguageList();
    void load(const char *text, CISLitSearchPool *pool, void *source) __asm__("FUN_09389d00");
    unsigned getAmount() const __asm__("FUN_09389cd0");
    const char *getLanguage(unsigned index) const __asm__("FUN_09389ce0");

private:
    unsigned m_amount;
    char m_languages[LanguageAmount][LanguageSize];
};

#endif
