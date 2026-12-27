#ifndef SWDLMOUNTHELPER_HPP
#define SWDLMOUNTHELPER_HPP

#include "swdl/CASWDLMountWorker.hpp"

Int32 getMountFlags(bool isReadOnly, bool isForced, bool isRemount, bool isUnmount);
bool mountDevice(CSwdlMount const& mount);
bool remountDevice(CSwdlMount const& mount, bool isForced);
bool unmountDevice(CSwdlMount const& mount, bool isForced);

#endif
