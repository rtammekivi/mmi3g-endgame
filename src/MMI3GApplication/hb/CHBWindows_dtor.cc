/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBWindowBaseD2Ev=0x09243fb4 _ZN17CHBDrawableWindowD1Ev=0x0924389c _ZTV17CHBDrawableWindow=0x099f04d0 _ZN23CHBImplementationWindowD2Ev=0x09243f1c _ZN15CHBBitmapWindowD1Ev=0x09243c20 _ZTV15CHBBitmapWindow=0x099f04e8 */
#pragma interface

class CHBWindowBase {
public:
    virtual ~CHBWindowBase();

private:
    char m_state[4];
};

class CHBWindowRange {
public:
    ~CHBWindowRange()
    {
        m_begin = 0;
        m_end = 0;
    }

private:
    char m_window[12];
    int m_begin;
    int m_end;
};

class CHBImplementationWindow {
public:
    virtual ~CHBImplementationWindow();

private:
    char m_state[8];
};

class CHBDrawableWindow : public CHBWindowBase {
public:
    virtual ~CHBDrawableWindow();

private:
    CHBWindowRange m_range;
};

class CHBBitmapWindow : public CHBImplementationWindow {
public:
    virtual ~CHBBitmapWindow();

private:
    CHBWindowRange m_range;
};

CHBDrawableWindow::~CHBDrawableWindow()
{
}

CHBBitmapWindow::~CHBBitmapWindow()
{
}
