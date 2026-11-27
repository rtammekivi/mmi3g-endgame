


















#if defined(__WATCOMC__)
 #pragma pack(__push,8);
#elif defined(__HIGHC__)
 #pragma push_align_members(64);
#elif defined(__GNUC__)
  #pragma pack()
#elif defined(__INTEL_COMPILER)
 #pragma pack()
#elif defined(__MWERKS__)
#else
 #error Compiler not supported
#endif


