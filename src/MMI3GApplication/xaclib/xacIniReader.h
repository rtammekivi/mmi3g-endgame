#ifndef XACINIREADER_H
#define XACINIREADER_H

typedef struct {
    int m_reserved;
    char *m_buffer;
    const char *m_end;
    int m_line;
    const char *m_token;
    int m_size;
    const char *m_position;
    int m_reserved28[2];
} SXacIniReader;

typedef struct {
    char m_section[65];
    char m_key[65];
    char m_value[65];
} SXacIniEntry;

#endif
