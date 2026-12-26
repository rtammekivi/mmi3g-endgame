#include <stdio.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/containers/THBHashArray.hpp"
#include "infotainmentrecorder/GIrcTypes.hpp"
#include "infotainmentrecorder/private/IrcUtil.hpp"

inline UInt32 hash(CHBString const& str)
{
    char const* __s = str.getBuffer();
    UInt32 __h = 0;
    for (; *__s; ++__s)
    {
        __h = (__h << 2) + __h + *__s;
    }
    return __h;
}

namespace GIrc
{
class CGIrcConfigStorage : public THBHashArray<CHBString, CHBString>
{
public:
    CGIrcConfigStorage();
};

CGIrcConfigStorage::CGIrcConfigStorage()
    : THBHashArray<CHBString, CHBString>("", 128)
{
}

#line 37
CGIrcConfig::CGIrcConfig()
    : mpStorage(new CGIrcConfigStorage())
{
    HB_CHEAP_ASSERT(mpStorage != 0);
}

void CGIrcConfig::setPrefix(char const* pApplicationPrefix)
{
    if (strlen(pApplicationPrefix) > 0)
    {
        msApplicationPrefix.format("%s.", pApplicationPrefix);
    }
    else
    {
        msApplicationPrefix = CHBString::null;
    }
}

CGIrcConfig::~CGIrcConfig()
{
    delete mpStorage;
    mpStorage = 0;
}

CHBString const& CGIrcConfig::getValue(char const* name) const
{
    CHBString sParmName;
    sParmName.format("%s%s", msApplicationPrefix.getBuffer(), name);
    return (*mpStorage)[sParmName];
}

CHBString const& CGIrcConfig::getStringValue(CHBString const& name, CHBString const& defaultValue) const
{
    return getStringValue(name.getBuffer(), defaultValue);
}

CHBString const& CGIrcConfig::getStringValue(char const* name, CHBString const& defaultValue) const
{
    CHBString const& rValue = getValue(name);
    if (rValue.isEmpty())
    {
        return defaultValue;
    }
    return rValue;
}

Int32 CGIrcConfig::getIntValue(CHBString const& name, Int32 defaultValue) const
{
    return getIntValue(name.getBuffer(), defaultValue);
}

Int32 CGIrcConfig::getIntValue(char const* name, Int32 defaultValue) const
{
    CHBString const& rValue = getValue(name);
    if (rValue.isEmpty())
    {
        return defaultValue;
    }
    return parseInt32Value(rValue.getBuffer());
}

void CGIrcConfig::addApplicationValue(char const* name, CHBString const& value)
{
    CHBString sParmName;
    sParmName.format("%s%s", msApplicationPrefix.getBuffer(), name);
    mpStorage->insert(sParmName, value);
}

void CGIrcConfig::addApplicationValue(char const* name, Int32 value)
{
    CHBString sValue;
    sValue.format("%d", value);
    addApplicationValue(name, sValue);
}

Int32 CGIrcConfig::getPriority() const
{
    return getIntValue("Priority", 10);
}

Int32 CGIrcConfig::getVerbosity() const
{
    return getIntValue("Verbosity", 0);
}

void CGIrcConfig::reportWrongParameter(char const* name) const
{
    CHBString const sValue = getValue(name);
    if (sValue.isEmpty())
    {
        if (gi32VerboseLevel > 0) printError("missing parameter %s%s\n", msApplicationPrefix.getBuffer(), name);
    }
    else
    {
        if (gi32VerboseLevel > 0)
            printError("wrong parameter %s%s = %s\n", msApplicationPrefix.getBuffer(), name, sValue.getBuffer());
    }
}

void CGIrcConfig::readConfigFile(char const* path)
{
    if (path)
    {
        CFileContents* pCfgFile = new CFileContents(path);
        if (pCfgFile)
        {
            if (!pCfgFile->mpFirst)
            {
                delete pCfgFile;
                return;
            }
            Int32 const bufferSize = 256;
            char name[bufferSize];
            char value[bufferSize];
            CHBString sName;
            CHBString sValue;
            name[0] = 0;
            value[0] = 0;
            while (pCfgFile->scanLine(name, value) == 0)
            {
                if (name[0])
                {
                    sName = CHBString(name).trim();
                    if (static_cast<char>(sName[0]) != '#')
                    {
                        mpStorage->insert(sName, CHBString(value).trim());
                    }
                }
            }
            if (getVerbosity() > 3)
            {
                dumpValues();
            }
            delete pCfgFile;
        }
    }
}

void CGIrcConfig::dumpValues()
{
    if (mpStorage)
    {
        CHBString key;
        CHBString value;
        for (CHBHashArrayItem* pPair = mpStorage->firstItem(); pPair; pPair = mpStorage->nextItem(pPair))
        {
            printf("%s\t=\t%s\n", mpStorage->getKey(pPair).getBuffer(), mpStorage->getValue(pPair).getBuffer());
        }
    }
}
}
