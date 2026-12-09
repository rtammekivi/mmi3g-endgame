#include <stdio.h>
#include <sys/stat.h>

extern FILE *fp1;
extern FILE *fp2;

char decoded_path[] = "/HBpersistence/copie_scr.sh";
static unsigned long seed = 0xffffffff;

int script_rand(void)
{
    unsigned long r = seed;

    seed = seed >> 1 | seed << 31;
    seed += (seed & 0xff0000) >> 16;
    seed -= (seed & 0xff00) << 8;
    return r;
}

void script_srand(unsigned int s)
{
    seed = s;
    script_rand();
}

int copie_decoder(void)
{
    char c;
    int ch;

    script_srand(0x1be3ac);
    if ((fp2 = fopen("copie_scr.sh", "r")) == NULL) {
        puts("Das oeffnen der Scriptdatein hat nicht geklappt");
        hb_info("Das oeffnen der Scriptdatein hat nicht geklappt\n");
        return -1;
    }
    if ((fp1 = fopen("copie_scr_.sh", "w")) == NULL) {
        puts("Das Anlegen der //*de*//ecodierten Scriptdatei hat nicht geklappt");
        hb_info("Das Anlegen der //*de*//ecodierten Scriptdatei hat nicht geklappt\n");
        return -1;
    }
    while (!feof(fp2)) {
        ch = fgetc(fp2);
        if (ch >= 0) {
            c = ch;
            ch = script_rand() ^ c;
            fputc((char)ch, fp1);
        }
    }
    fclose(fp1);
    fclose(fp2);
    return 0;
}

char *script_decoder(const char *path)
{
    char c;

    script_srand(0x1be3ac);
    hb_info("In Funktion script_decoder");
    if ((fp1 = fopen(path, "rb")) == NULL) {
        puts("Das Oeffnen der decodierten Scriptdatei hat nicht geklappt");
        hb_info("Das Oeffnen der decodierten Scriptdatei hat nicht geklappt\n");
        return NULL;
    }
    if ((fp2 = fopen(decoded_path, "w")) == NULL) {
        printf("Das Anlegen der Scriptdatein, in diesem verzeichnis\n%s hat nicht geklappt\n", decoded_path);
        hb_info("Das Anlegen der Scriptdatein, in diesem verzeichnis\n%s hat nicht geklappt\n", decoded_path);
        return NULL;
    }
    hb_info("Das Anlegen der Scriptdatein in diesem Verzeichnis %s war erfolgreich\n", decoded_path);
    hb_info("Beginne mit decodieren\n", decoded_path);
    while (!feof(fp1)) {
        c = fgetc(fp1);
        if (feof(fp1))
            break;
        fputc((char)(c ^ script_rand()), fp2);
    }
    fclose(fp1);
    fclose(fp2);
    chmod(decoded_path, 0777);
    return decoded_path;
}
