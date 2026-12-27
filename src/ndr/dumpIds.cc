/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08046754 */
#include <stdio.h>
#include "CContainer.h"
#include "TList.h"

extern template class TList<CIOSObject *>;

extern CClassInfo containerClass __asm__("d_0809ac90");
extern CIOSObject errorObject __asm__("d_0809ac10");

TList<CIOSObject *> *containerMembers(CContainer *c) __asm__("FUN_08045fbc");
int sortList(TList<CIOSObject *> *l) __asm__("FUN_08048e1c");
int sortList(TList2 *l) __asm__("FUN_08048ef8");
void dumpIds(CContainer *root, const char *file) __asm__("FUN_08048f8c");

void dumpIds(CContainer *root, const char *file)
{
    FILE *f;
    if (file != 0 && (f = fopen(file, "w")) != 0) {
        TList<CIOSObject *> l(&errorObject, 20, 10);
        int i;
        fprintf(f, "========================================================================\n");
        fprintf(f, "List of all known ids\n");
        fprintf(f, "Public-Id   Internal-Id                ClassName  Value\n");
        for (i = 0; i < containerMembers(root)->count(); i++) {
            CIOSObject *o = containerMembers(root)->objAt(i);
            l.add(containerMembers(root)->keyAt(i), o);
        }
        sortList(&l);
        for (i = 0; i < l.count(); i++) {
            CIOSObject *o = l.objAt(i);
            int key = l.keyAt(i);
            int id = o->id();
            const char *name = o->className();
            CIOSObject *c = o->cast(&containerClass);
            if (c != 0)
                sortList(containerMembers((CContainer *)o));
            CValue &v = o->value(id);
            int n = v.size();
            fprintf(f, "%08lx    %08lx    %24s  ", key, id, name);
            for (int j = 0; j < n; j++)
                fprintf(f, "%02x ", ((unsigned char *)v.payload())[j]);
            fprintf(f, "\n");
        }
        fprintf(f, "%4d elements\n", i);
        fprintf(f, "========================================================================\n");
        fprintf(f, "List of all container components\n");
        for (i = 0; i < l.count(); i++) {
            CIOSObject *o = l.objAt(i);
            int key = l.keyAt(i);
            CIOSObject *c = o->cast(&containerClass);
            if (c != 0) {
                fprintf(f, "%08lx: ", key);
                TList<CIOSObject *> *ml = containerMembers((CContainer *)o);
                for (int j = 0; j < ml->count(); j++)
                    fprintf(f, "%08lx ", ml->keyAt(j));
                fprintf(f, "\n");
            }
        }
        fprintf(f, "========================================================================\n");
        fprintf(f, "List of all listeners\n");
        for (i = 0; i < l.count(); i++) {
            TList2 *ls = &l.objAt(i)->mListeners;
            int key = l.keyAt(i);
            fprintf(f, "%08lx: ", key);
            sortList(ls);
            for (int j = 0; j < ls->count(); j++)
                fprintf(f, "%08lx ", ls->keyAt(j));
            fprintf(f, "\n");
        }
        fclose(f);
    }
}
