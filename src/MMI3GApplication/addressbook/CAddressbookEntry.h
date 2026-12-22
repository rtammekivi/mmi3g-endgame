#ifndef CADDRESSBOOKENTRY_H
#define CADDRESSBOOKENTRY_H

#include "CHBString.h"

#pragma interface

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
};

class CHBStreamBase {
public:
    virtual ~CHBStreamBase();
};

class CHBMemoryStream : public CHBStreamBase, public CHBOutputStream {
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
    ~CNaviContainer();
    int isEmpty() const { return m_count == 0; }

private:
    int m_0[2];
    int m_count;
    int m_12[23];
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CNaviContainer &container) __asm__("FUN_085d010c");

class CAddressbookPhone {
public:
    CAddressbookPhone();
    ~CAddressbookPhone();
    const CHBString &number() const __asm__("FUN_085bd350");
    unsigned type() const __asm__("FUN_085bd374");

private:
    int m_0[5];
};

class CAddressbookAddress {
public:
    CAddressbookAddress();
    ~CAddressbookAddress();
    unsigned type() const __asm__("FUN_085bf77a");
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
    bool isValid() const __asm__("FUN_085bfce0");
    CNaviContainer container() const __asm__("FUN_085bfde0");

private:
    int m_0[35];
};

class CAddressbookName {
public:
    CAddressbookName();
    ~CAddressbookName();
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
    const CHBString &url() const __asm__("FUN_085c0290");
    const CHBString &email() const __asm__("FUN_085c02bc");

private:
    int m_0[6];
};

class CAddressbookEntry {
public:
    long long id() const __asm__("FUN_085bd450");
    void setId(const long long &id) __asm__("FUN_085bd384");
    void clear() __asm__("FUN_085be108");
    void name(CAddressbookName &name) const __asm__("FUN_085bd434");
    const CHBString &description() const __asm__("FUN_085bd3c4");
    int topDestination() const __asm__("FUN_085bd3e8");
    int preferredNumber() const __asm__("FUN_085bd40a");
    bool url(CAddressbookUrl &url, const unsigned &index) const __asm__("FUN_085bdda0");
    bool navi(CAddressbookNavi &navi, const unsigned &index) const __asm__("FUN_085bde8c");
    bool address(CAddressbookAddress &address, const unsigned &index) const __asm__("FUN_085bdf78");
    bool phone(CAddressbookPhone &phone, const unsigned &index) const __asm__("FUN_085be058");
};

#endif
