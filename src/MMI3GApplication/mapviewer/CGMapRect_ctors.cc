/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _ZTV21CGMapAxisParallelRect=0x09833974 _ZTV16CGMapRotatedRect=0x098339bc _ZN13CGMapRectBaseC2Ev=0x08d36008 _ZN13CGMapRectBaseD2Ev=0x08d36020 _ZN21CGMapAxisParallelRectC1Ev=0x08d36ed8 _ZN16CGMapRotatedRectC1ERK21CGMapAxisParallelRect=0x08d38188 */
#pragma interface

struct CGMapRectPoint {
    CGMapRectPoint() : m_x(0), m_y(0) {}
    int x() const { return m_x; }
    int y() const { return m_y; }
    void setX(int x) { m_x = x; }
    void setY(int y) { m_y = y; }

    int m_x;
    int m_y;
};

struct CGMapRectSize {
    CGMapRectSize() : m_width(0), m_height(0) {}
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

class CGMapRectBase {
public:
    CGMapRectBase();
    virtual ~CGMapRectBase();
};

class CGMapAxisParallelRect : public CGMapRectBase {
public:
    CGMapAxisParallelRect();
    virtual ~CGMapAxisParallelRect();
    const CGMapRectPoint &origin() const { return m_origin; }
    const CGMapRectSize &size() const { return m_size; }

private:
    CGMapRectPoint m_origin;
    CGMapRectSize m_size;
};

class CGMapRotatedRect : public CGMapRectBase {
public:
    CGMapRotatedRect(const CGMapAxisParallelRect &rect);
    virtual ~CGMapRotatedRect();

private:
    void updateBounds() __asm__("FUN_08d38090");

    CGMapRectPoint m_corners[4];
    CGMapAxisParallelRect m_inner;
    CGMapAxisParallelRect m_outer;
};

CGMapAxisParallelRect::CGMapAxisParallelRect()
{
}

CGMapRotatedRect::CGMapRotatedRect(const CGMapAxisParallelRect &rect)
{
    m_corners[0].setX(rect.origin().x());
    m_corners[0].setY(rect.origin().y() + rect.size().height());
    m_corners[1].setX(rect.origin().x() + rect.size().width());
    m_corners[1].setY(rect.origin().y() + rect.size().height());
    m_corners[2].setX(rect.origin().x() + rect.size().width());
    m_corners[2].setY(rect.origin().y());
    m_corners[3].setX(rect.origin().x());
    m_corners[3].setY(rect.origin().y());
    updateBounds();
}
