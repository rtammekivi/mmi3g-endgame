#ifndef CSWDLFLASHWORKER_HPP
#define CSWDLFLASHWORKER_HPP

#include "framework/core/oswrapper/CHBWorkerThread.hpp"
#include "swdl/CGSwdlProgressBase.hpp"
#include "swdl/CSwdlFlash.hpp"

class CSwdlFlashWorker : public CHBWorkerThread, public CGSwdlProgressBase
{
private:
    CSwdlCrc32 mCrc;
    Int32 mBlock;
    CSwdlFlash mFlash;
    CSwdlFlashParam mParam;
    bool mIsStopped;
    UInt32 mDone;
    UInt32 mRemaining;
    UInt8* mpBuffer;

    bool isSignatureNeeded() const;
    void processEnd(Int32 result);

public:
    CSwdlFlashWorker(CSwdlFlashParam const& param);
    virtual ~CSwdlFlashWorker();
    virtual Int32 execute();
};

#endif
