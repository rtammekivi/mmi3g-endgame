#ifndef CADBSPELLER_H
#define CADBSPELLER_H

#include "CADBSpellerBase.h"
#include "CAddressbookQueries.h"

#pragma interface

class CADBSpellerListener {
public:
    virtual void spellerResult(int &cta, const int &error, const CAddressbookListEntries &entries,
                               const int &totalHits, const CHBString &validCharacters, const CHBString &prefix,
                               const int &reserved);
    virtual int language();
};

class CStringList {
public:
    CStringList();
    ~CStringList();
    int count() const { return m_count; }
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &item) __asm__("FUN_08064d54");
    void removeLast() __asm__("FUN_080e3b3c");
    const CHBString &last() const __asm__("FUN_080e4a84");

private:
    int m_count;
    int m_4[3];
};

class CADBSpeller : public CADBSpellerBase {
public:
    CADBSpeller(CADBSpellerListener *listener, const int &cta);
    virtual ~CADBSpeller();
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_088851fc");
    virtual void notifyAboutSpellerResult(int error) __asm__("FUN_08885f74");
    virtual void requestStartSpeller(const EViewType &viewType, const int &listSize) __asm__("FUN_08885464");
    virtual void requestSpellerAddChars(const CHBString &characters) __asm__("FUN_0888600c");
    virtual void requestSpellerRemoveChar() __asm__("FUN_088852cc");

private:
    unsigned commonLength(const CHBString &a, const CHBString &b) __asm__("FUN_08884e1c");
    void windowSpellerChanged() __asm__("FUN_088850d0");
    CHBString languageOf(int viewType) __asm__("FUN_08885228");
    void getSpellerList() __asm__("FUN_08885af0");
    void addNextCharacter() __asm__("FUN_08885d04");

    CHBDmsSqlClient *m_dms;
    CADBSpellerListener *m_listener;
    int m_cta;
    CAddressbookQueries m_firstCharacterQueries;
    CAddressbookQueries m_likeQueries;
    CAddressbookQueries m_viewQueries;
    CAddressbookQueries m_listQueries;
    EViewType m_viewType;
    CHBString m_input;
    CStringList m_history;
    CHBDmsSqlView *m_windowView;
    CHBDmsSqlView *m_countView;
    int m_listSize;
    CAddressbookListEntry m_entry;
    CAddressbookListEntries m_window;
    int m_busy;
    int m_shownLength;
    CHBString m_pending;
};

#endif
