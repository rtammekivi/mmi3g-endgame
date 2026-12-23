#ifndef CDMPOSIX_H
#define CDMPOSIX_H

struct SCdmFileStatus {
    int m_values[11];
    unsigned int m_mode;
    int m_30;
    int m_changeTime;
    int m_values38[4];
};

extern "C" {
int *__get_errno_ptr() __attribute__((const));
int close(int file);
long long lseek64(int file, long long offset, int origin);
void *memchr(const void *data, int value, unsigned int size);
void *memcpy(void *target, const void *source, unsigned int size);
void *memmove(void *target, const void *source, unsigned int size);
void *memset(void *target, int value, unsigned int size);
int open(const char *path, int flags, ...);
int open64(const char *path, int flags, ...);
int pread64(int file, void *buffer, unsigned int length, long long offset);
int read(int file, void *buffer, unsigned int length);
int stat(const char *path, SCdmFileStatus *status);
char *strcat(char *target, const char *source);
char *strchr(const char *text, int character);
int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
char *strerror(int error);
int stricmp(const char *first, const char *second);
unsigned int strlen(const char *text);
char *strncpy(char *target, const char *source, unsigned int size);
int strnicmp(const char *first, const char *second, unsigned int size);
char *strrchr(const char *text, int character);
}

extern const unsigned char cdmCharacterTypes[] __asm__("d_098758f5");

#define CDM_IS_LETTER(character) (cdmCharacterTypes[(unsigned char)(character)] & 3)
#define CDM_IS_DIGIT(character) (cdmCharacterTypes[(unsigned char)(character)] & 4)
#define CDM_IS_SPACE(character) (cdmCharacterTypes[(unsigned char)(character)] & 8)

static inline int isSpace(char character)
{
    return (cdmCharacterTypes[(unsigned char)character] & 8) != 0;
}

#define CDM_ERRNO (*__get_errno_ptr())

void lockReader() __asm__("FUN_08e886d8");
void unlockReader() __asm__("FUN_08e88704");

#endif
