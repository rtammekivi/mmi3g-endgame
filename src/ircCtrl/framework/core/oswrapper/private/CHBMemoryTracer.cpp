#include <dlfcn.h>
#include "framework/core/oswrapper/private/CHBMemoryTracer.hpp"
#include "framework/debugcomm/component/CHBComponentInfo.hpp"

struct memtracer_funcs
{
    unsigned int (*get_component_reference)();
    char const* (*get_component_name)();
};

typedef memtracer_funcs memtracer_funcs_t;
typedef void (*MEMTRACER_SET_CALLBACK)(memtracer_funcs_t*, unsigned int);

static char const* GetComponentName();

static memtracer_funcs_t memTracerFuncs = {CHBComponent::getCurrentComponentReference, GetComponentName};

CHBMemoryTracer::CHBMemoryTracer()
{
    MEMTRACER_SET_CALLBACK set_callback =
        reinterpret_cast<MEMTRACER_SET_CALLBACK>(reinterpret_cast<UInt32>(dlsym(RTLD_DEFAULT, "memtracer_set_callback")));
    if (set_callback != 0)
    {
        set_callback(&memTracerFuncs, sizeof(memTracerFuncs));
    }
}

static char const* GetComponentName()
{
    char const* name = 0;
    CHBComponentInfo const& component = CHBComponentInfo::getCurrent();
    if (&component != &CHBComponentInfo::getNull())
    {
        name = component.getName();
    }
    return name;
}
