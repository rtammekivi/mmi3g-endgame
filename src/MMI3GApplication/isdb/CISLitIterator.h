#ifndef CISLITITERATOR_H
#define CISLITITERATOR_H

#pragma interface

#include "CISLitReader.h"

struct CISLitTextIndex {
    short m_text;
    short m_element;
    short m_part;
    int m_isFirst;
};

struct CISLitFeature {
    enum { TypeBrand = 22, TypeAddress = 23, TypePhone = 25 };

    short m_type;
    short m_value;
};

struct CISLitIndexKey;

class CISLitIterator : public CISLitBlockReader {
public:
    enum TLitRecordType {
        RecordRange = 5,
        RecordFirstRange = 6,
        RecordLastRange = 7,
        RecordRangeList = 16,
        RecordTree = 24,
        RecordCategories = 32,
        RecordPoiTile = 35,
        RecordFirstText = 36,
        RecordLastText = 37,
        RecordTextGroup = 38,
        RecordCrossing = 48,
        RecordNested = 49,
        RecordCrossingEnd = 50,
        RecordEmpty = 128
    };
    enum {
        TextSize = 120,
        NameSize = 200,
        LocationKindRange = 1,
        LocationKindList = 2,
        EncodingUtf8 = 6,
        TreeUtf8 = 3000
    };

    CISLitIterator();
    void start() __asm__("FUN_08cc7794");
    void startFromPage() __asm__("FUN_08cc77cc");
    void restart() __asm__("FUN_08cc7830");
    void setFeatures(CISLitFeature *features, short maximum) __asm__("FUN_08ccb334");
    void open(const char *text, unsigned blockSize, int block, void *tree, const char *data, const CISLitCursor *cursor) __asm__("FUN_08cc78a8");
    int getEndRecord() const __asm__("FUN_08cce9ec");
    int restoreRange(const CISLitRecordRange *range) __asm__("FUN_08ccac7c");
    void rewind() __asm__("FUN_08cc7930");
    int readList(CISLitLocationList *list, int mode) __asm__("FUN_08cc79bc");
    void formatRanges(CISLitRangeReader *ranges, char *text, unsigned size) __asm__("FUN_08ccb340");
    int getTilePosition(int index, int *x, int *y) __asm__("FUN_08ccafb4");
    int parse() __asm__("FUN_08cc8800");
    int parseNext(const CISLitLocationList *list, int isLast) __asm__("FUN_08cc7b3c");
    int containsNumber(const CISLitLocationList *list, int number, const char *suffix) __asm__("FUN_08ccacb8");
    int containsLocation(const CISLitLocationList *list, int index) const __asm__("FUN_08ccad6c");
    int getRawText(unsigned size, char *text) __asm__("FUN_08ccae70");
    const char *getText() __asm__("FUN_08ccaefc");
    const char *getName() __asm__("FUN_08ccaf60");
    CISLitLocation getTarget() const __asm__("FUN_08ccb090");
    int collectNumbers(const CISLitLocationList *list, int *characters, int amount) __asm__("FUN_08ccadb4");
    const char *getPhone() const __asm__("FUN_08cd1490");
    int hasRanges() const __asm__("FUN_08ccb09c");
    int getLowestNumber() __asm__("FUN_08ccb0d4");
    int getHighestNumber() __asm__("FUN_08ccb10c");
    void collectCharacters(int number, const char *text, int *characters) __asm__("FUN_08ccb144");
    unsigned getSides(int number) __asm__("FUN_08ccb1e0");
    int getFirstRange(unsigned *type, int *low, int *high, const char **side) __asm__("FUN_08ccb284");
    int getNextRange(unsigned *type, int *low, int *high, const char **side) __asm__("FUN_08ccb2dc");
    int expandText(char *text, int *size, int maximum) const __asm__("FUN_08ccfcc0");

    int getRangeText(char *text, unsigned size) __asm__("FUN_08ccb454");
    const CISLitIndexKey *getIndexKey() const __asm__("FUN_08cd1498");

    const char *getData() const { return m_blockHeader.m_text + (unsigned short)m_flagsPoi; }
    bool isTree() const { return m_recordType == RecordTree && m_firstTile == TreeUtf8; }
    int hasRawText() const { return m_rawText && m_rawTextSize; }
    int hasIndex() const { return m_index.m_text >= 0; }
    int isRange() const { return m_recordType == RecordFirstRange || m_recordType == RecordLastRange; }
    int isRangeRecord() const
    {
        if (isRange())
            return 1;
        if (m_recordType == RecordRangeList)
            return 1;
        return m_recordType == RecordRange;
    }
    int hasState() const { return m_state1.m_block >= 0; }
    int getElementRecord() const { return m_recordNumber + m_index.m_element; }
    int getRecordType() const { return m_recordType; }
    int isCrossing() const
    {
        if (m_recordType == RecordCrossing)
            return 1;
        if (m_recordType == RecordNested)
            return 1;
        return m_recordType == RecordCrossingEnd;
    }
    int getNameLength() const { return (unsigned short)m_nameLength; }
    int getElementIndex() const { return m_elementIndex; }
    CISLitLocation getElementStart() const { return m_elementStart; }
    CISLitLocation getNestedStart() const { return m_nestedStart; }
    CISLitLocation getTextStart() const { return m_textStart; }
    CISLitLocation getParentLocation() const { return m_parentLocation; }
    CISLitLocation getGroup() const { return m_groupLocation; }
    CISLitLocation getCountry() const { return m_country; }
    CISLitLocation getCity() const { return m_city; }
    CISLitLocation getDistrict() const { return m_district; }
    CISLitLocation getFirstTarget() const { return m_target; }
    CISLitLocation getCategory() const { return m_category; }
    CISLitLocation getAddress() const { return m_address; }
    CISLitLocation getPhoneText() const { return m_phone; }
    CISLitLocation getPostalCode() const { return m_postalCode; }
    CISLitLocation getHouseNumber() const { return m_houseNumber; }
    CISLitLocation getNextText() const { return m_nextText; }
    CISLitLocation getNextGroup() const { return m_nextGroup; }
    CISLitLocation getPreviousGroup() const { return m_previousGroup; }
    CISLitLocation getNextName() const { return m_nextName; }
    CISLitLocation getPreviousName() const { return m_previousName; }
    CISLitLocation getNameText() const { return m_nameText; }
    CISLitLocation getState() const { return m_state1; }
    CISLitLocation getTargetText() const { return m_targetText; }
    CISLitLocation getFirstChild() const { return m_firstChild; }
    CISLitLocation getLastChild() const { return m_lastChild; }
    CISLitLocation getFirstPoi() const { return m_firstPoi; }
    CISLitLocation getLastPoi() const { return m_lastPoi; }
    CISLitLocation getFirstStreet() const { return m_firstStreet; }
    CISLitLocation getLastStreet() const { return m_lastStreet; }
    CISLitLocation getFirstCity() const { return m_firstCity; }
    CISLitLocation getLastCity() const { return m_lastCity; }
    CISLitLocation getBrand() const { return m_brand; }
    CISLitLocation getTileStart() const { return m_tileStart; }
    int getPoiAmount() const { return m_poiAmount; }
    int getAttributeAmount() const { return m_featureAmount; }
    int getTileWidth() const { return m_tileWidth; }
    int getFirstTile() const { return m_firstTile; }
    int getLastTile() const { return m_lastTile; }
    CISLitLocation getTileEnd() const { return m_tileEnd; }
    CISLitLocation getTileParent() const { return m_tileParent; }
    CISLitLocation getTileChild() const { return m_tileChild; }

    int m_isRestored;
    unsigned m_blockSize;
    void *m_tree;
    int m_recordType;
    int m_recordNumber;
    unsigned short m_recordAmount;
    CISLitReader m_nested;
    CISLitRangeReader m_ranges;
    int m_block;
    CISLitLocation m_textStart;
    int m_textAmount;
    int m_elementAmount;
    CISLitTextIndex m_index;
    CISLitReaderState m_state;
    int m_elementIndex;
    CISLitLocation m_elementStart;
    int m_firstElement;
    CISLitLocation m_parentLocation;
    CISLitLocation m_groupLocation;
    int m_locationKind;
    int m_locationType;
    char m_side1;
    char m_side2;
    CISLitArea m_area;
    CISLitReaderState m_nestedState;
    unsigned short m_nestedIndex;
    CISLitLocation m_nestedStart;
    int m_poiKey;
    int m_lowestValue;
    int m_highestValue;
    CISLitLocation m_country;
    CISLitLocation m_state1;
    CISLitLocation m_city;
    CISLitLocation m_district;
    CISLitLocation m_street;
    CISLitLocation m_crossing;
    short m_nameLength;
    union {
        struct {
            char m_hasName;
            short m_nameFlags;
        };
        char m_name3[4];
    };
    char m_separator;
    short m_flagsPoi;
    short m_flagsStreet;
    short m_flagsCity;
    short m_flagsArea;
    CISLitLocation m_target;
    CISLitLocation m_targetText;
    CISLitLocation m_firstChild;
    CISLitLocation m_lastChild;
    CISLitLocation m_firstPoi;
    CISLitLocation m_lastPoi;
    CISLitLocation m_firstStreet;
    CISLitLocation m_lastStreet;
    CISLitLocation m_firstCity;
    CISLitLocation m_lastCity;
    int m_categoryAmount;
    CISLitLocation m_category;
    CISLitLocation m_brand;
    CISLitLocation m_phone;
    CISLitLocation m_address;
    CISLitLocation m_postalCode;
    CISLitLocation m_houseNumber;
    CISLitLocation m_nextText;
    CISLitLocation m_previousText;
    CISLitLocation m_nextGroup;
    CISLitLocation m_previousGroup;
    CISLitLocation m_nextName;
    CISLitLocation m_previousName;
    CISLitLocation m_nameText;
    short m_side;
    char m_sideText;
    short m_priority;
    char m_isHidden;
    unsigned char m_categoryTypeAmount;
    char m_categoryTypes[4];
    unsigned m_poiAmount;
    int m_tileX;
    int m_tileY;
    int m_tileLevel;
    int m_tileSize;
    CISLitLocation m_tileStart;
    CISLitLocation m_tileEnd;
    CISLitLocation m_tileParent;
    CISLitLocation m_tileChild;
    int m_firstTile;
    int m_lastTile;
    short m_tileAmount;
    char m_tileKind;
    short m_tileWidth;
    unsigned short m_featureAmount;
    CISLitFeature *m_features;
    short m_featureMaximum;
    CISLitArea m_tileArea;
    CISLitArea m_poiArea;
    char m_text[TextSize];
    int m_isTextCompressed;
    char m_number[16];
    char m_name[NameSize];
    int m_isNameCompressed;
    short m_textOffset;
    const char *m_rawText;
    unsigned short m_rawTextSize;
    char m_rawTextEncoding;
};

void resetLitList(CISLitLocationList *list) __asm__("FUN_08cc742c");
int getListIndex(const CISLitLocationList *list, int position) __asm__("FUN_08cc7436");

#endif
