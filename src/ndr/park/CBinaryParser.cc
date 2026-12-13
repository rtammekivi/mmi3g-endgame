int CBinaryParser::init()
{
    int r = -1;
    if (mSize > 2) {
        mSize -= 2;
        mData = (char *)malloc(mSize + 1);
        if (mData == 0) {
            debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
        } else {
            mPos = mData;
            read(mFd, mData, 2);
            int n = read(mFd, mData, mSize);
            close(mFd);
            if (mSize != n)
                debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
            else {
                mEnd = mData + mSize;
                r = 0;
            }
            return r;
        }
    }
    close(mFd);
    return -1;
}
