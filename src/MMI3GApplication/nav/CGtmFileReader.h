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
    const void *read(int offset, int size) __asm__("FUN_08233078");

private:
    void *m_file;
    char m_path[1024];
    int m_offset;
    int m_size;
    int m_values[7];
};

#endif
