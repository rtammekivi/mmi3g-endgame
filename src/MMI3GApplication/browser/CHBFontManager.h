#ifndef CHBFONTMANAGER_H
#define CHBFONTMANAGER_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CFontStringList {
public:
    CFontStringList();
    ~CFontStringList();
    int count() const { return m_count; }
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int indexOf(const CHBString &text) const __asm__("FUN_080af8b8");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void clear() __asm__("FUN_0806e1c4");

private:
    int m_count;
    int m_capacity;
    void *m_data;
    void *m_default;
};

class CFontNumberList {
public:
    ~CFontNumberList();
    int &operator[](int index) __asm__("FUN_0806baf8");
    int indexOf(const int &number) const __asm__("FUN_08073e94");
    void append(const int &number) __asm__("FUN_0806bec8");
    void add(int number) { append(number); }
    void remove(int first, int last) __asm__("FUN_080dda68");

private:
    int m_count;
    int m_capacity;
    void *m_data;
    int m_default;
};

class CFontListBase {
public:
    ~CFontListBase();
    int count() const { return m_count; }
    void removeFirst() __asm__("FUN_0805f304");
    void remove(int first, int last) __asm__("FUN_080772e0");

    int m_count;

private:
    int m_capacity;
    void *m_data;
    void *m_default;
};

struct CHBFontData {
    int m_id;
    int m_reference;
};

struct CHBFont {
    CHBFont();

    int m_id;
    int m_references;
    CHBString m_fileName;
    unsigned m_size;
    int m_style;
    CHBFontData *m_data;
};

struct CHBFontFamily {
    CHBFontFamily();
    ~CHBFontFamily();

    CFontNumberList m_styles;
    CFontStringList m_fileNames;
};

class CHBFontList : public CFontListBase {
public:
    CHBFont *&operator[](int index) __asm__("FUN_0805f3e4");
    CHBFont *&first() __asm__("FUN_0805f418");
    void append(CHBFont *const &font) __asm__("FUN_0805f580");
    void add(CHBFont *font) { append(font); }
};

class CHBFontFamilyList : public CFontListBase {
public:
    CHBFontFamily *&operator[](int index) __asm__("FUN_0805f3e4");
    CHBFontFamily *&first() __asm__("FUN_0805f418");
    void append(CHBFontFamily *const &family) __asm__("FUN_0805f580");
    void add(CHBFontFamily *family) { append(family); }
};

class CHBFontManager;

class CHBFontProvider {
public:
    virtual ~CHBFontProvider();
    virtual int start(CHBFontManager *manager) = 0;
    virtual void stop() = 0;
    virtual int createFont(CHBString fileName, CHBFont *font) = 0;
    virtual int deleteFont(CHBFont *font) = 0;
    virtual int changeFont(CHBFont *font) = 0;
    virtual int measureText(CHBString text, CHBFont *font) = 0;
    virtual int drawText(CHBString text, CHBFont *font, int x, int y, int color, int kerning) = 0;
    virtual int lineHeight(CHBFont *font) = 0;
    virtual int ascent(CHBFont *font) = 0;
    virtual int descent(CHBFont *font) = 0;
    virtual int maximumWidth(CHBFont *font) = 0;

    CHBFontManager *m_manager;
};

class CHBFontObserver {
public:
    virtual ~CHBFontObserver();
    virtual void *load(CHBString fileName) = 0;
    virtual unsigned size(CHBString fileName) = 0;
    virtual void release(CHBString fileName) = 0;
};

class CHBFontManager {
public:
    CHBFontManager(int a);
    virtual ~CHBFontManager();
    virtual int startProvider(int type) __asm__("FUN_083beafc");
    virtual void setConfig(int name, int value) __asm__("FUN_083be258");
    virtual int config(int name) __asm__("FUN_083be2d8");
    virtual int registerFamily(CHBString family, CHBString fileName, int style) __asm__("FUN_083bf5a4");
    virtual int unregisterFamily(CHBString &family) __asm__("FUN_083becc4");
    virtual int replaceStyle(CHBString family, CHBString fileName, int style) __asm__("FUN_083bf098");
    virtual int resetStyle(CHBString &family, int style) __asm__("FUN_083bed9c");
    virtual int createFont(CHBString families, unsigned size, int style) __asm__("FUN_083bf18c");
    virtual int selectFont(int id) __asm__("FUN_083bea3c");
    virtual void deleteFont(int id) __asm__("FUN_083be8c0");
    virtual int measureText(CHBString text) __asm__("FUN_083be818");
    virtual int drawText(CHBString text, int x, int y, int color, int kerning) __asm__("FUN_083be714");
    virtual int lineHeight() __asm__("FUN_083be61c");
    virtual int ascent() __asm__("FUN_083be5a0");
    virtual int descent() __asm__("FUN_083be524");
    virtual int maximumWidth() __asm__("FUN_083be4a8");
    CHBFontProvider *createProvider(int type) __asm__("FUN_083be390");
    int findFont(CHBString fileName, unsigned size, int style) __asm__("FUN_083be698");
    CHBFontObserver *files() const { return m_observer; }

private:
    CHBFont *&font(int index) { return m_fonts[index]; }
    CHBFont *currentFont() { return m_fonts[m_current]; }
    int isCurrent(int index) const { return m_current == index && index; }

    int m_4;
    int m_8;
    int m_12;
    int m_16;
    unsigned m_minimumSize;
    unsigned m_maximumSize;
    CHBFontProvider *m_provider;
    CHBFontObserver *m_observer;
    int m_current;
    int m_nextId;
    int m_currentId;
    CHBFontList m_fonts;
    CFontStringList m_familyNames;
    CHBFontFamilyList m_families;
};

#endif
