class CRGCauseOfUpdate {
public:
    void clear() __asm__("FUN_082eaf98");
    void set(short cause) __asm__("FUN_082eafaa");
    short get() const __asm__("FUN_082eafbe");
    bool isSet(int cause) const __asm__("FUN_082eb2ac");

    short m_cause;
};
