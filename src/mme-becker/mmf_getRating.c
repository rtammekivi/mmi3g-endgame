int mmf_getRating(void *db, void *mss, int type)
{
    switch (type) {
    case 2:
        return 50;
    case 15:
    case 16:
        return 20;
    }
    return 0;
}
