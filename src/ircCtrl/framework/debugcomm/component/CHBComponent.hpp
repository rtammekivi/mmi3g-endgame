#ifndef CHBCOMPONENT_HPP
#define CHBCOMPONENT_HPP

#include "framework/core/oswrapper/CHBThread.hpp"

typedef UInt32 HBComponentReference;

class CHBComponent
{
public:
    class CHBComponentReferenceSingleton : public CHBThreadLocalStorage
    {
    public:
        HBComponentReference getComponentReference() const;
        void setComponentReference(HBComponentReference const& reference);

    protected:
        virtual void initialize(TLSEntry& entry);
        virtual void destroy(TLSEntry& entry);
    };

private:
    static CHBComponentReferenceSingleton sComponentReference;
    void (*mDestructor)(void*);
    void (*mArrayDestructor)(void**);
    void* mpConfigurationObject;
    void** mppConfigurationObjects;

public:
    CHBComponent();
    virtual ~CHBComponent();
    static HBComponentReference getCurrentComponentReference();
    static bool setUp();
    static void tearDown();
    static char const* const getMountPoint(char const* pIdentifier);

private:
    CHBComponent(CHBComponent const&);
    CHBComponent& operator=(CHBComponent const&);
};

#endif
