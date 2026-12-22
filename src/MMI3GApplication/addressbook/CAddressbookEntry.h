#ifndef CADDRESSBOOKENTRY_H
#define CADDRESSBOOKENTRY_H

#include "CHBList.h"
#include "CHBString.h"

#pragma interface

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual unsigned write(const char *data, unsigned size);
};

inline unsigned writeBytes(CHBOutputStream &stream, const char *data, unsigned size)
{
    return stream.write(data, size);
}

class CHBInputStream {
public:
    virtual ~CHBInputStream();
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    virtual ~CHBMemoryStream();
    const char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_8[2];
    unsigned m_size;
    int m_20;
};

class CNaviContainer {
public:
    CNaviContainer();
    CNaviContainer(const CNaviContainer &other);
    ~CNaviContainer();
    int isEmpty() const { return m_count == 0; }

private:
    int m_0[2];
    int m_count;
    int m_12[23];
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CNaviContainer &container) __asm__("FUN_085d010c");
CHBInputStream &operator>>(CHBInputStream &stream, CNaviContainer &container) __asm__("FUN_085d01d0");

class CAddressbookPhone {
public:
    CAddressbookPhone();
    virtual ~CAddressbookPhone();
    void clear() __asm__("FUN_085bd308");
    void setNumber(const CHBString &number) __asm__("FUN_085bd338");
    void setType(const unsigned &type) __asm__("FUN_085bd362");
    const CHBString &number() const __asm__("FUN_085bd350");
    unsigned type() const __asm__("FUN_085bd374");

private:
    long long m_id;
    CHBString m_number;
    unsigned m_type;
};

class CAddressbookAddress {
public:
    CAddressbookAddress();
    CAddressbookAddress(const CAddressbookAddress &other);
    virtual ~CAddressbookAddress();
    CAddressbookAddress &operator=(const CAddressbookAddress &other) __asm__("FUN_085bf580");
    void clear() __asm__("FUN_085bf6f4");
    void setType(const unsigned &type) __asm__("FUN_085bf768");
    void setStreet(const CHBString &street) __asm__("FUN_085bf78c");
    void setCity(const CHBString &city) __asm__("FUN_085bf7b8");
    void setCountry(const CHBString &country) __asm__("FUN_085bf7e4");
    void setPostOfficeBox(const CHBString &postOfficeBox) __asm__("FUN_085bf810");
    void setRegion(const CHBString &region) __asm__("FUN_085bf83c");
    void setPostalCode(const CHBString &postalCode) __asm__("FUN_085bf868");
    unsigned type() const __asm__("FUN_085bf77a");
    const CHBString &houseNumber() const __asm__("FUN_085bf892");
    const CHBString &street() const __asm__("FUN_085bf7a4");
    const CHBString &city() const __asm__("FUN_085bf7d0");
    const CHBString &country() const __asm__("FUN_085bf7fc");
    const CHBString &postOfficeBox() const __asm__("FUN_085bf828");
    const CHBString &region() const __asm__("FUN_085bf854");
    const CHBString &postalCode() const __asm__("FUN_085bf880");

private:
    long long m_id;
    unsigned m_type;
    CHBString m_street;
    CHBString m_city;
    CHBString m_country;
    CHBString m_postOfficeBox;
    CHBString m_32;
    CHBString m_region;
    CHBString m_postalCode;
    CHBString m_houseNumber;
};

class CAddressbookNavi {
public:
    CAddressbookNavi();
    CAddressbookNavi(const CAddressbookNavi &other);
    virtual ~CAddressbookNavi();
    void clear() __asm__("FUN_085c005c");
    void setType(const unsigned &type) __asm__("FUN_085bfcac");
    void setTopDestination(const int &topDestination) __asm__("FUN_085bfcce");
    void setContainer(const CNaviContainer &container) __asm__("FUN_085bfe50");
    unsigned type() const __asm__("FUN_085bfcbe");
    bool isValid() const __asm__("FUN_085bfce0");
    CNaviContainer container() const __asm__("FUN_085bfde0");

private:
    long long m_id;
    unsigned m_type;
    int m_topDestination;
    CNaviContainer m_container;
    int m_124;
    CHBString m_128;
    CHBString m_132;
    CHBString m_136;
};

class CAddressbookName {
public:
    CAddressbookName();
    ~CAddressbookName();
    CAddressbookName &operator=(const CAddressbookName &other) __asm__("FUN_085bf9c8");
    void clear() __asm__("FUN_085bfac4");
    void setLastName(const CHBString &lastName) __asm__("FUN_085bfb1c");
    void setLastNameSound(const CHBString &lastNameSound) __asm__("FUN_085bfb34");
    void setFirstName(const CHBString &firstName) __asm__("FUN_085bfb70");
    void setFirstNameSound(const CHBString &firstNameSound) __asm__("FUN_085bfb88");
    void setOrganization(const CHBString &organization) __asm__("FUN_085bfbc4");
    void setTitle(const CHBString &title) __asm__("FUN_085bfbf0");
    const CHBString &lastName() const __asm__("FUN_085bfb4c");
    const CHBString &lastNameSound() const __asm__("FUN_085bfb5e");
    const CHBString &firstName() const __asm__("FUN_085bfba0");
    const CHBString &firstNameSound() const __asm__("FUN_085bfbb2");
    const CHBString &organization() const __asm__("FUN_085bfbdc");
    const CHBString &title() const __asm__("FUN_085bfc08");

private:
    int m_0[7];
};

class CAddressbookUrl {
public:
    CAddressbookUrl();
    ~CAddressbookUrl();
    void clear() __asm__("FUN_085c0234");
    void setUrl(const CHBString &url) __asm__("FUN_085c0278");
    void setEmail(const CHBString &email) __asm__("FUN_085c02a4");
    const CHBString &url() const __asm__("FUN_085c0290");
    const CHBString &email() const __asm__("FUN_085c02bc");

private:
    int m_0[6];
};

template <> CHBList<CAddressbookPhone>::CHBList(int capacity);
template <> CHBList<CAddressbookPhone>::~CHBList();
template <> CHBList<CAddressbookPhone> &CHBList<CAddressbookPhone>::operator=(const CHBList &other) __asm__("FUN_085be258");
template <> CAddressbookPhone &CHBList<CAddressbookPhone>::operator[](int i) __asm__("FUN_085be094");
template <> void CHBList<CAddressbookPhone>::append(const CAddressbookPhone &value) __asm__("FUN_085bedfc");
template <> CHBList<CAddressbookAddress>::CHBList(int capacity);
template <> CHBList<CAddressbookAddress>::~CHBList();
template <> CHBList<CAddressbookAddress> &CHBList<CAddressbookAddress>::operator=(const CHBList &other) __asm__("FUN_085be2c4");
template <> CAddressbookAddress &CHBList<CAddressbookAddress>::operator[](int i) __asm__("FUN_085bdfb0");
template <> void CHBList<CAddressbookAddress>::append(const CAddressbookAddress &value) __asm__("FUN_085bef84");
template <> CHBList<CAddressbookNavi>::CHBList(int capacity);
template <> CHBList<CAddressbookNavi>::~CHBList();
template <> CHBList<CAddressbookNavi> &CHBList<CAddressbookNavi>::operator=(const CHBList &other) __asm__("FUN_085be330");
template <> CAddressbookNavi &CHBList<CAddressbookNavi>::operator[](int i) __asm__("FUN_085bdec8");
template <> void CHBList<CAddressbookNavi>::append(const CAddressbookNavi &value) __asm__("FUN_085bf10c");
template <> void CHBList<CAddressbookNavi>::reserve(int n) __asm__("FUN_085be958");
template <> CHBList<CAddressbookUrl>::CHBList(int capacity);
template <> CHBList<CAddressbookUrl>::~CHBList();
template <> CHBList<CAddressbookUrl> &CHBList<CAddressbookUrl>::operator=(const CHBList &other) __asm__("FUN_085be3a0");
template <> CAddressbookUrl &CHBList<CAddressbookUrl>::operator[](int i) __asm__("FUN_085bdddc");
template <> void CHBList<CAddressbookUrl>::append(const CAddressbookUrl &value) __asm__("FUN_085bf294");

class CAddressbookEntry {
public:
    CAddressbookEntry();
    virtual ~CAddressbookEntry();
    CAddressbookEntry &operator=(const CAddressbookEntry &other) __asm__("FUN_085be3e0");
    int type() const __asm__("FUN_085bd462");
    long long id() const __asm__("FUN_085bd450");
    void setId(const long long &id) __asm__("FUN_085bd384");
    void clear() __asm__("FUN_085be108");
    void setType(const int &type) __asm__("FUN_085bd39a");
    void setDescription(const CHBString &description) __asm__("FUN_085bd3ac");
    void setVoiceTag(const int &voiceTag) __asm__("FUN_085bd3d6");
    void setPreferredNumber(const int &preferredNumber) __asm__("FUN_085bd3f8");
    void setName(const CAddressbookName &name) __asm__("FUN_085bd41c");
    bool setUrl(const CAddressbookUrl &url, const unsigned &index) __asm__("FUN_085bde14");
    bool setNavi(const CAddressbookNavi &navi, const unsigned &index) __asm__("FUN_085bdf04");
    bool setAddress(const CAddressbookAddress &address, const unsigned &index) __asm__("FUN_085bdfe8");
    bool setPhone(const CAddressbookPhone &phone, const unsigned &index) __asm__("FUN_085be0cc");
    void name(CAddressbookName &name) const __asm__("FUN_085bd434");
    const CHBString &description() const __asm__("FUN_085bd3c4");
    int topDestination() const __asm__("FUN_085bd3e8");
    int preferredNumber() const __asm__("FUN_085bd40a");
    bool url(CAddressbookUrl &url, const unsigned &index) const __asm__("FUN_085bdda0");
    bool navi(CAddressbookNavi &navi, const unsigned &index) const __asm__("FUN_085bde8c");
    bool address(CAddressbookAddress &address, const unsigned &index) const __asm__("FUN_085bdf78");
    bool phone(CAddressbookPhone &phone, const unsigned &index) const __asm__("FUN_085be058");

private:
    long long m_id;
    int m_type;
    CHBString m_description;
    int m_voiceTag;
    int m_preferredNumber;
    CAddressbookName m_name;
    CHBList<CAddressbookPhone> m_phones;
    CHBList<CAddressbookAddress> m_addresses;
    CHBList<CAddressbookNavi> m_navis;
    CHBList<CAddressbookUrl> m_urls;
};

#endif
