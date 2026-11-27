/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.sds.GCFConst;
import de.audi.tghu.navi.app.sds.NaviSDSHandler;
import de.audi.tghu.navi.app.sds.NaviSDSPOIHandler;
import org.dsi.ifc.navigation.Location;

public class NaviSDSHandlerDummy
implements NaviSDSHandler {
    public void adbChanged() {
    }

    public void cleanup() {
    }

    public void entrySelected() {
    }

    public NaviSDSPOIHandler getPOIHandler() {
        return null;
    }

    public boolean isSDSActive() {
        return false;
    }

    public void pauseSDS() {
    }

    public void resumeSDS(boolean bl) {
    }

    public void sdsDestinationDataTypeGetResult(int n) {
    }

    public void sdsDestinationDeleteResult(GCFConst gCFConst) {
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
    }

    public void sdsFileStatusWaitResult(String string, int n, int n2, int n3) {
    }

    public void sdsPOIModeSetResult() {
    }

    public void sdsPOIShortcutSetResult(int n, int n2) {
    }

    public void sdsPOITypeAndValueSetResult(int n) {
    }

    public void sdsScriptFileGetResult(int n, String string) {
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
    }

    public void setAddressbookDestination(Location location) {
    }

    public void silentAbort() {
    }

    public void startGuidance() {
    }

    public boolean triggerEntrySelected() {
        return false;
    }

    public void setLoadingDestination(boolean bl) {
    }

    public void unsetSDSService() {
    }

    public void updateRgRouteCalculationState(int n) {
    }

    public void updateSdsCallStatus(int n) {
    }

    public void updateSdsGuidanceSet(boolean bl) {
    }

    public int[] getCommands() {
        return null;
    }

    public String getStatus(int n) {
        return null;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public void processCommand(int n, String string, String string2) {
    }

    public void pttTyped() {
    }

    public void sessionEnded() {
    }
}

