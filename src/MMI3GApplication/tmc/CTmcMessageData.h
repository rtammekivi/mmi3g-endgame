#ifndef CTMCMESSAGEDATA_H
#define CTMCMESSAGEDATA_H

#pragma interface

#include "tmcEvents.h"

class CTmcMessageData {
public:
    CTmcMessageData();
    CTmcMessageData(const CTmcMessageData &other);
    CTmcMessageData(int id, int code, int changeCount, int flags, unsigned short country, const CHBString &countryName,
                    const CHBString &roadLetter, const CHBString &roadNumber, const CTmcEventPartList &parts,
                    const CTmcEventPhraseList &phrases, const CTmcQuantifierList &quantifiers,
                    const CTmcStretchList &stretches, const CTmcReceptionInfo &receptionInfo,
                    const CHBString &providerName, int routeId, unsigned short length, unsigned short averageSpeed,
                    int distance, int distanceToEnd, int lastExit);
    ~CTmcMessageData();
    CTmcMessageData &operator=(const CTmcMessageData &other) __asm__("FUN_080d76f4");
    int id() const __asm__("FUN_080f6980");
    int changeCount() const __asm__("FUN_080f6990");
    bool isOnRoute() const __asm__("FUN_080f69a0");
    bool isExtremelyUrgent() const __asm__("FUN_080f69b6");
    bool isUrgent() const __asm__("FUN_080f69cc");
    bool isRouteCalculationAffected() const __asm__("FUN_080f69e2");
    bool isBothDirections() const __asm__("FUN_080f69f8");
    int priority() const __asm__("FUN_080f6a0e");
    int locationTableNumber() const __asm__("FUN_080f6a20");
    int routeId() const __asm__("FUN_080f6a32");
    unsigned short length() const __asm__("FUN_080f6a44");
    unsigned short averageSpeed() const __asm__("FUN_080f6a5a");
    int distance() const __asm__("FUN_080f6a70");
    int distanceToEnd() const __asm__("FUN_080f6a82");
    int lastExit() const __asm__("FUN_080f6a94");
    const CTmcReceptionInfo &receptionInfo() const __asm__("FUN_080f6aa6");
    CHBString providerName() const __asm__("FUN_080f6ab8");
    int countryCode() const __asm__("FUN_080f6ae0");
    unsigned short country() const __asm__("FUN_080f6af4");
    const CHBString &countryName() const __asm__("FUN_080f6b08");
    CHBString roadNumber() const __asm__("FUN_080f6b1c");
    CHBString roadLetter() const __asm__("FUN_080f6b40");
    bool isArea() const __asm__("FUN_080f6b64");
    CHBString receptionInfoToString() const __asm__("FUN_080f6b8c");
    CHBString roadCode() const __asm__("FUN_080f6d3c");
    CHBString otherLocation() const __asm__("FUN_080f6d9c");
    CHBString furtherDirections() const __asm__("FUN_080f6e1c");
    CHBString secondDirection() const __asm__("FUN_080f6edc");
    CHBString endLocation() const __asm__("FUN_080f6f7c");
    CHBString firstDirection() const __asm__("FUN_080f7028");
    CHBString beginLocation() const __asm__("FUN_080f70c8");
    CHBString roadName() const __asm__("FUN_080f7174");
    unsigned roadClass() const __asm__("FUN_080f7200");
    CHBString toString() const __asm__("FUN_080f7314");
    CHBString locationText() const __asm__("FUN_080f7434");
    CHBString quantifiersToString() const __asm__("FUN_080f74cc");
    CHBString stretchesToString() const __asm__("FUN_080f756c");
    CHBString phraseTexts() const __asm__("FUN_080f7608");
    void dump(CTmcStringList &lines) const __asm__("FUN_080f78a4");

private:
    int m_id;
    int m_code;
    int m_changeCount;
    int m_flags;
    unsigned short m_country;
    CHBString m_countryName;
    CHBString m_roadLetter;
    CHBString m_roadNumber;
    CTmcEventPartList m_parts;
    CTmcEventPhraseList m_phrases;
    CTmcQuantifierList m_quantifiers;
    CTmcStretchList m_stretches;
    CTmcReceptionInfo m_receptionInfo;
    int m_routeId;
    unsigned short m_length;
    unsigned short m_averageSpeed;
    int m_distance;
    int m_distanceToEnd;
    int m_lastExit;
    CHBString m_providerName;
};

class CTmcMessageDataList {
public:
    CTmcMessageDataList();
    ~CTmcMessageDataList();
    void append(const CTmcMessageData &data) __asm__("FUN_080d79bc");
    int count() const { return m_count; }
    const CTmcMessageData &operator[](int index) const __asm__("FUN_080d5f10");

private:
    int m_count;
    int m_capacity;
    CTmcMessageData *m_data;
    CTmcMessageData m_default;
};

#endif
