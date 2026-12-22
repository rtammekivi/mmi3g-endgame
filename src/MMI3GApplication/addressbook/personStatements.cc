/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBBlobBuilderC1Eji=0x0832c410 _ZN14CHBBlobBuilderD1Ev=0x0832c3f8 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN14CNaviContainerD1Ev=0x0855e270 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN7CHBBlobD1Ev=0x0832ca78 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CAddressbookCommand.h"
#include "CAddressbookEntry.h"

extern const char s_09683754[];
extern const char s_09683770[];
extern const char s_09683780[];
extern const char s_09683798[];
extern const char s_096837a8[];
extern const char s_096837b8[];

extern const char s_09683750[];

int countPhones(const CAddressbookEntry &entry)
{
    int count = 0;
    CAddressbookPhone phone;
    for (unsigned i = 0; i < 5; i++) {
        if (entry.phone(phone, i))
            if (phone.number().length() != 0)
                count++;
    }
    return count;
}

unsigned validNavis(const CAddressbookEntry &entry)
{
    unsigned mask = 0;
    unsigned bit = 1;
    CAddressbookNavi navi;
    for (unsigned i = 0; i < 2; i++) {
        entry.navi(navi, i);
        if (navi.isValid())
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

int navisWithContainer(const CAddressbookEntry &entry)
{
    int mask = 0;
    int bit = 1;
    CAddressbookNavi navi;
    for (unsigned i = 0; i < 2; i++) {
        if (entry.navi(navi, i) && !navi.container().isEmpty())
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

void insertAddress(const long long &personId, const CAddressbookAddress &address, const CAddressbookNavi &navi,
                   const int &update, CHBDmsSqlTransaction &transaction)
{
    CHBVariantListBuilder builder(3, 1);
    CHBVariant value;
    value = address.type();
    builder.add(value);
    value = address.street();
    builder.add(value);
    value = address.city();
    builder.add(value);
    value = address.region();
    builder.add(value);
    value = address.country();
    builder.add(value);
    value = address.postalCode();
    builder.add(value);
    value = address.postOfficeBox();
    builder.add(value);
    value = CHBString(s_09683750);
    builder.add(value);
    CHBMemoryStream stream;
    stream << navi.container();
    CHBBlobBuilder bytes(stream.size(), 1);
    bytes.append(stream.data(), stream.size());
    CHBBlob blob = bytes.blob();
    value = blob;
    builder.add(value);
    if (update == 1) {
        value = personId;
        builder.add(value);
    }
    CHBVariant arguments(builder.list());
    transaction.addStatement(update ? s_09683754 : s_09683770, 0, &arguments);
}

void insertPhone(const long long &personId, const CAddressbookPhone &phone, const int &update,
                 CHBDmsSqlTransaction &transaction)
{
    CHBVariantListBuilder builder(3, 1);
    CHBVariant value;
    value = phone.number();
    builder.add(value);
    value = phone.number();
    builder.add(value);
    builder.add(value);
    value = phone.type();
    builder.add(value);
    if (update == 1) {
        value = personId;
        builder.add(value);
    }
    CHBVariant arguments(builder.list());
    transaction.addStatement(update ? s_09683780 : s_09683798, 0, &arguments);
}

void insertPerson(const int &type, const CAddressbookEntry &entry, const int &update,
                  CHBDmsSqlTransaction &transaction)
{
    CAddressbookName name;
    CAddressbookUrl url;
    entry.name(name);
    entry.url(url, 0);
    CHBString initial = entry.description().left(1);
    normalizeInitial(initial);
    CHBVariantListBuilder builder(15, 1);
    CHBVariant value;
    value = type;
    builder.add(value);
    value = entry.preferredNumber();
    builder.add(value);
    value = countPhones(entry);
    builder.add(value);
    value = navisWithContainer(entry);
    builder.add(value);
    value = validNavis(entry);
    builder.add(value);
    value = entry.topDestination();
    builder.add(value);
    value = calcHashcode(entry);
    builder.add(value);
    value = 0;
    builder.add(value);
    value = initial;
    builder.add(value);
    value = name.lastName();
    builder.add(value);
    value = name.lastNameSound();
    builder.add(value);
    value = name.firstName();
    builder.add(value);
    value = name.firstNameSound();
    builder.add(value);
    value = name.organization();
    builder.add(value);
    value = name.title();
    builder.add(value);
    value = url.url();
    builder.add(value);
    value = url.email();
    builder.add(value);
    if (update == 1) {
        value = entry.id();
        builder.add(value);
    }
    CHBVariant arguments(builder.list());
    if (update == 1)
        transaction.addStatement(s_096837a8, 0, &arguments);
    else
        transaction.addStatement(s_096837b8, 2, &arguments);
}
