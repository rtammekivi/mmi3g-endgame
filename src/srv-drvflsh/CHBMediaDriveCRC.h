#ifndef CHBMEDIADRIVECRC_H
#define CHBMEDIADRIVECRC_H

class CHBMediaDriveCRC
{
public:
    enum CRCTypes
    {
        eCRC16 = 1,
        eCRC32,
        eCRCXModem,
        eCRCZModem16,
        eSum,
        eRightRotatedSum
    };

    class CHBCRCLookupTable
    {
    public:
        CHBCRCLookupTable(unsigned int size, unsigned int polynom, unsigned int width, bool reflected);
        virtual ~CHBCRCLookupTable();

        unsigned int getValue(unsigned int index) const
        {
            unsigned int value = 0;
            if (mpTable != 0 && mSize > index)
                value = mpTable[index];
            return value;
        }

    private:
        void initTable(unsigned int polynom, unsigned int width, bool reflected);

        unsigned int mSize;
        unsigned int *mpTable;
    };

    typedef void (CHBMediaDriveCRC::*CalcFunction)(const unsigned char *data, unsigned int size);

    struct SCRCCalcFunction
    {
        CRCTypes type;
        unsigned int init;
        unsigned int finalXor;
        unsigned int width;
        bool reflected;
        CalcFunction function;
    };

    CHBMediaDriveCRC(CRCTypes type);
    virtual ~CHBMediaDriveCRC();

    static CHBMediaDriveCRC *create(CRCTypes type) { return new CHBMediaDriveCRC(type); }

    void clearCRC();
    void calcCRC(const unsigned char *data, unsigned int size)
    {
        if (mCalcFunction != 0)
            (this->*mCalcFunction)(data, size);
    }
    void calcCRC(unsigned char value) { calcCRC(&value, 1); }
    unsigned int getCRC() const { return mCRC; }

    static unsigned int invertBitOrder(unsigned int value, unsigned int bits);

private:
    void calcCRC(const CHBCRCLookupTable &table, const unsigned char *data, unsigned int size);
    void calcSum(const unsigned char *data, unsigned int size);
    void calcRightRotatedSum(const unsigned char *data, unsigned int size);
    void calcCRCZModem16(const unsigned char *data, unsigned int size);
    void calcCRCXModem(const unsigned char *data, unsigned int size);
    void calcCRC32(const unsigned char *data, unsigned int size);
    void calcCRC16(const unsigned char *data, unsigned int size);

    static const SCRCCalcFunction mCRCCalcFunctions[6];

    unsigned int mCRC;
    unsigned int mInit;
    unsigned int mFinalXor;
    unsigned int mWidth;
    bool mReflected;
    CalcFunction mCalcFunction;
};

#endif
