#ifndef CADDRESSBOOKENTRY_H
#define CADDRESSBOOKENTRY_H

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
    ~CAddressbookPhone();
    void clear() __asm__("FUN_085bd308");
    void setNumber(const CHBString &number) __asm__("FUN_085bd338");
    void setType(const unsigned &type) __asm__("FUN_085bd362");
    const CHBString &number() const __asm__("FUN_085bd350");
    unsigned type() const __asm__("FUN_085bd374");

private:
    int m_0[5];
};

class CAddressbookAddress {
public:
    CAddressbookAddress();
    ~CAddressbookAddress();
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
    int m_0[12];
};

class CAddressbookNavi {
public:
    CAddressbookNavi();
    ~CAddressbookNavi();
    void clear() __asm__("FUN_085c005c");
    void setType(const unsigned &type) __asm__("FUN_085bfcac");
    void setTopDestination(const int &topDestination) __asm__("FUN_085bfcce");
    void setContainer(const CNaviContainer &container) __asm__("FUN_085bfe50");
    unsigned type() const __asm__("FUN_085bfcbe");
    bool isValid() const __asm__("FUN_085bfce0");
    CNaviContainer container() const __asm__("FUN_085bfde0");

private:
    int m_0[35];
};

class CAddressbookName {
public:
    CAddressbookName();
    ~CAddressbookName();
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
    void setUrl(const CHBString &url) __asm__("FUN_085c0278");
    void setEmail(const CHBString &email) __asm__("FUN_085c02a4");
    const CHBString &url() const __asm__("FUN_085c0290");
    const CHBString &email() const __asm__("FUN_085c02bc");

private:
    int m_0[6];
};

class CAddressbookEntry {
public:
    CAddressbookEntry();
    virtual ~CAddressbookEntry();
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
    int m_4[83];
};

#endif
