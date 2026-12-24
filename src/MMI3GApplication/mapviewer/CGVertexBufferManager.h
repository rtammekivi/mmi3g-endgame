#ifndef CGVERTEXBUFFERMANAGER_H
#define CGVERTEXBUFFERMANAGER_H

struct SGVertexBuffer {
    int m_0;
    char *m_data;
};

class CGVertexBufferManager {
public:
    CGVertexBufferManager(int, int, int);
    int allocate(int size) __asm__("FUN_093c492c");
    void upload(int offset, int size, const void *data) __asm__("FUN_093c34a4");
    void bind(int buffer) __asm__("FUN_093c43fc");
    void free(int buffer) __asm__("FUN_093c4658");
    void unbind() __asm__("FUN_093c3458");
    char *data() const { return m_buffer->m_data; }

private:
    int m_0[7];
    SGVertexBuffer *m_buffer;
    int m_32[26];
};

#endif
