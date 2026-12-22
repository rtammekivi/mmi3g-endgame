#ifndef CSWDEVICELIST_H
#define CSWDEVICELIST_H

#pragma interface

class CSWString;
class CSWDevice;

class CSWDeviceList {
public:
    CSWDeviceList(int size, int grow);
    CSWDeviceList(const CSWDeviceList &other);
    ~CSWDeviceList();
    int count() const __asm__("FUN_0860cfc8");
    CSWDevice &at(int index) __asm__("FUN_0860f880");
    CSWString &item(int index) __asm__("FUN_0860fb94");
    int find(const CSWString &name) const __asm__("FUN_0860eac0");
    void append(const CSWString &name) __asm__("FUN_08616010");
    void removeAt(int index) __asm__("FUN_08637890");
    void removeAll() __asm__("FUN_08622adc");
    void shrink() __asm__("FUN_0867da10");

private:
    void *m_vtable;
    int m_count;
    char m_8[20];
};

class CSWKeyList {
public:
    CSWKeyList(int size, int grow);
    ~CSWKeyList();
    void clear() __asm__("FUN_08682738");
    void append(const char &value) __asm__("FUN_0868275c");

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

class CSWIndexList {
public:
    CSWIndexList(int size, int grow);
    ~CSWIndexList();

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

class CSWHandleList {
public:
    CSWHandleList(int size, int grow);
    ~CSWHandleList();

private:
    void *m_vtable;
    int m_count;
    char m_8[12];
};

#endif
