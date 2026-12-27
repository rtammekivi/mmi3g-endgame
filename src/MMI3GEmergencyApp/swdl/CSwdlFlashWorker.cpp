#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CSwdlFlashWorker.hpp"
#include "swdl/SwdlAssert.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_execute);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_eraseFlash);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_programFlash);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_verifyFlash);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_writeSignature);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_calcCrc32);
TRACE_SCOPE_DEF(project_devctrl_swdl_CSwdlFlashWorker_processEnd);

CSwdlFlashWorker::CSwdlFlashWorker(CSwdlFlashParam const& param)
    : CGSwdlProgressBase(0, 3, 3),
      mCrc(true),
      mBlock(0),
      mParam(param),
      mIsStopped(false),
      mDone(0),
      mRemaining(0),
      mpBuffer(0)
{
}

CSwdlFlashWorker::~CSwdlFlashWorker()
{
    if (mpBuffer != 0)
    {
        delete[] mpBuffer;
        mpBuffer = 0;
    }
}

void CSwdlFlashWorker::processEnd(Int32 result)
{
    TRACE_SCOPE(project_devctrl_swdl_CSwdlFlashWorker_processEnd);
    localTraceServerScope.sendFormattedMessage("CSwdlFlashWorker::processEnd with %d", result);
    if (result == 0xffff)
    {
        mPercent = 100;
    }
    mIsStopped = true;
    mDone = 0;
    finish(result, 0);
}

bool CSwdlFlashWorker::isSignatureNeeded() const
{
    return mParam.getChecksums().size() == 0;
}

CSwdlFlashParam::CSwdlFlashParam(Int32 mode, UInt32 address, UInt32 size, UInt8* pBuffer,
    THBVector<UInt32> const* pChecksums, Int32 checkImages)
    : mMode(mode),
      mAddress(address),
      mSize(size),
      mpBuffer(pBuffer),
      mCheckImages(checkImages)
{
    if (pChecksums != 0)
    {
        mChecksums = *pChecksums;
    }
}

CSwdlFlashParam::CSwdlFlashParam(CSwdlFlashParam const& param)
    : mMode(param.mMode),
      mAddress(param.mAddress),
      mSize(param.mSize),
      mpBuffer(param.mpBuffer),
      mCheckImages(param.mCheckImages),
      mChecksums(param.mChecksums)
{
#line 419
    HB_CHEAP_VERIFY(mSize != 0);
}

CSwdlFlashParam::~CSwdlFlashParam()
{
}
