/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-implicit-templates */
/* asmtree-syms: __floatdidf=0x08048fa8 _Z15readLookupValueIhxEdPKcjPKv=0x092558fc _Z15readLookupValueItxEdPKcjPKv=0x092559e8 */
template <typename Index, typename Value> double readLookupValue(const char *data, unsigned position, const void *table)
{
    return static_cast<const Value *>(table)[*reinterpret_cast<const Index *>(data + position)];
}

template double readLookupValue<unsigned char, long long>(const char *data, unsigned position, const void *table);
template double readLookupValue<unsigned short, long long>(const char *data, unsigned position, const void *table);
