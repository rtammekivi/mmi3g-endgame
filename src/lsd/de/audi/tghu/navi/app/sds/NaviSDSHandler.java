/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.SDSApplication;
import de.audi.tghu.navi.app.sds.NaviSDSPOIHandler;
import org.dsi.ifc.navigation.Location;

public interface NaviSDSHandler
extends SDSApplication {
    public void cleanup();

    public NaviSDSPOIHandler getPOIHandler();

    public void updateRgRouteCalculationState(int var1);

    public void startGuidance();

    public void updateSdsCallStatus(int var1);

    public void updateSdsGuidanceSet(boolean var1);

    public void sdsDestinationDataTypeGetResult(int var1);

    public void sdsDestinationDeleteResult(GCFConst var1);

    public void sdsDestinationGetResult(int var1, int var2, String var3, String var4);

    public void sdsSetDestinationResult(String var1, int var2, int var3);

    public void sdsFileFromDBIDGetResult(String var1, int var2);

    public void sdsScriptFileGetResult(int var1, String var2);

    public void sdsFileInfoResult(String[] var1, String[] var2, int var3);

    public void sdsFileStatusWaitResult(String var1, int var2, int var3, int var4);

    public void sdsPOIModeSetResult();

    public void sdsPOIShortcutSetResult(int var1, int var2);

    public void sdsPOITypeAndValueSetResult(int var1);

    public boolean isSDSActive();

    public boolean triggerEntrySelected();

    public void setLoadingDestination(boolean var1);

    public void adbChanged();

    public void entrySelected();

    public void pauseSDS();

    public void resumeSDS(boolean var1);

    public void silentAbort();

    public void setAddressbookDestination(Location var1);
}

