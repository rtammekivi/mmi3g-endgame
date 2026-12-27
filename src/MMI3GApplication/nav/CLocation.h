#ifndef CLOCATION_H
#define CLOCATION_H

#pragma interface
#include "CHBString.h"

class CNavPosition;
class CLocationElement;
struct CTransformDescription;

class CLocation {
public:
    CLocation();
    CLocation(const CLocation &other);
    ~CLocation();
    CLocation &operator=(const CLocation &other) __asm__("FUN_0834498c");
    void set(int field, const CHBString &value) __asm__("FUN_08344208");
    int count() const __asm__("FUN_083417e8");
    int indexOf(int element) const __asm__("FUN_083434e8");
    int contains(int element) const __asm__("FUN_08343500");
    void setText(int field, const CHBString &text) __asm__("FUN_08343cbc");
    void setZipCode(const CHBString &zipCode) __asm__("FUN_083442c4");
    void setStreet(const CHBString &street) __asm__("FUN_083442f4");
    void setTown(const CHBString &town) __asm__("FUN_0834430c");
    void setCountry(const CHBString &country) __asm__("FUN_08344324");
    int has(int field) const __asm__("FUN_0834351c");
    const CLocationElement &element(int index) const __asm__("FUN_08343ba4");
    void insert(int index, const CLocationElement &element) __asm__("FUN_083443f0");
    void insert(int index, int field, const CHBString &text) __asm__("FUN_08344478");
    void remove(int field) __asm__("FUN_08344734");
    int position(int field, CNavPosition &position) const __asm__("FUN_0834393c");
    const CHBString &name(CHBString &name) const __asm__("FUN_08343ad4");
    int countryAbbreviation(CHBString &abbreviation) const __asm__("FUN_08343838");
    int town(CHBString &town) const __asm__("FUN_08343b40");
    int find(int field, CLocationElement &element) const __asm__("FUN_083438d0");
    void describe(CTransformDescription &description) const __asm__("FUN_085d07b8");
    int country(CHBString &country) const __asm__("FUN_08343b70");
    CHBString toString() const __asm__("FUN_083431e0");

private:
    int m_0[8];
};

#endif
