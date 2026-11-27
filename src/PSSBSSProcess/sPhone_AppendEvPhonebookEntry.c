/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbEntry {
    int index;
    char name[0xa5 - 0x04];
    char number[0xd0 - 0xa5];
    int numberType;
    unsigned int category;
    int simFlag;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PbEntry *entry;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvPhonebookEntry(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137d1c");

extern const char cat_car[] __asm__("s_083252e8");
extern const char cat_home_postal_code[] __asm__("s_083252f4");
extern const char cat_region[] __asm__("s_0832530c");
extern const char cat_post_office_box[] __asm__("s_0832531c");
extern const char cat_street[] __asm__("s_08325334");
extern const char cat_locality[] __asm__("s_08325344");
extern const char cat_home_extended_address[] __asm__("s_08325354");
extern const char cat_country[] __asm__("s_08325374");
extern const char cat_postal_code[] __asm__("s_08325384");
extern const char cat_home_post_office_box[] __asm__("s_08325398");
extern const char cat_home_locality[] __asm__("s_083253b4");
extern const char cat_home_region[] __asm__("s_083253cc");
extern const char cat_work_country[] __asm__("s_083253e0");
extern const char cat_work_street[] __asm__("s_083253f4");
extern const char cat_work_post_office_box[] __asm__("s_08325408");
extern const char cat_work_extended_address[] __asm__("s_08325424");
extern const char cat_home_country[] __asm__("s_08325444");
extern const char cat_work_region[] __asm__("s_08325458");
extern const char cat_work_postal_code[] __asm__("s_0832546c");
extern const char cat_work[] __asm__("s_08325484");
extern const char cat_home[] __asm__("s_08325490");
extern const char cat_organisation_name[] __asm__("s_0832549c");
extern const char cat_home_cell[] __asm__("s_083254b8");
extern const char cat_work_cell[] __asm__("s_083254cc");
extern const char cat_home_cell_pref[] __asm__("s_083254e0");
extern const char cat_work_pager[] __asm__("s_083254f8");
extern const char cat_home_cell_car[] __asm__("s_0832550c");
extern const char cat_work_car[] __asm__("s_08325524");
extern const char cat_home_car[] __asm__("s_08325534");
extern const char cat_cell_car[] __asm__("s_08325544");
extern const char cat_pager[] __asm__("s_08325554");
extern const char cat_home_pager[] __asm__("s_08325564");
extern const char cat_work_cell_car[] __asm__("s_08325578");
extern const char cat_pref[] __asm__("s_08325590");
extern const char cat_home_fax[] __asm__("s_0832559c");
extern const char cat_fax[] __asm__("s_083255ac");
extern const char cat_work_fax[] __asm__("s_083255b8");
extern const char cat_work_pref[] __asm__("s_083255c8");
extern const char cat_home_pref[] __asm__("s_083255dc");
extern const char cat_cell_pref[] __asm__("s_083255f0");
extern const char cat_pager_pref[] __asm__("s_08325604");
extern const char cat_work_car_pref[] __asm__("s_08325618");
extern const char cat_car_pref[] __asm__("s_08325630");
extern const char cat_home_car_pref[] __asm__("s_08325640");
extern const char cat_work_cell_pref[] __asm__("s_08325658");
extern const char cat_home_cell_car_pref[] __asm__("s_08325670");
extern const char cat_cell_car_pref[] __asm__("s_0832568c");
extern const char cat_work_cell_car_pref[] __asm__("s_083256a4");
extern const char cat_home_fax_pref[] __asm__("s_083256c0");
extern const char cat_work_pager_pref[] __asm__("s_083256d8");
extern const char cat_home_pager_pref[] __asm__("s_083256f0");
extern const char cat_fax_pref[] __asm__("s_08325708");
extern const char cat_work_fax_pref[] __asm__("s_08325718");
extern const char cat_cell[] __asm__("s_08325730");
extern const char cat_sim[] __asm__("s_0832573c");
extern const char cat_extended_address[] __asm__("s_08325748");
extern const char cat_home_street[] __asm__("s_08325760");
extern const char cat_work_locality[] __asm__("s_08325774");
extern const char cat_none[] __asm__("s_0832578c");
extern const char cat_undefined[] __asm__("s_08325798");
extern const char id_index[] __asm__("s_08319370");
extern const char id_number[] __asm__("s_08319010");
extern const char id_numberType[] __asm__("s_08320150");
extern const char id_category[] __asm__("s_0832e2e4");
extern const char id_name[] __asm__("s_0831dcd4");

int sPhone_AppendEvPhonebookEntry(void *gcf, struct PhoneEvent *ev)
{
    struct PbEntry *e;
    int ret = 0;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        e = ev->entry;
        switch (e->category) {
        case 0:
            if (e->simFlag == 0) {
                v = cat_sim;
                break;
            }
            v = cat_undefined;
            break;
        case 8:
            v = cat_sim;
            break;
        case 32:
            v = cat_post_office_box;
            break;
        case 33:
            v = cat_extended_address;
            break;
        case 34:
            v = cat_street;
            break;
        case 35:
            v = cat_locality;
            break;
        case 36:
            v = cat_region;
            break;
        case 37:
            v = cat_postal_code;
            break;
        case 38:
            v = cat_country;
            break;
        case 40:
            v = cat_home_post_office_box;
            break;
        case 41:
            v = cat_home_extended_address;
            break;
        case 42:
            v = cat_home_street;
            break;
        case 43:
            v = cat_home_locality;
            break;
        case 44:
            v = cat_home_region;
            break;
        case 45:
            v = cat_home_postal_code;
            break;
        case 46:
            v = cat_home_country;
            break;
        case 48:
            v = cat_work_post_office_box;
            break;
        case 49:
            v = cat_work_extended_address;
            break;
        case 50:
            v = cat_work_street;
            break;
        case 51:
            v = cat_work_locality;
            break;
        case 52:
            v = cat_work_region;
            break;
        case 53:
            v = cat_work_postal_code;
            break;
        case 54:
            v = cat_work_country;
            break;
        case 64:
            v = cat_organisation_name;
            break;
        case 128:
        case 228:
            v = cat_none;
            break;
        case 129:
            v = cat_home;
            break;
        case 130:
            v = cat_work;
            break;
        case 132:
        case 229:
            v = cat_cell;
            break;
        case 133:
            v = cat_home_cell;
            break;
        case 134:
            v = cat_work_cell;
            break;
        case 136:
            v = cat_car;
            break;
        case 137:
            v = cat_home_car;
            break;
        case 138:
            v = cat_work_car;
            break;
        case 140:
            v = cat_cell_car;
            break;
        case 141:
            v = cat_home_cell_car;
            break;
        case 142:
            v = cat_work_cell_car;
            break;
        case 144:
            v = cat_pager;
            break;
        case 145:
            v = cat_home_pager;
            break;
        case 146:
            v = cat_work_pager;
            break;
        case 160:
            v = cat_fax;
            break;
        case 161:
            v = cat_home_fax;
            break;
        case 162:
            v = cat_work_fax;
            break;
        case 192:
            v = cat_pref;
            break;
        case 193:
            v = cat_home_pref;
            break;
        case 194:
            v = cat_work_pref;
            break;
        case 196:
            v = cat_cell_pref;
            break;
        case 197:
            v = cat_home_cell_pref;
            break;
        case 198:
            v = cat_work_cell_pref;
            break;
        case 200:
            v = cat_car_pref;
            break;
        case 201:
            v = cat_home_car_pref;
            break;
        case 202:
            v = cat_work_car_pref;
            break;
        case 204:
            v = cat_cell_car_pref;
            break;
        case 205:
            v = cat_home_cell_car_pref;
            break;
        case 206:
            v = cat_work_cell_car_pref;
            break;
        case 208:
            v = cat_pager_pref;
            break;
        case 209:
            v = cat_home_pager_pref;
            break;
        case 210:
            v = cat_work_pager_pref;
            break;
        case 224:
            v = cat_fax_pref;
            break;
        case 225:
            v = cat_home_fax_pref;
            break;
        case 226:
            v = cat_work_fax_pref;
            break;
        default:
            v = cat_undefined;
        }
        if (GCFStruct_AppendIntFV(gcf, id_index, e->index) != 0)
            ret = 1;
        else if (GCFStruct_AppendStringFV(gcf, id_number, e->number) != 0)
            ret = 1;
        else if (GCFStruct_AppendIntFV(gcf, id_numberType, e->numberType) != 0)
            ret = 1;
        else if (GCFStruct_AppendIdentFV(gcf, id_category, v) != 0)
            ret = 1;
        else if (GCFStruct_AppendStringFV(gcf, id_name, e->name) != 0)
            ret = 1;
    }
    return ret;
}
