#ifndef CHBTRACESCOPEDEF_HPP
#define CHBTRACESCOPEDEF_HPP

#include "framework/core/base/HBTypes.h"

class CHBTraceScopeDef
{
private:
    char const* const mpName;
    UInt8 mFilter;
    UInt8 mMedia;
    UInt8 mEventCode;
    UInt16 mID;

public:
    CHBTraceScopeDef(char const* pName);
    CHBTraceScopeDef(char const* pName, UInt8 filter);
    CHBTraceScopeDef(char const* pName, UInt8 filter, UInt8 media);
    ~CHBTraceScopeDef();
    bool const isEnabled(UInt8 filter) const;
    char const* const getNamePtr() const;
    UInt8 const getFilter() const;
    void setFilter(UInt8 filter);
    UInt8 const getMedia() const;
    void setMedia(UInt8 media);
    void setEventCode(UInt8 eventCode);
    UInt8 getEventCode() const;
    UInt16 const getID() const;

private:
    CHBTraceScopeDef();
    CHBTraceScopeDef(CHBTraceScopeDef const&);
    CHBTraceScopeDef& operator=(CHBTraceScopeDef const&);
};

inline bool const CHBTraceScopeDef::isEnabled(UInt8 filter) const
{
    return (mFilter & filter) != 0;
}

inline char const* const CHBTraceScopeDef::getNamePtr() const
{
    return mpName;
}

inline UInt8 const CHBTraceScopeDef::getFilter() const
{
    return mFilter;
}

inline void CHBTraceScopeDef::setFilter(UInt8 filter)
{
    mFilter = filter;
}

inline UInt8 const CHBTraceScopeDef::getMedia() const
{
    return mMedia;
}

inline void CHBTraceScopeDef::setMedia(UInt8 media)
{
    mMedia = media;
}

inline void CHBTraceScopeDef::setEventCode(UInt8 eventCode)
{
    mEventCode = eventCode;
}

inline UInt8 CHBTraceScopeDef::getEventCode() const
{
    return mEventCode;
}

inline UInt16 const CHBTraceScopeDef::getID() const
{
    return mID;
}

#endif
