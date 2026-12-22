#ifndef CBROWSERSCROLLBARCONFIG_H
#define CBROWSERSCROLLBARCONFIG_H

#pragma interface

#include "CHBString.h"

struct CBrowserBarConfig {
    int m_color;
    int m_4;
    int m_thickness;
    int m_left;
    int m_right;
    int m_top;
    int m_bottom;
    int m_headSize;
    int m_minimumBodySize;
    int m_tailSize;
    CHBString m_headPicture;
    CHBString m_bodyPicture;
    CHBString m_tailPicture;
    int m_location;
    int m_56[18];
    int m_hidden;
};

struct CBrowserScrollbarConfig {
    CBrowserScrollbarConfig(const CBrowserScrollbarConfig &other);
    ~CBrowserScrollbarConfig();

    CBrowserBarConfig m_vertical;
    CBrowserBarConfig m_horizontal;
    int m_cornerColor;
};

class CBrowserPicture {
public:
    CBrowserPicture(const CHBString &name);
    ~CBrowserPicture();
    int read() __asm__("FUN_08f8d29c");
    char *data() const { return m_data; }
    char *pixels() const { return m_data + 4; }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_0;
    char *m_data;
    int m_8;
    int m_width;
    int m_height;
    int m_20;
};

#endif
