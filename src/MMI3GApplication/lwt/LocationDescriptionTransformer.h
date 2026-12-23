#ifndef LOCATIONDESCRIPTIONTRANSFORMER_H
#define LOCATIONDESCRIPTIONTRANSFORMER_H

#pragma interface

#include "lwtPosition.h"

class CLocationText {
public:
    CLocationText();
    virtual const char *getText() const;
    CLocationText &operator=(const CLocationText &other) __asm__("FUN_08e7caf8");
    CLocationText &assign(const char *text) __asm__("FUN_08e7cb70");

private:
    char m_text[256];
    unsigned m_length;

public:
    int isEmpty() const __asm__("FUN_082f8b68");
};

struct SLocationCode;

void initCode(SLocationCode *code) __asm__("FUN_08edda90");

struct SLocationCode {
    enum { TypeNone = 0, TypeRoad = 2 };

    SLocationCode() { initCode(this); }

    short m_type;
    unsigned short m_kind;
    int m_4[2];
    char m_name[32];
    int m_values[5];

    int getNumber() const { return m_type == TypeRoad ? m_values[0] : -1; }
    int hasNumber() const { return m_type == TypeRoad && m_values[0] > 0; }
};

struct SLocationDescription {
    enum { DefaultRadius = 5000 };
    enum { KindRoad = 2, KindCity = 3, KindJunction = 4, KindHouse = 5, KindPosition = 16, KindCoordinates = 124 };

    SLocationDescription(int country, int isTarget);
    const CLocationText &getName() const { return m_name; }

    int m_country;
    SLocationCode m_code;
    int m_radius;
    SLwtPosition m_position;
    SLwtPosition m_from;
    SLwtPosition m_to;
    CLocationText m_name;
    int m_kind;
    int m_isTarget;
};

class CLimItemText {
public:
    CLimItemText();
    const char *getText() const __asm__("FUN_08e9d294");
    const CLocationText &getValue() const __asm__("FUN_0820ed3a");

private:
    int m_values[66];
};

class CLimItemPosition {
public:
    CLimItemPosition();
    int *getPoint() __asm__("FUN_0820e334");

private:
    int m_longitude;
    int m_latitude;
};

class CLimItemNumber {
public:
    CLimItemNumber();
    const int &getValue() const __asm__("FUN_08e9eab8");

private:
    int m_value;
};

class CLimItem {
public:
    int getType(int *type) const __asm__("FUN_08e9f1c4");
    int getText(CLimItemText *text) const __asm__("FUN_08e9fd60");
    int getNumber(CLimItemNumber *number) const __asm__("FUN_08e9ff34");
    int getPosition(CLimItemPosition *position) const __asm__("FUN_08ea0100");
};

class CLocationItemReader {
public:
    enum { ItemName = 3, ItemCode = 121, ItemRadius = 123, ItemPosition = 124 };

    CLocationItemReader(SLocationDescription *description, int radius);
    void read(const CLimItem *item) __asm__("FUN_08f28c30");

private:
    SLocationDescription *m_description;
};

struct SPlaceInclusion {
    int m_values[11];
    char m_name[224];
};

struct SPlaceInclusions {
    short m_amount;
    SPlaceInclusion m_entries[11];
    int m_reserved[8];

    const char *getName(int index) const { return m_entries[index].m_name; }
};

class CLimItems;
class CLocationDescription;

class LocationDescriptionTransformer {
public:
    void transform(const CLimItems &items, CLocationDescription *result) __asm__("FUN_08f29688");
    static void getNidsAtPosition(const SLocationDescription *description, int *country, unsigned *town, unsigned *street, unsigned *way) __asm__("FUN_08f29064");
    int calcRefineByInclusion(char *buffer, int size, const SPlaceInclusions *inclusions) __asm__("FUN_08f28b38");

private:
    SLocationDescription m_description;
};

class CNameAliases {
public:
    void setName(const unsigned &name) __asm__("FUN_08f28a64");
    int getFirst(unsigned *name) __asm__("FUN_08f289cc");
    int getNext(unsigned *name) __asm__("FUN_08f28a18");

private:
    unsigned m_name;
    unsigned m_current;
};

class CNameFilter {
public:
    int isMatching(const unsigned *name) const __asm__("FUN_08211c60");
};

class CAliasByLanguage {
public:
    enum { AnyLanguage = -1, NoCosts = 0x7fffffff };

    CAliasByLanguage();
    void setLanguage(int language) __asm__("FUN_08f288f2");
    int findBest(unsigned *name, int *costs) __asm__("FUN_08f28ef8");
    int find(unsigned *name, int *costs) __asm__("FUN_08f28e54");
    int getCosts(const unsigned &name) const __asm__("FUN_08f28904");

    int m_language;
    CNameAliases m_aliases;

private:
    int m_costs;
    CNameFilter m_filter;
};

class CAliasByText {
public:
    enum { CostsEqual = 0, CostsRefined = 1, CostsDifferent = 2 };

    CAliasByText();
    void setText(const char *text) __asm__("FUN_08f2881e");
    void setRefinement(const char *refinement) __asm__("FUN_08f28830");
    int findCosts(int *costs) __asm__("FUN_08f28fc0");
    int find(unsigned *name, int *costs) __asm__("FUN_08f28f20");
    int getCosts(const unsigned &name) const __asm__("FUN_08f2885c");

    const char *m_text;
    const char *m_refinement;
    int m_refinementLength;
    CNameAliases m_aliases;

private:
    int m_costs;
    CNameFilter m_filter;
};

#endif
