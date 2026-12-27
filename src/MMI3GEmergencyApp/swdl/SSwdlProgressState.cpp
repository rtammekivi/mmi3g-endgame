#include "swdl/SSwdlProgressState.hpp"

SSwdlProgressState::SSwdlProgressState()
    : mPercent(0),
      mTotalPercent(0),
      mError(0),
      mProcess(0),
      mNumProcesses(0),
      mLastError(0)
{
}
