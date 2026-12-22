/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/browser -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class CHBStringList {
public:
    int count() const { return m_count; }
    CHBString &operator[](int i) __asm__("FUN_080643b4");
    int indexOf(const CHBString &text) const __asm__("FUN_080af8b8");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CHBIntList {
public:
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_0806baf8");
    const int &operator[](int i) const __asm__("FUN_080d3950");
    void append(const int &value) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CHBBrowserMap {
public:
    void remove(const CHBString &name) __asm__("FUN_08f6f410");
    void set(const CHBString &name, const CHBString &value) __asm__("FUN_08f6f500");

private:
    CHBStringList m_names;
    CHBStringList m_values;
};

void CHBBrowserMap::remove(const CHBString &name)
{
    int i = m_names.indexOf(name);
    if (i >= 0) {
        m_names.remove(i, i);
        m_values.remove(i, i);
    }
}

void CHBBrowserMap::set(const CHBString &name, const CHBString &value)
{
    int i = m_names.indexOf(name);
    if (i < 0) {
        m_names.append(name);
        m_values.append(value);
    } else {
        m_values[i] = value;
    }
}

class CHBBrowserFontMap {
public:
    int size(int i) const __asm__("FUN_08f6f634");
    void set(const CHBString &name, const CHBString &file, int size) __asm__("FUN_08f6f7c8");

private:
    CHBStringList m_names;
    CHBStringList m_files;
    CHBIntList m_sizes;
};

int CHBBrowserFontMap::size(int i) const
{
    const CHBIntList &sizes = m_sizes;
    if (i < sizes.count())
        return sizes[i];
    return 0;
}

void CHBBrowserFontMap::set(const CHBString &name, const CHBString &file, int size)
{
    int n = m_names.count();
    for (int i = 0; i < n; i++) {
        if (m_names[i] == name && m_sizes[i] == size) {
            m_files[i] = file;
            return;
        }
    }
    m_names.append(name);
    m_files.append(file);
    m_sizes.append(size);
}
