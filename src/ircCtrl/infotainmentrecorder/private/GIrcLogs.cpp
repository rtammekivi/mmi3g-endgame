#include "infotainmentrecorder/private/GIrcLogs.hpp"

namespace GIrc
{
bool Triggers[64] = {false};
CHBMutex triggermutex(true, false);
CHBMutex filemutex(true, false);
bool read_8bit_timerid;
bool noFblockKeylist;
bool becker_only;
}
