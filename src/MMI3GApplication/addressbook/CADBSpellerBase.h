#ifndef CADBSPELLERBASE_H
#define CADBSPELLERBASE_H

#include "CHBDmsSqlClient.h"

#pragma interface

class CADBSpellerResult {
public:
    CADBSpellerResult();
    virtual ~CADBSpellerResult();
    void clear() __asm__("FUN_08889f94");
    void setValidCharacters(const CHBString &characters) __asm__("FUN_08889ff8");
    const CHBString &text() const __asm__("FUN_0888a05a");
    const CHBString &validCharacters() const __asm__("FUN_0888a06c");
    long long hits() const __asm__("FUN_0888a07e");
    int totalHits(int filtered) const __asm__("FUN_0888a090");

private:
    CHBString m_text;
    CHBString m_validCharacters;
    CHBString m_12;
    long long m_hits;
    int m_totalHits;
    int m_filteredHits;
};

class CADBSpellerBase : public CHBDmsSqlClientListener {
public:
    CADBSpellerBase();
    virtual ~CADBSpellerBase();
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_08889d04");
    virtual void notifyAboutSpellerResult(int error);
    void request(const CHBString &firstCharacterQuery, const CHBString &likeQuery, const CHBString &language,
                 const CHBString &input) __asm__("FUN_08889dac");

protected:
    CADBSpellerResult m_result;

private:
    enum { NoRequest, FirstCharacterRequest, LikeRequest, CountRequest };

    void firstCharactersChanged() __asm__("FUN_08889abc");
    void likeChanged() __asm__("FUN_08888ffc");
    void countChanged() __asm__("FUN_08889380");
    void convertCase(CHBString &text) __asm__("FUN_08889324");
    CHBVariantListBuilder likeArguments() __asm__("FUN_08889940");

    CHBDmsSqlClient *m_client;
    CHBDmsSqlView *m_view;
    CHBString m_likeQuery;
    CHBString m_language;
    CHBString m_input;
    int m_case;
    int m_requestKind;
};

void normalizeInitial(CHBString &text) __asm__("FUN_08889210");
void toUpperCase(CHBString &text) __asm__("FUN_08c79a20");
void toLowerCase(CHBString &text) __asm__("FUN_08c79a3c");

#endif
