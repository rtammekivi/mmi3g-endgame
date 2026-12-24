#ifndef NAMECACHE_H
#define NAMECACHE_H

typedef struct SDebprot SDebprot;

enum { NoName = 0x3ffff };

extern const SDebprot g_error __asm__("d_09d2aa88");
extern const SDebprot g_warning __asm__("d_09d2aa58");
extern const SDebprot g_failure __asm__("d_09d2aa68");
extern const char g_file[] __asm__("s_09a1ec20");

void printDebprotLine(const SDebprot *config, const char *format, int line, ...) __asm__("FUN_08e832b0");

typedef struct {
    int m_name;
    char m_text[1];
} SNameEntry;

typedef struct SNameCache SNameCache;

struct SNameCache {
    char *m_data;
    int m_size;
    int m_textSize;
    SNameEntry *m_current;
    SNameEntry *m_third;
    SNameEntry *m_second;
    int *m_names;
    int m_capacity;
    int m_amount;
    int m_index;
    int m_text;
    int m_name;
    int m_refinement;
    short m_area;
    int m_56;
    const char *m_prefix;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int (*m_filter)(int name);
    int (*m_order)(int name);
    int (*m_read)(SNameCache *cache, int name, char *text, int size);
    unsigned m_options;
    unsigned m_state;
};

#endif
