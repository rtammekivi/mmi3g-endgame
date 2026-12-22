#ifndef CNAVTRAILID_H
#define CNAVTRAILID_H

#pragma interface

struct SNavCoreTrailId {
    int m_0[4];
};

class CNavTrailId {
public:
    CNavTrailId(const CNavTrailId &other);
    ~CNavTrailId();
    void convert(SNavCoreTrailId *id) const __asm__("FUN_08e595e4");

private:
    int m_0[5];
};

#endif
