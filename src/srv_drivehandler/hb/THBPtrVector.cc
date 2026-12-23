/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
int hbPtrVectorIndexError(int code, int line) __asm__("FUN_0805ae84");

class THBPtrVector {
public:
    int isValid(int index, int line) const
    {
        if (index < 0 || index >= m_count)
            return hbPtrVectorIndexError(0, line);
        else if (index >= 0 && index < m_count)
            return 1;
        return 0;
    }
    void *&at(int index) __asm__("FUN_0804b394");

    int m_count;
};

void setWorker(THBPtrVector &vector, int index, void *value) __asm__("FUN_0804b448");
void setProcess(THBPtrVector &vector, int index, void *value) __asm__("FUN_0805c298");
void setAgent(THBPtrVector &vector, int index, void *value) __asm__("FUN_0805c2f0");

void setWorker(THBPtrVector &vector, int index, void *value)
{
    if (vector.isValid(index, 416))
        vector.at(index) = value;
}

void setProcess(THBPtrVector &vector, int index, void *value)
{
    if (vector.isValid(index, 416))
        vector.at(index) = value;
}

void setAgent(THBPtrVector &vector, int index, void *value)
{
    if (vector.isValid(index, 416))
        vector.at(index) = value;
}
