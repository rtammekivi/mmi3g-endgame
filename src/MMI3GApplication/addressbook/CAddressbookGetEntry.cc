/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN14CNaviContainerC1Ev=0x085cfef0 _ZN14CNaviContainerD1Ev=0x0855e270 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN7CHBBlobC1Ev=0x0832c774 _ZN7CHBBlobD1Ev=0x0832ca78 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CAddressbookCommand.h"
#include "CAddressbookEntry.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cff8ec");
extern const CHBTraceInfo tracePersonViewChanged __asm__("d_09cff8d4");
extern const CHBTraceInfo tracePhoneViewChanged __asm__("d_09cff8c8");
extern const CHBTraceInfo traceAddressViewChanged __asm__("d_09cff8bc");
extern const char s_09685524[];
extern const char s_09685530[];
extern const char s_09685540[];
extern const char s_09685554[];
extern const char s_0968555c[];
extern const char s_09685574[];
extern const char s_09685588[];
extern const char s_0968559c[];
extern const char s_096855a8[];
extern const char s_096855b8[];
extern const char s_096855c4[];
extern const char s_096855d0[];
extern const char s_096855e0[];
extern const char s_096855f0[];
extern const char s_09685600[];
extern const char s_0968560c[];
extern const char s_09685618[];
extern const char s_0968562c[];
extern const char s_09685638[];
extern const char s_0968564c[];
extern const char s_09685654[];
extern const char s_09685660[];
extern const char s_09685668[];
extern const char s_09685674[];
extern const char s_09685680[];
extern const char s_09685690[];
extern const char s_096856a4[];
extern const char s_09685620[];
extern const char s_09685640[];

class CAddressbookGetEntry : public CAddressbookCommand {
public:
    virtual void performCommand() __asm__("FUN_0888af24");
    void personViewChanged() __asm__("FUN_0888b734");
    void phoneViewChanged() __asm__("FUN_0888baa0");
    void addressViewChanged() __asm__("FUN_0888c28c");

private:
    bool readPerson(CHBDmsSqlView &view, int *naviMask, CAddressbookEntry &entry) __asm__("FUN_0888b040");
    bool readPhones(CHBDmsSqlView &view, CAddressbookEntry &entry) __asm__("FUN_0888b820");
    bool readAddresses(CHBDmsSqlView &view, int naviMask, CAddressbookEntry &entry) __asm__("FUN_0888bb88");

    CAddressbookEntry *m_entry;
    CHBVariant m_argument;
    int m_ok;
    int m_naviMask;
    CHBDmsSqlView *m_personView;
    CHBDmsSqlView *m_phoneView;
    CHBDmsSqlView *m_addressView;
};

void CAddressbookGetEntry::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_entry != 0) {
        m_argument = m_entry->id();
        m_ok = 1;
        m_entry->clear();
        m_personView = m_dms->createView(this, s_09685524, 0, -1, 0, 0, &m_argument, -1);
        if (m_personView == 0) {
            trace.info(s_09685530);
            respond(1);
        }
    } else {
        trace.info(s_09685540);
        respond(1);
    }
}

void CAddressbookGetEntry::personViewChanged()
{
    CHBTrace trace(&tracePersonViewChanged);
    m_ok = m_ok && readPerson(*m_personView, &m_naviMask, *m_entry);
    m_personView->release();
    m_personView = 0;
    m_phoneView = m_dms->createView(this, s_09685620, 0, -1, 0, 0, &m_argument, -1);
    if (m_phoneView == 0) {
        trace.info(s_09685530);
        respond(1);
    }
}

void CAddressbookGetEntry::phoneViewChanged()
{
    CHBTrace trace(&tracePhoneViewChanged);
    m_ok = m_ok && readPhones(*m_phoneView, *m_entry);
    m_phoneView->release();
    m_phoneView = 0;
    m_addressView = m_dms->createView(this, s_09685640, 0, -1, 0, 0, &m_argument, -1);
    if (m_addressView == 0) {
        trace.info(s_09685530);
        respond(1);
    }
}

void CAddressbookGetEntry::addressViewChanged()
{
    CHBTrace trace(&traceAddressViewChanged);
    m_ok = m_ok && readAddresses(*m_addressView, m_naviMask, *m_entry);
    m_addressView->release();
    m_addressView = 0;
    if (m_ok)
        respond(0);
    else
        respond(1);
}

bool CAddressbookGetEntry::readPerson(CHBDmsSqlView &view, int *naviMask, CAddressbookEntry &entry)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count = 0;
    unsigned size = view.status();
    columns = view.columns();
    CAddressbookName name;
    CAddressbookUrl url;
    *naviMask = 0;
    int invalid = columns == 0 || size != 1;
    if (invalid)
        return false;
    count = columns->count();
    if (CHBSqlRowIndex(0) != view.fetchRow(0, &row))
        return false;
    for (unsigned j = 0; j < count; j++) {
        if (CHBSqlRowIndex(0) != columns->column(j, &column))
            return false;
        if (column.name() == s_09685554)

            entry.setId(row.value(j).toInt64());
        else if (column.name() == s_0968555c)

            entry.setDescription(row.value(j).toPlainString());
        else if (column.name() == s_09685574)

            entry.setPreferredNumber(row.value(j).toInt());
        else if (column.name() == s_09685588)

            *naviMask = row.value(j).toInt();
        else if (column.name() == s_0968559c)

            entry.setVoiceTag(row.value(j).toInt());
        else if (column.name() == s_096855a8)

            entry.setType(row.value(j).toInt());
        else if (column.name() == s_096855b8)

            name.setLastName(row.value(j).toPlainString());
        else if (column.name() == s_096855c4)

            name.setLastNameSound(row.value(j).toPlainString());
        else if (column.name() == s_096855d0)

            name.setFirstName(row.value(j).toPlainString());
        else if (column.name() == s_096855e0)

            name.setFirstNameSound(row.value(j).toPlainString());
        else if (column.name() == s_096855f0)

            name.setOrganization(row.value(j).toPlainString());
        else if (column.name() == s_09685600)

            name.setTitle(row.value(j).toPlainString());
        else if (column.name() == s_0968560c)

            url.setUrl(row.value(j).toPlainString());
        else if (column.name() == s_09685618)

            url.setEmail(row.value(j).toPlainString());
    }
    entry.setName(name);
    entry.setUrl(url, 0);
    return true;
}

bool CAddressbookGetEntry::readPhones(CHBDmsSqlView &view, CAddressbookEntry &entry)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    size = view.status();
    columns = view.columns();
    CAddressbookPhone phone;
    if (columns == 0)
        return false;
    count = columns->count();
    for (unsigned i = 0; i < size; i++) {
        if (CHBSqlRowIndex(0) != view.fetchRow(i, &row))
            return false;
        phone.clear();
        for (unsigned j = 0; j < count; j++) {
            if (CHBSqlRowIndex(0) != columns->column(j, &column))
                return false;
            if (column.name() == s_0968562c)

                phone.setNumber(row.value(j).toPlainString());
            else if (column.name() == s_09685638)

                phone.setType(row.value(j).toUInt());
        }
        if (i < 5)
            entry.setPhone(phone, i);
    }
    return true;
}

bool CAddressbookGetEntry::readAddresses(CHBDmsSqlView &view, int naviMask, CAddressbookEntry &entry)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    size = view.status();
    columns = view.columns();
    CAddressbookAddress address;
    CAddressbookNavi navi;
    if (columns == 0)
        return false;
    count = columns->count();
    for (unsigned i = 0; i < size; i++) {
        if (CHBSqlRowIndex(0) != view.fetchRow(i, &row))
            return false;
        address.clear();
        navi.clear();
        int bit = 1 << i;
        navi.setTopDestination((naviMask & bit) != 0);
        for (unsigned j = 0; j < count; j++) {
            if (CHBSqlRowIndex(0) != columns->column(j, &column))
                return false;
            if (column.name() == s_0968564c) {

                address.setType(row.value(j).toUInt());
                navi.setType(row.value(j).toUInt());
            }
            else if (column.name() == s_09685654)

                address.setStreet(row.value(j).toPlainString());
            else if (column.name() == s_09685660)

                address.setCity(row.value(j).toPlainString());
            else if (column.name() == s_09685668)

                address.setRegion(row.value(j).toPlainString());
            else if (column.name() == s_09685674)

                address.setCountry(row.value(j).toPlainString());
            else if (column.name() == s_09685680)

                address.setPostalCode(row.value(j).toPlainString());
            else if (column.name() == s_09685690)

                address.setPostOfficeBox(row.value(j).toPlainString());
            else if (column.name() == s_096856a4) {

                CHBBlob blob;
                CHBMemoryStream stream;
                row.value(j).toBlob(blob);
                if (blob.size() != 0) {
                    if (blob.size() == writeBytes(stream, blob.data(0, 0), blob.size())) {
                        CHBMemoryStream containerStream;
                        writeBytes(containerStream, blob.data(0, 0), blob.size());
                        CNaviContainer container;
                        containerStream >> container;
                        navi.setContainer(container);
                    }
                }
            }
        }
        if (address.type() >> 4 & 1) {
            entry.setAddress(address, 1);
            entry.setNavi(navi, 1);
        } else if (address.type() >> 5 & 1) {
            entry.setAddress(address, 0);
            entry.setNavi(navi, 0);
        } else {
            if (i < 2)
                entry.setAddress(address, i);
            if (i < 2)
                entry.setNavi(navi, i);
        }
    }
    return true;
}
