#ifndef THBREFCOUNTPOINTER_HPP
#define THBREFCOUNTPOINTER_HPP

template <class T>
class THBRefCountPointer
{
private:
    T* pointee;

public:
    THBRefCountPointer(T* realPtr = 0);
    THBRefCountPointer(THBRefCountPointer<T> const& rhs);
    ~THBRefCountPointer();
    THBRefCountPointer<T>& operator=(THBRefCountPointer<T> const& rhs);
    THBRefCountPointer<T>& operator=(T* realPtr);
    void reset();
    operator T*() const;
    T* operator->() const;
    T& operator*() const;
};

template <class T>
THBRefCountPointer<T>::THBRefCountPointer(T* realPtr)
    : pointee(realPtr)
{
    if (pointee != 0)
    {
        pointee->addReference();
    }
}

template <class T>
THBRefCountPointer<T>::THBRefCountPointer(THBRefCountPointer<T> const& rhs)
    : pointee(rhs.pointee)
{
    if (pointee != 0)
    {
        pointee->addReference();
    }
}

template <class T>
THBRefCountPointer<T>::~THBRefCountPointer()
{
    if (pointee != 0)
    {
        pointee->removeReference();
    }
}

template <class T>
void THBRefCountPointer<T>::reset()
{
    if (pointee != 0)
    {
        pointee->removeReference();
        pointee = 0;
    }
}

template <class T>
inline THBRefCountPointer<T>::operator T*() const
{
    return pointee;
}

template <class T>
inline T* THBRefCountPointer<T>::operator->() const
{
    return pointee;
}

template <class T>
inline T& THBRefCountPointer<T>::operator*() const
{
    return *pointee;
}

template <class T>
THBRefCountPointer<T>& THBRefCountPointer<T>::operator=(THBRefCountPointer<T> const& rhs)
{
    return *this = rhs.pointee;
}

template <class T>
THBRefCountPointer<T>& THBRefCountPointer<T>::operator=(T* realPtr)
{
    if (pointee != realPtr)
    {
        if (pointee != 0)
        {
            pointee->removeReference();
        }
        pointee = realPtr;
        if (pointee != 0)
        {
            pointee->addReference();
        }
    }
    return *this;
}

#endif
