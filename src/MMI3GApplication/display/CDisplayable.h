#ifndef CDISPLAYABLE_H
#define CDISPLAYABLE_H

class CDisplayable {
public:
    int getID() const __asm__("FUN_085ee25c");
    bool isExternalVideo() const __asm__("FUN_085ee210");
    static bool isExternalVideoID(const int &id) __asm__("FUN_085f0198");

    int getBrightness(const int &display) const __asm__("FUN_085ee8e8");
    void setBrightness(const int &display, const int &value) __asm__("FUN_085ee950");
    int getContrast(const int &display) const __asm__("FUN_085ee818");
    void setContrast(const int &display, const int &value) __asm__("FUN_085ee880");
    int getColor(const int &display) const __asm__("FUN_085ee748");
    void setColor(const int &display, const int &value) __asm__("FUN_085ee7b0");
    int getTint(const int &display) const __asm__("FUN_085ee678");
    void setTint(const int &display, const int &value) __asm__("FUN_085ee6e0");
    void setWidth(const int &display, const int &width) __asm__("FUN_085eea20");
    void setHeight(const int &display, const int &height) __asm__("FUN_085ee9b8");
    void setPosition(const int &display, const int &x, const int &y) __asm__("FUN_085eea88");

private:
    int m_id;
    int m_data[16];
};

class CDisplay {
public:
    int getID() const __asm__("FUN_085ef9f8");

private:
    int m_data[5];
};

class CDisplayContext {
public:
    int getID() const __asm__("FUN_085eda88");

private:
    int m_data[5];
};

class CDisplayableMap {
public:
    int find(const int &id) const __asm__("FUN_085e8fe0");
    CDisplayable &at(int index) __asm__("FUN_085e7700");

private:
    int m_data[23];
};

class CDisplayMap {
public:
    int find(const int &id) const __asm__("FUN_085e845c");
    CDisplay &at(int index) __asm__("FUN_085e7750");

private:
    int m_data[11];
};

class CDisplayContextMap {
public:
    int find(const int &id) const __asm__("FUN_085ea4a4");
    CDisplayContext &at(int index) __asm__("FUN_085e76b0");

private:
    int m_data[11];
};

#endif
