#ifndef IRCUTIL_HPP
#define IRCUTIL_HPP

#include "infotainmentrecorder/CGIrcConfig.hpp"

extern char* __progname;

namespace GIrc
{
extern Int32 gi32VerboseLevel;

void printError(char const* pFormat, ...);
void printLog(char const* pFormat, ...);
void printHexArray(char const* data, Int32 length, Int32 width);
void triggerShutdown(Int32 exitCode);
bool keepRunning();
Int32 getExitCode();
UInt32 getHundredthSecond();
UInt8 parseUInt8Value(char const* value);
Int8 parseInt8Value(char const* value);
UInt16 parseUInt16Value(char const* value);
UInt32 parseUInt32Value(char const* value);
Int32 parseInt32Value(char const* value);
UInt64 parseUInt64Value(char const* value);
CGIrcConfig* readArguments(Int32 argc, char** argv);
void setUpSignals();
void startIrcThread(void* (*pFunction)(void*), void* pArgument, CGIrcConfig* pConfig);
}

#endif
