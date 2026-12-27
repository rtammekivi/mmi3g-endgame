#ifndef CHBPROCESS_HPP
#define CHBPROCESS_HPP

#include "framework/core/oswrapper/HBOperatingSystem.hpp"

class CHBProcess
{
public:
    static HBOSTypes::PID const getPid();
};

inline HBOSTypes::PID const CHBProcess::getPid()
{
    return HBOperatingSystem::getCurrentPID();
}

#endif
