#ifndef CBROWSERSCROLLBAR_H
#define CBROWSERSCROLLBAR_H

#pragma interface

class CBrowserScrollbar {
public:
    CBrowserScrollbar();
    virtual ~CBrowserScrollbar();
    virtual void update(int position, int size, int range, int highlight, int hidden);
};

#endif
