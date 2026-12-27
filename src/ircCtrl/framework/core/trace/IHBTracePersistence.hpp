#ifndef IHBTRACEPERSISTENCE_HPP
#define IHBTRACEPERSISTENCE_HPP

#include "framework/core/stream/CHBByteStream.hpp"

class IHBTracePersistence
{
public:
    IHBTracePersistence();
    virtual ~IHBTracePersistence();
    virtual void load(char const* pKey, CHBByteStream& stream) = 0;
    virtual void store(char const* pKey, CHBByteStream& stream) = 0;
    virtual void kill(char const* pKey) = 0;
    virtual bool isKillRequired() const = 0;
private:
    IHBTracePersistence(IHBTracePersistence const&);
    IHBTracePersistence& operator=(IHBTracePersistence const&);
};

#endif
