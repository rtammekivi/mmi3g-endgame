#ifndef CGROUTESETTING_H
#define CGROUTESETTING_H

class CHBMutex;

extern CHBMutex routeSettingMutex __asm__("d_09d8aa34");

int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

class CGRouteSettingLock {
public:
    CGRouteSettingLock() : m_mutex(&routeSettingMutex) { lockMutex(m_mutex); }
    ~CGRouteSettingLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

struct CGRouteAttributes {
    int operator==(const CGRouteAttributes &other) const
    {
        return m_visible == other.m_visible && m_color == other.m_color && m_style == other.m_style &&
               m_enabled == other.m_enabled;
    }

    int m_visible;
    int m_color;
    int m_style;
    int m_enabled;
};

struct CGRouteSegment {
    CGRouteSegment(int first, int last, int style, int color, int width, int outline);

    CGRouteAttributes m_attributes;
    unsigned m_first;
    unsigned m_last;
};

struct CGSelectedRouteSegment : CGRouteSegment {
    CGSelectedRouteSegment(int first, int last, int style, int color, int width, int outline);
    void select() { m_selected = 1; }

    int m_selected;
};

struct CGRouteSegmentList {
    ~CGRouteSegmentList();
    CGRouteSegmentList &operator=(const CGRouteSegmentList &other) __asm__("FUN_09341b60");
    CGSelectedRouteSegment &at(int index) __asm__("FUN_09338a84");
    void insert(int index, int n, const CGSelectedRouteSegment &segment) __asm__("FUN_093414b0");
    void remove(int first, int last) __asm__("FUN_093415f0");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGSelectedRouteSegment *m_data;
    int m_default[7];
};

class CGRouteSetting {
public:
    CGRouteSetting &operator=(const CGRouteSetting &other)
    {
        m_attributes = other.m_attributes;
        m_priority = other.m_priority;
        m_width = other.m_width;
        m_segments = other.m_segments;
        m_references = other.m_references;
        m_number = other.m_number;
        m_changed = other.m_changed;
        m_pending = other.m_pending;
        return *this;
    }

    CGRouteAttributes m_attributes;
    int m_priority;
    int m_width;
    CGRouteSegmentList m_segments;
    int m_references;
    int m_number;
    int m_changed;
    int m_pending;
};

class CGRouteSettingHolder {
public:
    CGRouteSettingHolder();
    ~CGRouteSettingHolder();
    CGRouteSettingHolder &operator=(const CGRouteSettingHolder &other) __asm__("FUN_09341404");
    void setAttributes(int visible, int color, int style, int enabled) __asm__("FUN_09341038");
    void copySetting(const CGRouteSettingHolder &other) __asm__("FUN_09341ba0");
    void setPriority(int priority) __asm__("FUN_093410c4");
    void setWidth(int width) __asm__("FUN_0934112c");
    void removeUnselected() __asm__("FUN_09341774");
    void clearSelection() __asm__("FUN_09341ab0");

    void setSegment(unsigned first, unsigned last, int visible, int color, int style, int enabled)
        __asm__("FUN_093417c4");
    int isDummy() const;

private:
    void apply(CGRouteAttributes *attributes, int visible, int color, int style, int enabled) __asm__("FUN_09340ff4");
    void release() __asm__("FUN_093413a0");

    CGRouteSetting *m_setting;
};

#endif
