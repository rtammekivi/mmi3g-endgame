/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile[] __asm__("s_0998f4a8");

struct NameData {
    int m_0[7];
};

struct PhoneData;
struct AddressData;
struct EmailData;
struct UrlData;

struct PhoneList {
    int count() const { return m_count; }
    const PhoneData &at(int index) const __asm__("FUN_085be020");

    int m_count;
    char m_4[28];
};

struct AddressList {
    int count() const { return m_count; }
    const AddressData &at(int index) const __asm__("FUN_085bdf40");

    int m_count;
    char m_4[56];
};

struct EmailList {
    int count() const { return m_count; }
    const EmailData &at(int index) const __asm__("FUN_085bde50");

    int m_count;
    char m_4[148];
};

struct UrlList {
    int count() const { return m_count; }
    const UrlData &at(int index) const __asm__("FUN_085bdd68");

    int m_count;
};

struct AddressbookEntry {
    int m_0;
    long long m_id;
    unsigned m_revision;
    CHBString m_displayName;
    int m_category;
    int m_flags;
    NameData m_name;
    PhoneList m_phones;
    AddressList m_addresses;
    EmailList m_emails;
    UrlList m_urls;
};

class CSPHAddressbookSAStream {
public:
    void put(const AddressbookEntry &entry) __asm__("FUN_0908d2d8");

private:
    void writeInt64(long long value) __asm__("FUN_087000d4");
    void writeInt32(int value) __asm__("FUN_0870018c");
    void writeString(const CHBString &value) __asm__("FUN_08700698");
    void put(const NameData &value) __asm__("FUN_0908bd88");
    void put(const PhoneData &value) __asm__("FUN_0908bed0");
    void put(const AddressData &value) __asm__("FUN_0908bf74");
    void put(const EmailData &value) __asm__("FUN_0908c2e8");
    void put(const UrlData &value) __asm__("FUN_0908c110");
};

void CSPHAddressbookSAStream::put(const AddressbookEntry &entry)
{
    if (!this)
        hbAssertFailed(882, sourceFile);
    writeInt64(entry.m_id);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt64(entry.m_revision);
    if (lockStatus(&saLock) != -1)
        return;
    {
        CHBString displayName(entry.m_displayName);
        writeString(displayName);
        if (lockStatus(&saLock) != -1)
            return;
    }
    writeInt32(entry.m_category);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(entry.m_flags);
    if (lockStatus(&saLock) != -1)
        return;
    put(entry.m_name);
    if (lockStatus(&saLock) != -1)
        return;
    {
        int count = entry.m_phones.count();
        writeInt32(count);
        if (lockStatus(&saLock) != -1)
            return;
        for (int i = 0; i < count; ++i) {
            put(entry.m_phones.at(i));
            if (lockStatus(&saLock) != -1)
                return;
        }
    }
    {
        int count = entry.m_addresses.count();
        writeInt32(count);
        if (lockStatus(&saLock) != -1)
            return;
        for (int i = 0; i < count; ++i) {
            put(entry.m_addresses.at(i));
            if (lockStatus(&saLock) != -1)
                return;
        }
    }
    {
        int count = entry.m_emails.count();
        writeInt32(count);
        if (lockStatus(&saLock) != -1)
            return;
        for (int i = 0; i < count; ++i) {
            put(entry.m_emails.at(i));
            if (lockStatus(&saLock) != -1)
                return;
        }
    }
    {
        int count = entry.m_urls.count();
        writeInt32(count);
        if (lockStatus(&saLock) != -1)
            return;
        for (int i = 0; i < count; ++i) {
            put(entry.m_urls.at(i));
            if (lockStatus(&saLock) != -1)
                return;
        }
    }
}
