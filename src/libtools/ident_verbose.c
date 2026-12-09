static int ident_verbose = 0;

int ident_setVerbose(int v)
{
    int old = ident_verbose;

    ident_verbose = v;
    return old;
}
