#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
void CSenProxy::SetDirection(int a, int b)
{
    SenCmd c;
    c.type = 4;
    c.pair = *(SenPair *)&a;
    Send(&c);
}

void CSenProxy::SetVec(float x, float y, float z)
{
    SenCmd c;
    c.type = 5;
    c.vec = *(SenVec *)&x;
    Send(&c);
}


void CDrAdapter::Log(int kind, const char *fmt, va_list ap)
{
    if (!multicoreActive())
        return;
    switch (kind) {
    case 0:
        multicoreOutput(97, 1, fmt, ap);
        break;
    case 1:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 2:
        multicoreOutput(50, 2, fmt, ap);
        break;
    case 3:
        multicoreOutput(50, 2, fmt, ap);
        break;
    case 4:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 5:
        multicoreOutput(50, 1, fmt, ap);
        break;
    case 6:
        multicoreOutput(50, 2, fmt, ap);
        break;
    }
}


void SenOdo::Reset()
{
    m0 = 0;
    m8 = 0;
    ma = 0;
    mc = 0;
    m10 = 0;
    m14[0] = 0.0f;
    m14[1] = 0.0f;
    m14[2] = 0.0f;
    m14[3] = 0.0f;
    m14[4] = 0.0f;
    m14[5] = 0.0f;
    m14[6] = 0.0f;
    m14[7] = 0.0f;
    m14[8] = 0.0f;
    m14[9] = 0.0f;
    m14[10] = 0.0f;
    m14[11] = 0.0f;
    m14[12] = 0.0f;
}

#define DR_FILE "/HBpersistency/DeadReckoning_Calibration.bin"

void CDrAdapter::Save(const char *p, int n)
{
    int fd = open(DR_FILE, O_WRONLY | O_CREAT, 0600);
    if (fd < 0) {
        traceOut(50, 1, "Open %s for write failed, errno %d\n", DR_FILE, errno);
        return;
    }
    do {
        int w = write(fd, p, n);
        n -= w;
        p += w;
    } while (n != 0);
    close(fd);
    traceOut(50, 2, "Write Dead Reckoning persistent data to %s finished\n", DR_FILE);
}

void CDrAdapter::Load(char *p, int *n)
{
    int fd = open(DR_FILE, O_RDONLY, 0);
    if (fd < 0) {
        traceOut(50, 1, "Open %s for read failed, errno %d\n", DR_FILE, errno);
        return;
    }
    int done = 0;
    int left = *n;
    *n = 0;
    do {
        int r = read(fd, p, left);
        if (r == 0)
            done = 1;
        p += r;
        *n += r;
        left -= r;
    } while (!done && left > 0);
    close(fd);
    traceOut(50, 2, "Load Dead Reckoning persistent data from %s finished\n", DR_FILE);
}

CDrLogCodec::CDrLogCodec(int period) : mOut(0), mSize(0), mBits(), mPrev(), mPrevLen(0), mCount(0), mPeriod(period & 0x7f),
    mStart(0)
{
}

void CDrLogCodec::Begin(unsigned id, char *buf, int size)
{
    mOut = buf;
    mSize = size;
    bitWriterInit(&mBits, buf, size);
    int bits = 14;
    if (id < 0x80)
        bits = 7;
    bitPut(&mBits, id, bits);
    bitPut(&mBits, mCount, 7);
    mStart = (bits + 13) / 7;
}

int CDrLogCodec::Finish()
{
    if (!bitFinish(&mBits))
        return 0;
    int n = strlen(mOut);
    if (n > 511) {
        mOut[511] = 0;
        n = 511;
    }
    if (mCount == 0) {
        strcpy(mPrev.d, mOut);
        mPrevLen = n;
    } else {
        if (mPrevLen < n) {
            int i;
            for (i = mPrevLen; i < n; i++)
                mPrev.d[i] = '%';
            mPrevLen = i;
            mPrev.d[mPrevLen] = 0;
        } else if (n < mPrevLen) {
            int i;
            for (i = n; i < mPrevLen; i++)
                mOut[i] = '%';
            mOut[i] = 0;
            mPrevLen = n;
        }
        for (int i = mStart; i <= 511 && mOut[i]; i++) {
            char c = mOut[i];
            mOut[i] = (((mPrev.d[i] - 37) ^ (c - 37)) & 0x7f) + 37;
            mPrev.d[i] = c;
        }
        mPrev.d[mPrevLen] = 0;
    }
    if (mCount++ >= mPeriod)
        mCount = 0;
    rleEncode(mOut);
    return 1;
}

struct CDrLog {
    CDrLog(int ch) : m0(0), m4(0), mCodec(ch) {}
    int m0;
    int m4;
    CDrLogCodec mCodec;
};



int cmdKalmanReset(const char *arg, const char *arg2)
{
    CDrCmd c;
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SEKR_aclineCmd : %s", arg ? arg : "?");
        c.type = 2;
        c.id = gResetId;
        c.len = 0;
        gSensor->dispatch(&c);
        o->unlock();
    } else {
        traceOut(48, 2, "SEKR command ignored NULL SensorAdapter ptr");
    }
    return 0;
}

int cmdMismatch(const char *arg, const char *arg2)
{
    CDrCmd c;
    if (gSensor != 0) {
        CIOSObject *o = rootObject()->member(0x7c000003);
        o->lock(-1);
        traceOut(48, 2, "SEMISS_aclineCmd : %s", arg ? arg : "?");
        c.type = 3;
        c.id = gResetId;
        c.len = 0;
        c.i = 0;
        gSensor->dispatch(&c);
        o->unlock();
    } else {
        traceOut(48, 2, "SEMISS command ignored NULL SensorAdapter ptr");
    }
    return 0;
}


void CDrAdapter::Send(SenCmd *c)
{
    switch (c->type) {
    case 1:
        LogOdo(&c->odo);
        break;
    case 2:
        SetGpsData(&c->gps);
        break;
    case 3:
        m10d0 = c->i;
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        break;
    case 10:
        break;
    }
}


int CDrLog::Encode(const SenRec *r, char *buf, int size)
{
    int ret = 0;
    if (size > 7) {
        CDrLogCodec *c = &mCodec;
        char *out = buf + 5;
        c->Begin(90, out, size - 6);
        BitWriter *w = &c->mBits;
        bitPut(w, 0, 7);
        bitPut(w, r->a0, 14);
        bitPut(w, r->a4, 14);
        bitPut(w, r->a8, 14);
        bitPut(w, r->aa, 7);
        bitPut(w, r->ac, 28);
        bitPut(w, r->b0, 14);
        bitPut(w, r->b4, 32);
        bitPut(w, r->d38, 32);
        bitPut(w, r->d3c, 32);
        bitPut(w, r->c[0], 32);
        bitPut(w, r->c[1], 32);
        bitPut(w, r->c[2], 32);
        bitPut(w, r->c[3], 32);
        bitPut(w, r->c[4], 32);
        bitPut(w, r->c[5], 32);
        bitPut(w, r->c[6], 32);
        bitPut(w, r->c[7], 32);
        bitPut(w, r->d40, 32);
        bitPut(w, r->d44, 32);
        if (c->Finish()) {
            int n = strlen(out);
            unsigned short crc = crc16((const unsigned char *)out, n);
            buf[0] = 0xa7;
            buf[1] = 0x27;
            buf[2] = 9;
            buf[3] = (crc & 0x3f) + 0x30;
            buf[4] = ((crc >> 6) & 0x3f) + 0x30;
            buf[n + 5] = 10;
            buf[n + 6] = 0;
            return 1;
        }
        return ret;
    }
    return ret;
}

