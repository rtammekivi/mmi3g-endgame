/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c */
#include "CHBString.h"

extern const char titleFormat[] __asm__("s_0948bd20");
extern const char titleEnd[] __asm__("s_0948bd04");
extern const char nothing[] __asm__("d_0948bd08");
extern const char validDestination[] __asm__("s_0948bd0c");
extern const char codeFormat[] __asm__("s_0948bd2c");
extern const char distanceFormat[] __asm__("s_0948bd34");
extern const char angleFormat[] __asm__("s_0948bd3c");
extern const char radiusFormat[] __asm__("s_0948bd44");
extern const char wgsFormat[] __asm__("s_0948bd4c");
extern const char geoIndexFormat[] __asm__("s_0948bd54");
extern const char countryFormat[] __asm__("s_0948bd64");
extern const char zipTownFormat[] __asm__("s_0948bd80");
extern const char streetFormat[] __asm__("s_0948bd90");
extern const char internalIdFormat[] __asm__("s_0948bd9c");
extern const char officialIdFormat[] __asm__("s_0948bda4");
extern const char categoryFormat[] __asm__("s_0948bdac");

class CGCoordinates {
public:
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
    CHBString toString() const __asm__("FUN_08340560");
    bool operator==(const CGCoordinates &coordinates) const __asm__("FUN_08340448");
    CGCoordinates &operator=(const CGCoordinates &coordinates) __asm__("FUN_08340678");

private:
    int m_longitude;
    int m_latitude;
};

class CGAddressListEntry {
public:
    CHBString toString() const __asm__("FUN_0833cb38");
    CGAddressListEntry &operator=(const CGAddressListEntry &entry) __asm__("FUN_0833cd9c");
    bool operator==(const CGAddressListEntry &entry) const __asm__("FUN_0833ce34");

private:
    CHBString m_title;
    int m_isDestinationValid;
    int m_isTitleComplete;
    int m_distance;
    int m_angle;
    int m_radius;
    int m_code;
    int m_hasGeoIndex;
    int m_geoIndex;
    CGCoordinates m_coordinates;
    CHBString m_country;
    CHBString m_zipTown;
    int m_internalId;
    CHBString m_officialId;
    CHBString m_street;
    int m_category;
};

CHBString CGAddressListEntry::toString() const
{
    CHBString text;
    text.format(titleFormat, m_title.c_str(), m_isTitleComplete ? titleEnd : nothing,
                m_isDestinationValid ? validDestination : nothing);
    if (m_code) {
        CHBString part;
        part.format(codeFormat, m_code);
        text += part;
    }
    if (m_distance) {
        CHBString part;
        part.format(distanceFormat, m_distance);
        text += part;
    }
    if (m_angle) {
        CHBString part;
        part.format(angleFormat, m_angle);
        text += part;
    }
    if (m_radius) {
        CHBString part;
        part.format(radiusFormat, m_radius);
        text += part;
    }
    if (m_coordinates.latitude() || m_coordinates.longitude()) {
        CHBString part;
        part.format(wgsFormat, m_coordinates.toString().c_str());
        text += part;
    }
    if (m_hasGeoIndex) {
        CHBString part;
        part.format(geoIndexFormat, m_geoIndex);
        text += part;
    }
    if (!m_country.isEmpty()) {
        CHBString part;
        part.format(countryFormat, m_country.c_str());
        text += part;
    }
    if (!m_zipTown.isEmpty()) {
        CHBString part;
        part.format(zipTownFormat, m_zipTown.c_str());
        text += part;
    }
    if (!m_street.isEmpty()) {
        CHBString part;
        part.format(streetFormat, m_street.c_str());
        text += part;
    }
    if (m_internalId) {
        CHBString part;
        part.format(internalIdFormat, m_internalId);
        text += part;
    }
    if (!m_officialId.isEmpty()) {
        CHBString part;
        part.format(officialIdFormat, m_officialId.c_str());
        text += part;
    }
    if (m_category) {
        CHBString part;
        part.format(categoryFormat, m_category);
        text += part;
    }
    return text;
}

CGAddressListEntry &CGAddressListEntry::operator=(const CGAddressListEntry &entry)
{
    if (this != &entry) {
        m_title = entry.m_title;
        m_isDestinationValid = entry.m_isDestinationValid;
        m_isTitleComplete = entry.m_isTitleComplete;
        m_distance = entry.m_distance;
        m_angle = entry.m_angle;
        m_radius = entry.m_radius;
        m_code = entry.m_code;
        m_coordinates = entry.m_coordinates;
        m_hasGeoIndex = entry.m_hasGeoIndex;
        m_geoIndex = entry.m_geoIndex;
        m_country = entry.m_country;
        m_zipTown = entry.m_zipTown;
        m_internalId = entry.m_internalId;
        m_officialId = entry.m_officialId;
        m_street = entry.m_street;
        m_category = entry.m_category;
    }
    return *this;
}

bool CGAddressListEntry::operator==(const CGAddressListEntry &entry) const
{
    return m_title == entry.m_title &&
           m_isDestinationValid == entry.m_isDestinationValid &&
           m_isTitleComplete == entry.m_isTitleComplete &&
           m_distance == entry.m_distance &&
           m_angle == entry.m_angle &&
           m_radius == entry.m_radius &&
           m_code == entry.m_code &&
           m_coordinates == entry.m_coordinates &&
           m_hasGeoIndex == entry.m_hasGeoIndex &&
           m_geoIndex == entry.m_geoIndex &&
           m_country == entry.m_country &&
           m_zipTown == entry.m_zipTown &&
           m_internalId == entry.m_internalId &&
           m_officialId == entry.m_officialId &&
           m_street == entry.m_street &&
           m_category == entry.m_category;
}
