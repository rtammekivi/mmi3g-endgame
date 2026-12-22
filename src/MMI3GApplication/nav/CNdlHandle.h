#ifndef CNDLHANDLE_H
#define CNDLHANDLE_H

class CNdlBlock;

class CNdlHandle {
public:
    CNdlHandle() : m_block(0) {}
    CNdlHandle(const CNdlHandle &other) : m_block(0) { assign(other); }
    ~CNdlHandle();

    int isValid() const { return m_block != 0; }
    int assign(const CNdlHandle &other) __asm__("FUN_08cc4914");
    void release() __asm__("FUN_08cc4900");
    CNdlBlock *getBlock() __asm__("FUN_08234262");
    int getSize() __asm__("FUN_082341e2");

private:
    CNdlBlock *m_block;
};

#endif
