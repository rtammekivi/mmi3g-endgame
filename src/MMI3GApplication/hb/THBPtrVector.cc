/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int hbPtrVectorIndexError(int code, int line) __asm__("FUN_08084858");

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
    void *&at(int index) __asm__("FUN_0805f3e4");

    int m_count;
};

void setWorker(THBPtrVector &vector, int index, void *value) __asm__("FUN_08071720");
void setProcess(THBPtrVector &vector, int index, void *value) __asm__("FUN_08072978");
void setAgent(THBPtrVector &vector, int index, void *value) __asm__("FUN_08072a8c");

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
