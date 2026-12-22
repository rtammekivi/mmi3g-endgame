/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 */

#include "CVCardParser.h"

void CVCardParser::readName(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    for (unsigned i = 0; i < data.m_count; i++) {
        switch (data.m_items[i].m_subType) {
        case SUBTYPE_LAST_NAME:
            name.setLastName(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        case SUBTYPE_FIRST_NAME:
            name.setFirstName(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        }
    }
}

void CVCardParser::readNameSound(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    for (unsigned i = 0; i < data.m_count; i++) {
        switch (data.m_items[i].m_subType) {
        case SUBTYPE_LAST_NAME:
            name.setLastNameSound(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        case SUBTYPE_FIRST_NAME:
            name.setFirstNameSound(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        }
    }
}

void CVCardParser::readOrganization(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params,
                                    int charset)
{
    for (unsigned i = 0; i < data.m_count; i++) {
        switch (data.m_items[i].m_subType) {
        case SUBTYPE_ORGANIZATION:
            name.setOrganization(left(toString(data.m_items[i].m_value, charset), 30));
            break;
        }
    }
}

void CVCardParser::readTitle(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    if (data.m_count)
        name.setTitle(left(toString(data.m_items[0].m_value, charset), 40));
}

void CVCardParser::readEmail(CAddressbookUrl &url, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    if (data.m_count)
        url.setUrl(left(toString(data.m_items[0].m_value, charset), 64));
}

void CVCardParser::readUrl(CAddressbookUrl &url, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    if (data.m_count)
        url.setEmail(left(toString(data.m_items[0].m_value, charset), 64));
}

void CVCardParser::readAddress(CAddressbookEntry &entry, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    CAddressbookAddress address;
    unsigned i;
    for (i = 0; i < data.m_count; i++) {
        switch (data.m_items[i].m_subType) {
        case SUBTYPE_POST_OFFICE_BOX:
            address.setPostOfficeBox(left(toString(data.m_items[i].m_value, charset), 15));
            break;
        case SUBTYPE_EXTENDED_ADDRESS:
            break;
        case SUBTYPE_STREET:
            address.setStreet(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        case SUBTYPE_CITY:
            address.setCity(left(toString(data.m_items[i].m_value, charset), 40));
            break;
        case SUBTYPE_REGION:
            address.setRegion(left(toString(data.m_items[i].m_value, charset), 30));
            break;
        case SUBTYPE_POSTAL_CODE:
            address.setPostalCode(left(toString(data.m_items[i].m_value, charset), 15));
            break;
        case SUBTYPE_COUNTRY:
            address.setCountry(left(toString(data.m_items[i].m_value, charset), 30));
            break;
        }
    }
    for (i = 0; i < MAX_PARAMS; i++) {
        if (params.m_values[i] == PARAM_END)
            break;
        if (params.m_values[i] == PARAM_WORK) {
            entry.setAddress(address, 0);
            break;
        }
        if (params.m_values[i] == PARAM_HOME) {
            entry.setAddress(address, 1);
            break;
        }
    }
}

void CVCardParser::readPhone(CAddressbookEntry &entry, const CVCardDataList &data, const CVCardParams &params, int charset)
{
    if (m_phoneCount >= MAX_PHONES)
        return;
    CAddressbookPhone phone;
    if (data.m_count)
        phone.setNumber(toString(data.m_items[0].m_value, charset).mid(40));
    int preferred = 0;
    unsigned type = 0;
    for (unsigned i = 0; i < MAX_PARAMS; i++) {
        if (params.m_values[i] == PARAM_END)
            break;
        if (params.m_values[i] == PARAM_PREFERRED)
            preferred = 1;
        else if (params.m_values[i] == PARAM_WORK)
            type |= PHONE_TYPE_WORK;
        else if (params.m_values[i] == PARAM_HOME)
            type |= PHONE_TYPE_HOME;
        else if (params.m_values[i] == PARAM_VOICE)
            type |= PHONE_TYPE_VOICE;
        else if (params.m_values[i] == PARAM_FAX)
            type |= PHONE_TYPE_FAX;
        else if (params.m_values[i] == PARAM_MESSAGE)
            type |= PHONE_TYPE_MESSAGE;
        else if (params.m_values[i] == PARAM_CELL)
            type |= PHONE_TYPE_CELL;
        else if (params.m_values[i] == PARAM_PAGER)
            type |= PHONE_TYPE_PAGER;
        else if (params.m_values[i] == PARAM_BBS)
            type |= PHONE_TYPE_BBS;
        else if (params.m_values[i] == PARAM_MODEM)
            type |= PHONE_TYPE_MODEM;
        else if (params.m_values[i] == PARAM_CAR)
            type |= PHONE_TYPE_CAR;
        else if (params.m_values[i] == PARAM_ISDN)
            type |= PHONE_TYPE_ISDN;
        else if (params.m_values[i] == PARAM_VIDEO)
            type |= PHONE_TYPE_VIDEO;
    }
    phone.setType(type);
    entry.setPhone(phone, m_phoneCount);
    if (preferred)
        entry.setPreferredNumber(m_phoneCount);
    m_phoneCount++;
}
