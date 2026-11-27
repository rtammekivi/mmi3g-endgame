/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.util.IntegerList;
import de.audi.tghu.data.exchange.DataImportExport;
import de.audi.tghu.data.exchange.ExportData;
import de.audi.tghu.data.exchange.ImportData;
import de.audi.tghu.data.exchange.ImportExportManager;
import de.audi.tghu.data.exchange.KeyNotFoundException;
import de.audi.tghu.data.exchange.UnsupportedVersionException;
import de.audi.tghu.data.exchange.WrongDataTypeException;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.IEStorage;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import java.util.ArrayList;
import org.dsi.ifc.global.DSIGlobal;

public class HMINaviHandler
extends StorageNaviKeys
implements IEClient,
DataImportExport {
    private static final int VERSION_DEFAULT = 0;
    private static final int KEY_GUIDANCE_VARIANT = 1;
    private static final int KEY_ROUTE_OPTIONS = 2;
    private static final int KEY_MAP_COLOR = 3;
    private static final int KEY_AUTO_ZOOM = 4;
    private static final int KEY_MAP_ORIENTATION = 5;
    private static final int KEY_MAP_TYPE = 6;
    private static final int KEY_MAP_ADDON = 7;
    private static final int KEY_HINT_MODE = 8;
    private static final int KEY_ZOOM_LEVEL_INDEX = 9;
    private static final int KEY_ALTERNATIVE_ROUTES = 10;
    private static final int KEY_TMC_SYMBOLS = 11;
    private static final int KEY_3D_ICONS = 12;
    private static final int KEY_TOP_DESINATIONS_BUSINESS = 13;
    private static final int KEY_TOP_DESINATIONS_PRIVATE = 14;
    private static final int KEY_AUDIO_PRIO = 15;
    private static final int KEY_GUIDANCE_STATUS = 16;
    private static final int KEY_GUIDANCE_INSIDEAREA = 17;
    private static final int KEY_GUIDANCE_TIME = 18;
    private static final int FIRST_KEY_POI_CATEGORIES = 1000;
    private static final int FIRST_KEY_POI_CATEGORIES_VISIBILITY = 2000;
    private static final int FIRST_KEY_LAST_CITY_HISTORY = 3000;
    private final LogChannel lc;
    private final IEStorage storage;

    public HMINaviHandler(IEStorage iEStorage, LogChannel logChannel) {
        this.lc = logChannel;
        this.storage = iEStorage;
    }

    public int getID() {
        return 3;
    }

    public String toString() {
        return "IE_CLIENT_NAVI_HMI";
    }

    public void registerDSI(DSIGlobal dSIGlobal) {
    }

    public void startExport(IETask iETask) {
        ImportExportManager importExportManager = new ImportExportManager(this.lc);
        importExportManager.addService(this);
        boolean bl = importExportManager.exportToCSV(IEClient.IE_FILE_NAVI_HMI);
        iETask.updateClientResult(this, IEClient.IE_FILE_NAVI_HMI.getAbsolutePath(), bl);
    }

    public void startImport(IETask iETask) {
        ImportExportManager importExportManager = new ImportExportManager(this.lc);
        importExportManager.addService(this);
        boolean bl = importExportManager.importFromCSV(IEClient.IE_FILE_NAVI_HMI);
        iETask.updateClientResult(this, IEClient.IE_FILE_NAVI_HMI.getAbsolutePath(), bl);
    }

    public void unregisterDSI() {
    }

    public void exportData(ExportData exportData) {
        boolean bl = this.storage.load(StorageNaviKeys.PATH_GUIDANCE_STATUS, false, "GUIDANCE_STATUS");
        exportData.add(16, 0, bl);
        int n = this.storage.load(StorageNaviKeys.PATH_GUIDANCE_INSIDEAREA, -1, "GUIDANCE_INSIDEAREA");
        exportData.add(17, 0, n);
        long l = this.storage.load(StorageNaviKeys.PATH_GUIDANCE_TIME, 0L, "GUIDANCE_TIME");
        exportData.add(18, 0, l);
        int n2 = this.storage.load(StorageNaviKeys.PATH_R_OW, 1, "ROUTE_OPTIONS");
        exportData.add(2, 0, n2);
        int n3 = this.storage.load(StorageNaviKeys.PATH_R_OW, 0, "ROUTE_GUIDANCE_VARIANT");
        exportData.add(1, 0, n3);
        int n4 = this.storage.load(StorageNaviKeys.PATH_S_MC, 2, "MAP_COLOR");
        exportData.add(3, 0, n4);
        int n5 = this.storage.load(StorageNaviKeys.PATH_S_AZ, 0, "AUTO_ZOOM");
        exportData.add(4, 0, n5);
        int n6 = this.storage.load(StorageNaviKeys.PATH_S_OR, 2, "MAP_ORIENTATION");
        exportData.add(5, 0, n6);
        int n7 = this.storage.load(StorageNaviKeys.PATH_S_MM, 1, "MAP_TYPE");
        exportData.add(6, 0, n7);
        int n8 = this.storage.load(StorageNaviKeys.PATH_S_AI, 0, "MAP_ADDON");
        exportData.add(7, 0, n8);
        boolean bl2 = this.storage.load(StorageNaviKeys.PATH_S_TMC, true, "TMC_SYMBOLS");
        exportData.add(11, 0, bl2);
        boolean bl3 = this.storage.load(StorageNaviKeys.PATH_S_3DI, true, "3D_ICONS");
        exportData.add(12, 0, bl3);
        boolean bl4 = this.storage.load(StorageNaviKeys.PATH_S_TOPB, false, "TOP_DESINATIONS_BUSINESS");
        exportData.add(13, 0, bl4);
        boolean bl5 = this.storage.load(StorageNaviKeys.PATH_S_TOPP, false, "TOP_DESINATIONS_PRIVATE");
        exportData.add(14, 0, bl5);
        int n9 = this.storage.load(StorageNaviKeys.PATH_S_GM, 1, "HINT_MODE");
        exportData.add(8, 0, n9);
        int n10 = this.storage.load(StorageNaviKeys.PATH_MAP_ZOOM, -1, "ZOOM_LEVEL_INDEX");
        exportData.add(9, 0, n10);
        int n11 = this.storage.load(StorageNaviKeys.PATH_S_AR, 0, "ALTERNATIVE_ROUTES");
        exportData.add(10, 0, n11);
        int n12 = this.storage.load(StorageNaviKeys.PATH_S_ST, 0, "AUDIO_PRIO");
        exportData.add(15, 0, n12);
        this.exportPOICategories(1000, exportData);
        this.exportPOICategoriesVisibility(2000, exportData);
        this.exportLastCityHistory(3000, exportData);
    }

    public int getApplicationID() {
        return 0;
    }

    public boolean importData(ImportData importData) {
        try {
            boolean bl = importData.getBoolean(16, 0);
            this.storage.save(StorageNaviKeys.PATH_GUIDANCE_STATUS, bl, "GUIDANCE_STATUS");
            int n = importData.getInteger(17, 0);
            this.storage.save(StorageNaviKeys.PATH_GUIDANCE_INSIDEAREA, n, "GUIDANCE_INSIDEAREA");
            long l = importData.getLong(18, 0);
            this.storage.save(StorageNaviKeys.PATH_GUIDANCE_TIME, l, "GUIDANCE_TIME");
            int n2 = importData.getInteger(2, 0);
            this.storage.save(StorageNaviKeys.PATH_R_OW, n2, "ROUTE_OPTIONS");
            int n3 = importData.getInteger(1, 0);
            this.storage.save(StorageNaviKeys.PATH_R_OW, n3, "ROUTE_GUIDANCE_VARIANT");
            int n4 = importData.getInteger(3, 0);
            this.storage.save(StorageNaviKeys.PATH_S_MC, n4, "MAP_COLOR");
            int n5 = importData.getInteger(4, 0);
            this.storage.save(StorageNaviKeys.PATH_S_AZ, n5, "AUTO_ZOOM");
            int n6 = importData.getInteger(5, 0);
            this.storage.save(StorageNaviKeys.PATH_S_OR, n6, "MAP_ORIENTATION");
            int n7 = importData.getInteger(6, 0);
            this.storage.save(StorageNaviKeys.PATH_S_MM, n7, "MAP_TYPE");
            int n8 = importData.getInteger(7, 0);
            this.storage.save(StorageNaviKeys.PATH_S_AI, n8, "MAP_ADDON");
            boolean bl2 = importData.getBoolean(11, 0);
            this.storage.save(StorageNaviKeys.PATH_S_TMC, bl2, "TMC_SYMBOLS");
            boolean bl3 = importData.getBoolean(12, 0);
            this.storage.save(StorageNaviKeys.PATH_S_3DI, bl3, "3D_ICONS");
            boolean bl4 = importData.getBoolean(13, 0);
            this.storage.save(StorageNaviKeys.PATH_S_TOPB, bl4, "TOP_DESINATIONS_BUSINESS");
            boolean bl5 = importData.getBoolean(14, 0);
            this.storage.save(StorageNaviKeys.PATH_S_TOPP, bl5, "TOP_DESINATIONS_PRIVATE");
            int n9 = importData.getInteger(8, 0);
            this.storage.save(StorageNaviKeys.PATH_S_GM, n9, "HINT_MODE");
            int n10 = importData.getInteger(9, 0);
            this.storage.save(StorageNaviKeys.PATH_MAP_ZOOM, n10, "ZOOM_LEVEL_INDEX");
            int n11 = importData.getInteger(10, 0);
            this.storage.save(StorageNaviKeys.PATH_S_AR, n11, "ALTERNATIVE_ROUTES");
            int n12 = importData.getInteger(15, 0);
            this.storage.save(StorageNaviKeys.PATH_S_ST, n12, "AUDIO_PRIO");
            this.importPOICategories(1000, importData);
            this.importPOICategoriesVisibility(2000, importData);
            this.importLastCityHistory(3000, importData);
            return true;
        }
        catch (Exception exception) {
            return false;
        }
    }

    private void importPOICategories(int n, ImportData importData) throws UnsupportedVersionException, WrongDataTypeException {
        IntegerList integerList = new IntegerList(100);
        try {
            int n2 = n;
            while (true) {
                int n3 = importData.getInteger(n2, 0);
                integerList.add(n3);
                ++n2;
            }
        }
        catch (KeyNotFoundException keyNotFoundException) {
            this.lc.log(10000000, 1114253);
        }
        int[] nArray;
        if (integerList.size() > 0) {
            nArray = integerList.toArray();
        } else {
            nArray = StorageNaviKeys.DEFAULT_POI_CATEGORIES;
        }
        this.storage.save(StorageNaviKeys.PATH_S_POI, nArray, "POI_CATEGORIES");
    }

    private void exportPOICategories(int n, ExportData exportData) {
        int[] nArray = this.storage.load(StorageNaviKeys.PATH_S_POI, StorageNaviKeys.DEFAULT_POI_CATEGORIES, "POI_CATEGORIES");
        int n2 = n;
        if (nArray != null) {
            for (int i = 0; i < nArray.length; ++i) {
                exportData.add(n2, 0, nArray[i]);
                ++n2;
            }
        }
    }

    private void importPOICategoriesVisibility(int n, ImportData importData) throws UnsupportedVersionException, WrongDataTypeException {
        IntegerList integerList = new IntegerList(100);
        try {
            int n2 = n;
            while (true) {
                int n3 = importData.getInteger(n2, 0);
                integerList.add(n3);
                ++n2;
            }
        }
        catch (KeyNotFoundException keyNotFoundException) {
            this.lc.log(10000000, 1114254);
        }
        int[] nArray;
        if (integerList.size() > 0) {
            nArray = integerList.toArray();
        } else {
            nArray = StorageNaviKeys.DEFAULT_POI_CATEGORY_VISIBLE;
        }
        this.storage.save(StorageNaviKeys.PATH_S_POI2, nArray, "POI_CATEGORY_VISIBLE");
    }

    private void exportPOICategoriesVisibility(int n, ExportData exportData) {
        int[] nArray = this.storage.load(StorageNaviKeys.PATH_S_POI2, StorageNaviKeys.DEFAULT_POI_CATEGORY_VISIBLE, "POI_CATEGORY_VISIBLE");
        int n2 = n;
        if (nArray != null) {
            for (int i = 0; i < nArray.length; ++i) {
                exportData.add(n2, 0, nArray[i]);
                ++n2;
            }
        }
    }

    private void importLastCityHistory(int n, ImportData importData) throws UnsupportedVersionException, WrongDataTypeException {
        ArrayList arrayList = new ArrayList(100);
        try {
            int n2 = n;
            while (true) {
                String string = importData.getString(n2, 0);
                arrayList.add(string);
                ++n2;
            }
        }
        catch (KeyNotFoundException keyNotFoundException) {
            this.lc.log(10000000, 1114255);
        }
        String[] objectArray = new String[arrayList.size()];
        arrayList.toArray(objectArray);
        if (objectArray.length == 0) {
            objectArray = StorageNaviKeys.DEFAULT_LAST_CITY_HISTORY;
        }
        this.storage.save(StorageNaviKeys.PATH_M_LC, objectArray, "LAST_CITY_HISTORY");
    }

    private void exportLastCityHistory(int n, ExportData exportData) {
        String[] stringArray = this.storage.load(StorageNaviKeys.PATH_M_LC, StorageNaviKeys.DEFAULT_LAST_CITY_HISTORY, "LAST_CITY_HISTORY");
        int n2 = n;
        if (stringArray != null) {
            for (int i = 0; i < stringArray.length; ++i) {
                exportData.add(n2, 0, stringArray[i]);
                ++n2;
            }
        }
    }
}

