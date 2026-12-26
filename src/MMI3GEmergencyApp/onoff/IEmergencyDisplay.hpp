#ifndef IEMERGENCYDISPLAY_HPP
#define IEMERGENCYDISPLAY_HPP

#include "framework/core/base/HBTypes.h"

class IEmergencyDisplay
{
public:
    IEmergencyDisplay();
    virtual ~IEmergencyDisplay();
    virtual bool init() = 0;
    virtual void redraw() = 0;
    virtual Int32 drawPicture(char const* pFileName) = 0;
    virtual void setDevice(char const* pText) = 0;
    virtual void setImage(char const* pText) = 0;
    virtual void setPhase(char const* pText) = 0;
    virtual void setMessage(char const* pText) = 0;
    virtual void setHeadline(char const* pText) = 0;
    virtual void setProgress(Int32 percent) = 0;
    virtual void setError(bool isError) = 0;
    virtual void setBlocked(bool isBlocked) = 0;
};

#endif
