extern int check_uio_ident(int h, const char *name, int out);

int read_cmr_header(int h, int out)
{
    return check_uio_ident(h, "CMR-FILE", out);
}

int read_sdf_header(int h, int out)
{
    return check_uio_ident(h, "SDF-FILE", out);
}
