#ifndef CDISPLAYABLE_H
#define CDISPLAYABLE_H

enum DisplayableID {
    DISPLAYABLE_INVALID = -1,
    DISPLAYABLE_SPLASHSCREEN = 0,
    DISPLAYABLE_RESERVED = 15,
    DISPLAYABLE_HMI = 16,
    DISPLAYABLE_REAR_VIEW_CAMERA = 17,
    DISPLAYABLE_BROWSER = 18,
    DISPLAYABLE_MAP_VIEWER = 19,
    DISPLAYABLE_MAP_ROUTE_GUIDANCE = 20,
    DISPLAYABLE_MAP_INTERSECTION_VIEW = 21,
    DISPLAYABLE_MAP_3D_INTERSECTION_VIEW = 22,
    DISPLAYABLE_MAP_JUNCTION_VIEW = 23,
    DISPLAYABLE_MAP_LANDMARK_VIEW = 24,
    DISPLAYABLE_DVD_VIDEO = 25,
    DISPLAYABLE_TV_TUNER = 26,
    DISPLAYABLE_AMI = 27,
    DISPLAYABLE_OPS = 28,
    DISPLAYABLE_TV_AUX1 = 29,
    DISPLAYABLE_TV_AUX2 = 30,
    DISPLAYABLE_TV_VIDEOTEXT = 31,
    DISPLAYABLE_SIDE_VIEW_CAMERA = 32,
    DISPLAYABLE_LAST_ELEMENT = 33
};

class CDisplayable {
public:
    DisplayableID getID() const __asm__("FUN_085ee25c");
    bool isExternalVideo() const __asm__("FUN_085ee210");
    static bool isExternalVideoID(const DisplayableID &id) __asm__("FUN_085f0198");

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
    int getOpacity(const int &display) const __asm__("FUN_085eeaf8");
    void setOpacity(const int &display, const int &opacity) __asm__("FUN_085eec20");
    void restoreOpacity(const int &display, const int &opacity) __asm__("FUN_085eebb8");
    void setPosition(const int &display, const int &x, const int &y) __asm__("FUN_085eea88");

private:
    DisplayableID m_id;
    int m_data[16];
};

class CDisplay {
public:
    int getID() const __asm__("FUN_085ef9f8");
    void setBrightnessOffset(const int &offset) __asm__("FUN_085efb1c");
    void setPowerState(const int &state) __asm__("FUN_085efa30");
    int getPowerState() const __asm__("FUN_085efab8");
    int getContext() const __asm__("FUN_085efbbc");
    void setContext(int context) __asm__("FUN_085efb58");
    int getOverride() const __asm__("FUN_085efc30");
    void setOverride(const DisplayableID &id) __asm__("FUN_085efbf4");

private:
    int m_data[5];
};

class CDisplayContext {
public:
    int getID() const __asm__("FUN_085eda88");
    int count() const __asm__("FUN_085eda50");
    CDisplayable *getDisplayable(const int &index) const __asm__("FUN_085eddf4");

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
