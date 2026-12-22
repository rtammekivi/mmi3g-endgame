/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBOutputStream;

struct Attribute0 {
    int m_0[3];
};

struct Attribute12 {
    int m_0[26];
};

struct Attribute132 {
    int m_0[4];
};

struct Attribute148 {
    int m_0;
};

struct Attribute164 {
    int m_0[3];
};

struct Attribute232 {
    int m_0;
};

struct Attribute236 {
    int m_0[4];
};

struct Attribute252 {
    int m_0[7];
};

struct Attribute292 {
    int m_0;
};

struct Attribute304 {
    int m_0;
};

struct Attribute308 {
    int m_0[4];
};

struct Attribute356 {
    int m_0[5];
};

struct Attribute416 {
    int m_0[4];
};

struct Attribute476 {
    int m_0;
};

struct CSPHCarClimateAttributes {
    Attribute0 m_0;
    Attribute12 m_12;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    Attribute132 m_132;
    Attribute148 m_148;
    Attribute148 m_152;
    Attribute148 m_156;
    Attribute148 m_160;
    Attribute164 m_164;
    Attribute164 m_176;
    Attribute164 m_188;
    Attribute164 m_200;
    unsigned m_212;
    unsigned m_216;
    int m_220;
    unsigned m_224;
    unsigned m_228;
    Attribute232 m_232;
    Attribute236 m_236;
    Attribute252 m_252;
    unsigned m_280;
    unsigned m_284;
    unsigned m_288;
    Attribute292 m_292;
    Attribute292 m_296;
    int m_300;
    Attribute304 m_304;
    Attribute308 m_308;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    Attribute356 m_356;
    Attribute356 m_376;
    Attribute356 m_396;
    Attribute416 m_416;
    unsigned m_432;
    Attribute132 m_436;
    int m_452;
    Attribute356 m_456;
    Attribute476 m_476;
    Attribute476 m_480;
    Attribute476 m_484;
    Attribute476 m_488;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute0 &value) __asm__("FUN_09144a60");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute12 &value) __asm__("FUN_09144948");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0806232e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute132 &value) __asm__("FUN_09144ae0");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute148 &value) __asm__("FUN_09149b72");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute164 &value) __asm__("FUN_09144b78");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805edb2");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute232 &value) __asm__("FUN_09149bae");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute236 &value) __asm__("FUN_09144db8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute252 &value) __asm__("FUN_09144bf8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute292 &value) __asm__("FUN_09149c26");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute304 &value) __asm__("FUN_09149bea");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute308 &value) __asm__("FUN_09144d38");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute356 &value) __asm__("FUN_09144ca8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute416 &value) __asm__("FUN_09144e48");
CHBOutputStream &operator<<(CHBOutputStream &stream, const Attribute476 &value) __asm__("FUN_0914410a");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CSPHCarClimateAttributes &attributes) __asm__("FUN_0914a494");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CSPHCarClimateAttributes &attributes)
{
    stream << attributes.m_0;
    stream << attributes.m_12;
    stream << attributes.m_116;
    stream << attributes.m_120;
    stream << attributes.m_124;
    stream << attributes.m_128;
    stream << attributes.m_132;
    stream << attributes.m_148;
    stream << attributes.m_152;
    stream << attributes.m_156;
    stream << attributes.m_160;
    stream << attributes.m_164;
    stream << attributes.m_176;
    stream << attributes.m_188;
    stream << attributes.m_200;
    stream << attributes.m_212;
    stream << attributes.m_216;
    stream << attributes.m_220;
    stream << attributes.m_224;
    stream << attributes.m_228;
    stream << attributes.m_232;
    stream << attributes.m_236;
    stream << attributes.m_252;
    stream << attributes.m_280;
    stream << attributes.m_284;
    stream << attributes.m_288;
    stream << attributes.m_292;
    stream << attributes.m_296;
    stream << attributes.m_300;
    stream << attributes.m_304;
    stream << attributes.m_308;
    stream << attributes.m_324;
    stream << attributes.m_328;
    stream << attributes.m_332;
    stream << attributes.m_336;
    stream << attributes.m_340;
    stream << attributes.m_344;
    stream << attributes.m_348;
    stream << attributes.m_352;
    stream << attributes.m_356;
    stream << attributes.m_376;
    stream << attributes.m_396;
    stream << attributes.m_416;
    stream << attributes.m_432;
    stream << attributes.m_436;
    stream << attributes.m_452;
    stream << attributes.m_456;
    stream << attributes.m_476;
    stream << attributes.m_480;
    stream << attributes.m_484;
    stream << attributes.m_488;
    return stream;
}
