#ifndef CGMAPLAYERWINDOW_H
#define CGMAPLAYERWINDOW_H

#pragma interface

class CSGMapWindowId {
public:
    CSGMapWindowId(int id);
    int value() const __asm__("FUN_080d2bde");
    int operator==(const CSGMapWindowId &other) const __asm__("FUN_080d2bf0");

private:
    int m_id;
};

struct CSGMapExtent {
    CSGMapExtent(int width, int height) : m_width(width), m_height(height) {}
    CSGMapExtent(const CSGMapExtent &other) : m_width(other.m_width), m_height(other.m_height) {}
    ~CSGMapExtent() {}

    void setWidth(int width) { m_width = width; }
    void setHeight(int height) { m_height = height; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

    bool operator==(const CSGMapExtent &other) const { return m_width == other.m_width && m_height == other.m_height; }

    int m_width;
    int m_height;
};

extern CSGMapExtent invalidExtent __asm__("d_09a64004");

struct CGMapLayerArea {
    CGMapLayerArea(const CSGMapExtent &position, const CSGMapExtent &size);

    CSGMapExtent m_position;
    CSGMapExtent m_size;
};

class CGMapLayerWindow {
public:
    CGMapLayerWindow(int id, int displayable, int isTransparent, const CSGMapExtent &fixedSize);
    ~CGMapLayerWindow();
    const CSGMapWindowId &id() const __asm__("FUN_08d5d0d6");
    const CGMapLayerArea &area() const __asm__("FUN_08d5d0e8");
    void setVisible(int isVisible) __asm__("FUN_08d5d0f8");
    int isVisible() const __asm__("FUN_08d5d108");
    int displayable() const __asm__("FUN_08d5d118");
    int isUpdating() const __asm__("FUN_08d5d128");
    void setUpdating(int isUpdating) __asm__("FUN_08d5d138");
    int isTransparent() const __asm__("FUN_08d5d148");
    void setRegistered(int isRegistered) __asm__("FUN_08d5d158");
    int isRegistered() const __asm__("FUN_08d5d168");
    const CSGMapExtent &fixedSize() const __asm__("FUN_08d5d178");
    const CSGMapExtent &size() const __asm__("FUN_08d5d18c");
    void setArea(const CGMapLayerArea &area) __asm__("FUN_08d5d1c0");

private:
    CGMapLayerArea m_area;
    CSGMapWindowId m_id;
    int m_isVisible;
    int m_displayable;
    int m_isUpdating;
    int m_isTransparent;
    int m_isRegistered;
    CSGMapExtent m_fixedSize;
};

#endif
