#ifndef CGIRCCONFIG_HPP
#define CGIRCCONFIG_HPP

#include "framework/core/tscontainers/CHBString.hpp"

namespace GIrc
{
class CGIrcConfigStorage;

class CGIrcConfig
{
protected:
    CGIrcConfigStorage* mpStorage;
    CHBString msApplicationPrefix;
public:
    CGIrcConfig();
    ~CGIrcConfig();
    void setPrefix(char const*);
    Int32 getPriority() const;
    Int32 getVerbosity() const;
    Int32 getIntValue(char const*, Int32) const;
    Int32 getIntValue(CHBString const&, Int32) const;
    CHBString const& getStringValue(char const*, CHBString const&) const;
    CHBString const& getStringValue(CHBString const&, CHBString const&) const;
    void addApplicationValue(char const*, CHBString const&);
    void addApplicationValue(char const*, Int32);
    void readConfigFile(char const*);
    void reportWrongParameter(char const*) const;
    void dumpValues();
protected:
    CHBString const& getValue(char const*) const;
private:
    CGIrcConfig(CGIrcConfig const&);
    CGIrcConfig& operator=(CGIrcConfig const&);
};

}

#endif
