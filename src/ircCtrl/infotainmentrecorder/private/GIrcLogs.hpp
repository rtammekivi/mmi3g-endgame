#ifndef GIRCLOGS_HPP
#define GIRCLOGS_HPP

#include "framework/core/oswrapper/CHBMutex.hpp"

namespace GIrc
{
extern bool becker_only;
extern bool noFblockKeylist;
extern bool read_8bit_timerid;
extern CHBMutex filemutex;
extern CHBMutex triggermutex;
}

#endif
