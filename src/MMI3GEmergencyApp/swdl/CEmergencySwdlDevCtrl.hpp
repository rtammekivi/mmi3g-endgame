#ifndef CEMERGENCYSWDLDEVCTRL_HPP
#define CEMERGENCYSWDLDEVCTRL_HPP

#include "onoff/CEmergencyOnOffDevCtrl.hpp"

class CEmergencySwdlDevCtrl : public CHBComponentThread
{
private:
    Int32 mData[212];

public:
    CEmergencySwdlDevCtrl();
    virtual ~CEmergencySwdlDevCtrl();
};

#endif
