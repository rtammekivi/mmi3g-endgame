/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25TCdmDirectoryIteratorBaseD2Ev=0x08e8eac0 _ZN21TCdmDirectoryIteratorD1Ev=0x08e8eae0 _ZTV21TCdmDirectoryIterator=0x09878790 _ZN13CNavCoreMutexD2Ev=0x08ec1cd0 _ZN16CSISAdaptorMutexD1Ev=0x08ea2b58 _ZTV16CSISAdaptorMutex=0x0987f44c _ZN16CPathPossibilityD2Ev=0x08ee9868 _ZN17CUturnPossibilityD1Ev=0x08eeaccc _ZTV17CUturnPossibility=0x09917e64 _ZN10CXacSourceD2Ev=0x08f4ac9c _ZN13CXacHnrSourceD1Ev=0x08f4ab18 _ZTV13CXacHnrSource=0x09929f44 */
#pragma interface

class TCdmDirectoryIteratorBase {
public:
    virtual ~TCdmDirectoryIteratorBase();
};

class TCdmDirectoryIterator : public TCdmDirectoryIteratorBase {
public:
    virtual ~TCdmDirectoryIterator();
};

class CNavCoreMutex {
public:
    virtual void slot0();
    virtual void slot1();
    virtual ~CNavCoreMutex();
};

class CSISAdaptorMutex : public CNavCoreMutex {
public:
    virtual ~CSISAdaptorMutex();
};

class CPathPossibility {
public:
    virtual ~CPathPossibility();
};

class CUturnPossibility : public CPathPossibility {
public:
    virtual ~CUturnPossibility();
};

class CXacSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual ~CXacSource();
};

class CXacHnrSource : public CXacSource {
public:
    virtual ~CXacHnrSource();
};

TCdmDirectoryIterator::~TCdmDirectoryIterator()
{
}

CSISAdaptorMutex::~CSISAdaptorMutex()
{
}

CUturnPossibility::~CUturnPossibility()
{
}

CXacHnrSource::~CXacHnrSource()
{
}
