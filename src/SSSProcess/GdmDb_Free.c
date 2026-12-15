/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmDbEnt {
    int f0;
    int f4;
    int f8;
    void *f12;
    void *f16;
    int f20;
    void *f24;
};

struct GdmDb {
    void *strings;
    void *mem;
    int f8;
    int n_nodes;
    struct GdmDbEnt **nodes;
    int f20[6];
    void *f44;
    int f48;
    int n_vars;
    struct GdmDbEnt **vars;
    int f60;
    int n_addrs;
    struct GdmDbEnt **addrs;
    int f72;
    int n_names;
    struct GdmDbEnt **names;
    int f84;
    int n_cmds;
    struct GdmDbEnt **cmds;
    int f96[2];
    void *f104;
    int f108[2];
    void *f116;
    int f120[2];
    void *f128;
    int f132[2];
    void *f140;
    int f144[2];
    void *f152;
};

void internStarRec_PAL_free(void *p);
void mempool_freepool(void *pool);
void stringpool_free(void *pool);

int GdmDb_Free(struct GdmDb **pdb) __asm__("FUN_08052d1c");

int GdmDb_Free(struct GdmDb **pdb)
{
    struct GdmDb *db;
    int i;

    if (pdb == 0 || *pdb == 0)
        return 2;
    db = *pdb;
    *pdb = 0;

    if (db->nodes != 0) {
        for (i = 0; i < db->n_nodes; i++) {
            if (db->nodes[i] != 0) {
                if (db->nodes[i]->f12 != 0) {
                    internStarRec_PAL_free(db->nodes[i]->f12);
                    db->nodes[i]->f12 = 0;
                }
                if (db->nodes[i]->f24 != 0) {
                    internStarRec_PAL_free(db->nodes[i]->f24);
                    db->nodes[i]->f24 = 0;
                }
            }
        }
        internStarRec_PAL_free(db->nodes);
        db->nodes = 0;
    }
    if (db->addrs != 0) {
        for (i = 0; i < db->n_addrs; i++) {
            if (db->addrs[i] != 0 && db->addrs[i]->f12 != 0) {
                internStarRec_PAL_free(db->addrs[i]->f12);
                db->addrs[i]->f12 = 0;
            }
        }
        internStarRec_PAL_free(db->addrs);
        db->addrs = 0;
    }
    if (db->names != 0) {
        for (i = 0; i < db->n_names; i++) {
            if (db->names[i] != 0 && db->names[i]->f12 != 0) {
                internStarRec_PAL_free(db->names[i]->f12);
                db->names[i]->f12 = 0;
            }
        }
        internStarRec_PAL_free(db->names);
        db->names = 0;
    }
    if (db->vars != 0) {
        for (i = 0; i < db->n_vars; i++) {
            if (db->vars[i] != 0 && db->vars[i]->f16 != 0) {
                internStarRec_PAL_free(db->vars[i]->f16);
                db->vars[i]->f16 = 0;
            }
        }
        internStarRec_PAL_free(db->vars);
        db->vars = 0;
    }
    if (db->cmds != 0) {
        for (i = 0; i < db->n_cmds; i++) {
            if (db->cmds[i] != 0 && db->cmds[i]->f12 != 0) {
                internStarRec_PAL_free(db->cmds[i]->f12);
                db->cmds[i]->f12 = 0;
            }
        }
        internStarRec_PAL_free(db->vars);
        db->vars = 0;
        internStarRec_PAL_free(db->cmds);
        db->cmds = 0;
    }
    if (db->mem != 0) {
        mempool_freepool(db->mem);
        db->mem = 0;
    }
    if (db->strings != 0) {
        stringpool_free(db->strings);
        db->strings = 0;
    }
    if (db->f44 != 0) {
        internStarRec_PAL_free(db->f44);
        db->f44 = 0;
    }
    if (db->f104 != 0) {
        internStarRec_PAL_free(db->f104);
        db->f104 = 0;
    }
    if (db->f116 != 0) {
        internStarRec_PAL_free(db->f116);
        db->f116 = 0;
    }
    if (db->f128 != 0) {
        internStarRec_PAL_free(db->f128);
        db->f128 = 0;
    }
    if (db->f140 != 0) {
        internStarRec_PAL_free(db->f140);
        db->f140 = 0;
    }
    if (db->f152 != 0) {
        internStarRec_PAL_free(db->f152);
        db->f152 = 0;
    }
    internStarRec_PAL_free(db);
    return 0;
}
