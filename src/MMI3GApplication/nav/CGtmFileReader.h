#ifndef CGTMFILEREADER_H
#define CGTMFILEREADER_H

class CGtmFileReader {
public:
    CGtmFileReader(const char *path) __asm__("FUN_08232d52");
    CGtmFileReader &operator=(const CGtmFileReader &other) __asm__("FUN_08232d88");
    const char *getPath() const __asm__("FUN_08230f20");
    bool isOpen() __asm__("FUN_08232dd4");
    bool open() __asm__("FUN_08232dec");
    bool close() __asm__("FUN_08232ea8");
    const void *read(unsigned int offset, unsigned int size) __asm__("FUN_08233078");
    void setPath(const char *name, const char *path, const char *directory) __asm__("FUN_08232f1c");
    void getFullPath(char *path, int size) __asm__("FUN_08233044");

private:
    void *m_file;
    char m_path[1024];
    int m_offset;
    int m_size;
    char *m_buffer;
    char *m_position;
    unsigned int m_kept;
    unsigned int m_wanted;
    unsigned int m_bufferSize;
    unsigned int m_start;
    unsigned int m_end;
};

#endif
