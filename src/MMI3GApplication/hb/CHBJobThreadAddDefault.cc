/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CHBJobThread.h"

CHBJobId CHBJobThread::add(CHBJob *job)
{
    return add(job, 127);
}
