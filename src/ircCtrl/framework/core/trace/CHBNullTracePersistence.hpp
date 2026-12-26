#ifndef CHBNULLTRACEPERSISTENCE_HPP
#define CHBNULLTRACEPERSISTENCE_HPP

#include "framework/core/trace/IHBTracePersistence.hpp"

class CHBNullTracePersistence : public IHBTracePersistence
{
public:
    static CHBNullTracePersistence sInstance;
    virtual ~CHBNullTracePersistence();
    virtual void load(char const* pKey, CHBByteStream& stream);
    virtual void store(char const* pKey, CHBByteStream& stream);
    virtual void kill(char const* pKey);
    virtual bool isKillRequired() const;
private:
    CHBNullTracePersistence();
};

#endif
