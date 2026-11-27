// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.util;

import de.audi.atip.storage.StorageManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.base.Framework;

public class FunctionCounter
{
    public static final String FUNCTIONCOUNTER_ACTIVE = "FUNCTIONCOUNTER_ACTIVE";
    private static final int MAX_ENTRIES = 200;
    public static final int NAV_DEST_EDIT_COUNTRY = 0;
    public static final int NAV_DEST_EDIT_CITYNAME = 1;
    public static final int NAV_EDIT_STREET_AFTER_CITY = 2;
    public static final int NAV_EDIT_JUNCTION_AFTER_CITY = 4;
    public static final int NAV_EDIT_HOUSENUMBER_AFTER_CITY = 5;
    public static final int NAV_DEST_EDIT_STREET = 6;
    public static final int NAV_DEST_MAIN_FORM_ADD_DESTINATION = 7;
    public static final int INDEX_CITY_CENTER = 8;
    public static final int NAV_MEM_LAST = 11;
    public static final int NAV_MEM_LAST_DELETE = 12;
    public static final int NAV_MEM_ADR_LOAD = 13;
    public static final int NAV_MEM_ADR_STORE = 14;
    public static final int NAV_MEM_ROUTE_LOAD = 15;
    public static final int NAV_MEM_ROUTE_SAVE = 16;
    public static final int NAV_MEM_ROUTE_DEL = 17;
    public static final int NAV_INFO = 20;
    public static final int NAV_RP_CAL_LIST = 21;
    public static final int NAV_RP_ROUTE_OPT = 22;
    public static final int TRAFFIC_NAV_RFROM = 23;
    public static final int NAV_SETUP_MAIN = 25;
    public static final int NAV_SETUP_MAPCONTENT = 26;
    public static final int NAV_SETUP_POS_MENU = 27;
    public static final int NAV_SETUP_MAP_DIRECTION = 28;
    public static final int NAV_DEST_POI_TOP = 30;
    public static final int NAV_DEST_POI_NAME = 31;
    public static final int NAV_DEST_POI_POS = 32;
    public static final int NAV_DEST_POI_AR = 33;
    public static final int NAV_DEST_POI_NAT = 34;
    public static final int NAV_DEST_POI_CITY = 35;
    public static final int NAV_DEST_POI_TEL = 36;
    public static final int NAV_DEST_POI_DEST = 37;
    public static final int NAV_EDIT_POI_AFTER_CITY = 38;
    public static final int FUEL_FEATURE = 39;
    public static final int TEL_NUMBER_EDIT_SINGLE = 40;
    public static final int ADR_EDIT_FORM_POST_MAIN = 50;
    public static final int ADR_NAV_DEST_FORM = 51;
    public static final int ADR_NAV_DEST_FORM_NO_MATCH = 52;
    private static FunctionCounter instance;
    private String[] keys;
    private int[] counters;
    private boolean active;
    
    private FunctionCounter() {
        this.keys = null;
        this.counters = null;
        this.active = Boolean.getBoolean("FUNCTIONCOUNTER_ACTIVE");
    }
    
    public static FunctionCounter getInstance() {
        if (FunctionCounter.instance == null) {
            FunctionCounter.instance = new FunctionCounter();
        }
        return FunctionCounter.instance;
    }
    
    private synchronized void saveState() {
        if (!this.active) {
            return;
        }
        final StorageManager storageManager = Framework.getStorageManager();
        try {
            storageManager.setIntArray(Consts.PATH_FUNCTIONCOUNTER_VALUES, this.counters);
        }
        catch (final Exception ex) {
            Navigation.getLogChannel().log(10000, 263948, ex);
        }
    }
    
    private synchronized void loadState() {
        if (!this.active) {
            this.counters = new int[200];
            this.keys = this.initKeys();
            return;
        }
        final StorageManager storageManager = Framework.getStorageManager();
        try {
            this.counters = storageManager.getIntArray(Consts.PATH_FUNCTIONCOUNTER_VALUES);
            if (this.counters.length < 200) {
                final int[] counters = new int[200];
                System.arraycopy(this.counters, 0, counters, 0, this.counters.length);
                this.counters = counters;
                storageManager.setIntArray(Consts.PATH_FUNCTIONCOUNTER_VALUES, this.counters);
            }
        }
        catch (final Exception ex) {
            this.counters = new int[200];
            storageManager.setIntArray(Consts.PATH_FUNCTIONCOUNTER_VALUES, this.counters);
        }
        try {
            this.keys = storageManager.getStringArray(Consts.PATH_FUNCTIONCOUNTER_KEYS);
            if (this.keys.length < 200) {
                final String[] initKeys = this.initKeys();
                System.arraycopy(this.keys, 0, (Object)initKeys, 0, this.keys.length);
                this.keys = initKeys;
                storageManager.setStringArray(Consts.PATH_FUNCTIONCOUNTER_KEYS, this.keys);
            }
        }
        catch (final Exception ex2) {
            this.keys = this.initKeys();
            storageManager.setStringArray(Consts.PATH_FUNCTIONCOUNTER_KEYS, this.keys);
        }
    }
    
    private synchronized String[] initKeys() {
        final String[] array = new String[200];
        for (int i = 0; i < array.length; ++i) {
            array[i] = "";
        }
        array[0] = "NAV_DEST_EDIT_COUNTRY";
        array[1] = "NAV_DEST_EDIT_CITYNAME";
        array[2] = "NAV_EDIT_STREET_AFTER_CITY";
        array[4] = "NAV_EDIT_JUNCTION_AFTER_CITY";
        array[5] = "NAV_EDIT_HOUSENUMBER_AFTER_CITY";
        array[6] = "NAV_DEST_EDIT_STREET";
        array[7] = "NAV_DEST_MAIN_FORM_ADD_DESTINATION";
        array[8] = "INDEX_CITY_CENTER";
        array[11] = "NAV_MEM_LAST";
        array[12] = "NAV_MEM_LAST_DELETE";
        array[13] = "NAV_MEM_ADR_LOAD";
        array[14] = "NAV_MEM_ADR_STORE";
        array[15] = "NAV_MEM_ROUTE_LOAD";
        array[16] = "NAV_MEM_ROUTE_SAVE";
        array[17] = "NAV_MEM_ROUTE_DEL";
        array[20] = "NAV_INFO";
        array[21] = "NAV_RP_CAL_LIST";
        array[22] = "NAV_RP_ROUTE_OPT";
        array[23] = "TRAFFIC_NAV_RFROM";
        array[25] = "NAV_SETUP_MAIN";
        array[26] = "NAV_SETUP_MAPCONTENT";
        array[27] = "NAV_SETUP_POS_MENU";
        array[28] = "NAV_SETUP_MAP_DIRECTION";
        array[30] = "NAV_DEST_POI_TOP";
        array[31] = "NAV_DEST_POI_NAME";
        array[32] = "NAV_DEST_POI_POS";
        array[33] = "NAV_DEST_POI_AR";
        array[34] = "NAV_DEST_POI_NAT";
        array[35] = "NAV_DEST_POI_CITY";
        array[36] = "NAV_DEST_POI_TEL";
        array[37] = "NAV_DEST_POI_DEST";
        array[38] = "NAV_EDIT_POI_AFTER_CITY";
        array[39] = "FUEL_FEATURE";
        array[40] = "TEL_NUMBER_EDIT_SINGLE";
        array[50] = "ADR_EDIT_FORM_POST_MAIN";
        array[51] = "ADR_NAV_DEST_FORM";
        array[52] = "ADR_NAV_DEST_FORM_NO_MATCH";
        return array;
    }
    
    public synchronized void incCounter(final int n) {
        Navigation.getLogChannel().log(10000000, 263949, n);
        if (this.counters == null) {
            this.loadState();
        }
        ++this.counters[n];
        this.saveState();
    }
    
    public synchronized String toString() {
        if (this.counters == null) {
            this.loadState();
        }
        final StringBuffer sb = new StringBuffer();
        sb.append("(NAV_DEST_EDIT_COUNTRY: ").append(this.counters[0]).append(", ");
        sb.append("NAV_DEST_EDIT_CITYNAME: ").append(this.counters[1]).append(", ");
        sb.append("NAV_EDIT_STREET_AFTER_CITY: ").append(this.counters[2]).append(", ");
        sb.append("NAV_EDIT_JUNCTION_AFTER_CITY: ").append(this.counters[4]).append(", ");
        sb.append("NAV_EDIT_HOUSENUMBER_AFTER_CITY: ").append(this.counters[5]).append(", ");
        sb.append("NAV_DEST_EDIT_STREET: ").append(this.counters[6]).append(", ");
        sb.append("NAV_DEST_MAIN_FORM_ADD_DESTINATION: ").append(this.counters[7]).append(", ");
        sb.append("NAV_MEM_LAST: ").append(this.counters[11]).append(", ");
        sb.append("NAV_MEM_LAST_DELETE: ").append(this.counters[12]).append(", ");
        sb.append("NAV_MEM_ADR_LOAD: ").append(this.counters[13]).append(", ");
        sb.append("NAV_MEM_ADR_STORE: ").append(this.counters[14]).append(", ");
        sb.append("NAV_MEM_ROUTE_LOAD: ").append(this.counters[15]).append(", ");
        sb.append("NAV_MEM_ROUTE_SAVE: ").append(this.counters[16]).append(", ");
        sb.append("NAV_MEM_ROUTE_DEL: ").append(this.counters[17]).append(", ");
        sb.append("NAV_INFO: ").append(this.counters[20]).append(", ");
        sb.append("NAV_RP_CAL_LIST: ").append(this.counters[21]).append(", ");
        sb.append("NAV_RP_ROUTE_OPT: ").append(this.counters[22]).append(", ");
        sb.append("TRAFFIC_NAV_RFROM: ").append(this.counters[23]).append(", ");
        sb.append("NAV_SETUP_MAIN: ").append(this.counters[25]).append(", ");
        sb.append("NAV_SETUP_MAPCONTENT: ").append(this.counters[26]).append(", ");
        sb.append("NAV_SETUP_POS_MENU: ").append(this.counters[27]).append(", ");
        sb.append("NAV_SETUP_MAP_DIRECTION: ").append(this.counters[28]).append(", ");
        sb.append("NAV_DEST_POI_TOP: ").append(this.counters[30]).append(", ");
        sb.append("NAV_DEST_POI_NAME: ").append(this.counters[31]).append(", ");
        sb.append("NAV_DEST_POI_POS: ").append(this.counters[32]).append(", ");
        sb.append("NAV_DEST_POI_AR: ").append(this.counters[33]).append(", ");
        sb.append("NAV_DEST_POI_NAT: ").append(this.counters[34]).append(", ");
        sb.append("NAV_DEST_POI_CITY: ").append(this.counters[35]).append(", ");
        sb.append("NAV_DEST_POI_TEL: ").append(this.counters[36]).append(", ");
        sb.append("NAV_DEST_POI_DEST: ").append(this.counters[37]).append(", ");
        sb.append("NAV_EDIT_POI_AFTER_CITY: ").append(this.counters[38]).append(", ");
        sb.append("FUEL_FEATURE: ").append(this.counters[39]).append(", ");
        sb.append("TEL_NUMBER_EDIT_SINGLE: ").append(this.counters[40]).append(", ");
        sb.append("ADR_EDIT_FORM_POST_MAIN: ").append(this.counters[50]).append(", ");
        sb.append("ADR_NAV_DEST_FORM: ").append(this.counters[51]).append(", ");
        sb.append("ADR_NAV_DEST_FORM_NO_MATCH: ").append(this.counters[52]).append(")");
        return sb.toString();
    }
}
