#ifndef CLWTLOCATIONDESCRIPTION_H
#define CLWTLOCATIONDESCRIPTION_H

#pragma interface

class CTextValue {
public:
    CTextValue(const char *text);

private:
    char m_text[264];
};

class CPositionItem {
public:
    CPositionItem();
    int *point() __asm__("FUN_0820e334");

private:
    int m_longitude;
    int m_latitude;
};

class CLocationDescription {
public:
    enum {
        TypeCountry = 1,
        TypeStreet = 3,
        TypeHouseNumber = 5,
        TypeCity = 6,
        TypePostalCode = 2,
        TypePositionName = 121,
        TypePosition = 124,
        TypeRefinement = 127,
        TypeCountryCode = 263
    };

    CLocationDescription();
    ~CLocationDescription();
    void clear() __asm__("FUN_0821233c");
    int add(const int &type, const CTextValue &text) __asm__("FUN_08ea10fc");
    int add(const int &type, const CPositionItem &position) __asm__("FUN_08ea135c");
    int getSize() const __asm__("FUN_08ea0cd8");
    int write(char *target, int size) const __asm__("FUN_08ea0d14");

private:
    char m_data[2076];
};

#endif
