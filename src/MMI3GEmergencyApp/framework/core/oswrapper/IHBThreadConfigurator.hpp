#ifndef IHBTHREADCONFIGURATOR_HPP
#define IHBTHREADCONFIGURATOR_HPP

#include "framework/core/oswrapper/HBOSTypes.hpp"

class IHBThreadConfigurator
{
public:
    IHBThreadConfigurator();
    virtual ~IHBThreadConfigurator();
    virtual HBOSTypes::SHBThreadParam getThreadParam(HBOSTypes::ThreadContextID thread) const = 0;
};

#endif
