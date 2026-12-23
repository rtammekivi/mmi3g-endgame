#ifndef CLWTSDSOPTIONSTRING_H
#define CLWTSDSOPTIONSTRING_H

#pragma interface

class CLwtSDSOptionString {
public:
    enum { TextSize = 1024, Plain = 1 };

    CLwtSDSOptionString(const char *text, char separator, char assignment, int isUnique);
    ~CLwtSDSOptionString();

    CLwtSDSOptionString &append(const char *text) __asm__("FUN_08f2057c");
    CLwtSDSOptionString &append(int number) __asm__("FUN_08f2069c");
    const char *getText() const __asm__("FUN_08f206e8");
    int getAmount() const __asm__("FUN_08f206f8");

private:
    char m_text[TextSize];
    char m_separator;
    char m_assignment;
    int m_amount;
    unsigned m_length;
    int m_isUnique;
};

#endif
