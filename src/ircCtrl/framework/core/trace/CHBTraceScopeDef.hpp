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

#endif
