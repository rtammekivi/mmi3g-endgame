#ifndef CAPROCESSTABLEHELPER_HPP
#define CAPROCESSTABLEHELPER_HPP

#include "swdl/CSwdlString.hpp"

class CAProcessTableHelper
{
private:
    char const* pidToName(char const* pProcessID, char* pBuffer);
    Int32 nameToPid(char const* pName);

public:
    CAProcessTableHelper();
    ~CAProcessTableHelper();
    bool isRunning(CSwdlString const& name);
};

#endif
