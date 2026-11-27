/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;

class CtxLoadState
extends Context {
    CtxLoadState() {
    }

    void enter() {
        super.enter();
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            int n2;
            n2 = storageManager.getInt(StorageNaviKeys.PATH_S_MC, this.getSetupDayNightView());
            this.getLogChannel().log(1000000, 263092, (long)n2);
            this.setSetupDayNightView(n2, false);
            n2 = storageManager.getInt(StorageNaviKeys.PATH_S_OR, this.getSetupOrientation());
            this.getLogChannel().log(1000000, 263093, (long)n2);
            this.setSetupOrientation(n2, false);
            n2 = storageManager.getInt(StorageNaviKeys.PATH_S_MM, this.getSetupMapType());
            this.getLogChannel().log(1000000, 263094, (long)n2);
            this.setSetupMapType(n2, false);
            n2 = storageManager.getInt(StorageNaviKeys.PATH_S_AZ, this.getSetupAutoZoom());
            this.getLogChannel().log(1000000, 263095, (long)n2);
            this.setSetupAutoZoom(n2, false);
            n2 = storageManager.getInt(StorageNaviKeys.PATH_S_AI, this.getSetupAdditionalInfos());
            this.getLogChannel().log(1000000, 263096, (long)n2);
            this.setSetupAdditionalInfos(n2, false);
            boolean bl = storageManager.getBoolean(StorageNaviKeys.PATH_S_TMC, this.getSetupTMCSymbols());
            this.getLogChannel().log(1000000, 263097, bl);
            this.setSetupTMCSymbols(bl, false);
            bl = false;
            this.getLogChannel().log(1000000, 263098, bl);
            this.setSetup3DLandmarks(bl, false);
            bl = storageManager.getBoolean(StorageNaviKeys.PATH_S_3DB, this.getSetup3DBuildings());
            this.getLogChannel().log(1000000, 263099, bl);
            this.setSetup3DBuildings(bl, false);
            bl = storageManager.getBoolean(StorageNaviKeys.PATH_S_TOPB, this.getSetupTopBusiness());
            this.getLogChannel().log(1000000, 263100, bl);
            this.setSetupTopBusiness(bl, false);
            bl = storageManager.getBoolean(StorageNaviKeys.PATH_S_TOPP, this.getSetupTopPrivate());
            this.getLogChannel().log(1000000, 263101, bl);
            this.setSetupTopPrivate(bl, false);
            long[] lArray = storageManager.getLongArray(StorageNaviKeys.PATH_S_POI, null);
            boolean[] blArray = storageManager.getBooleanArray(StorageNaviKeys.PATH_S_POI2, null);
            if (lArray != null && blArray != null && lArray.length == blArray.length) {
                PoiTypeVisibility[] poiTypeVisibilityArray = new PoiTypeVisibility[lArray.length];
                this.getLogChannel().log(1000000, "CtxLoadState#enter(): # of POI array length = %1", (long)lArray.length);
                for (int n = 0; n < lArray.length; ++n) {
                    poiTypeVisibilityArray[n] = new PoiTypeVisibility(lArray[n], blArray[n]);
                    this.getLogChannel().log(1000000, 263102, (long)n, lArray[n], blArray[n] ? 1L : 0L);
                }
                this.setSetupPoiVisible(poiTypeVisibilityArray, false);
            }
            int n3 = this.retriveZoomListIndex(400.0f);
            int n = storageManager.getInt(StorageNaviKeys.PATH_MAP_ZOOM, n3);
            this.getLogChannel().log(1000000, 263103, (long)n);
            if (n >= this.getZoomList().length) {
                n = this.getZoomList().length - 1;
            }
            this.setUserZoomIndex(n);
            this.setSavedZoomListIndex(n, false);
            GUIInterface.GetInstance().setMagnification(n);
        } else {
            this.getLogChannel().log(10000, "CtxLoadState#enter(): could not load persistent data");
        }
        Map.GetInstance().switchToAShownContext();
        Map.GetInstance().switchToContext(3);
        OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_MAP_ATTR_READY);
        NaviInterface.GetInstance().mapReady();
    }

    void exitMapScreen() {
        this.getLogChannel().log(10000000, "CtxLoadState#exitMapScreen(): ignoring");
    }
}

