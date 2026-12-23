#ifndef CGNAMINGTEXT_H
#define CGNAMINGTEXT_H

#pragma interface

class CGNamingText {
    friend class CGMapStyleRoadSign;

public:
    CGNamingText();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual unsigned capacity() const = 0;
    virtual void destroy() = 0;
    virtual const unsigned *text() const = 0;
    virtual unsigned *data() = 0;
    void copy(const CGNamingText &other) __asm__("FUN_0927df0c");
    unsigned length() const { return m_length; }

protected:
    unsigned m_length;
};

template <unsigned Capacity> class CGNamingTextBuffer : public CGNamingText {
public:
    CGNamingTextBuffer() {}
    virtual unsigned capacity() const;
    virtual void destroy();
    virtual const unsigned *text() const;
    virtual unsigned *data();

private:
    unsigned m_text[Capacity];
};

enum { ShortTextCapacity = 10, MediumTextCapacity = 50, LongTextCapacity = 80 };

extern template class CGNamingTextBuffer<ShortTextCapacity>;
extern template class CGNamingTextBuffer<MediumTextCapacity>;
extern template class CGNamingTextBuffer<LongTextCapacity>;

#endif
