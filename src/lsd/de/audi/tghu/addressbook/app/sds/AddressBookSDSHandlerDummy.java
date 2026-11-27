/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.sds;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;

public class AddressBookSDSHandlerDummy
implements AddressBookSDSHandler {
    public int[] getCommands() {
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

    public void adbChanged() {
    }

    public void setSDSService(SDSService sDSService) {
    }

    public void unsetSDSService() {
    }

    public void setLogChannel(LogChannel logChannel) {
    }

    public void veDelete(long l) {
    }

    public void veReadout(long l, long l2) {
    }

    public void sdsAlternativeRouteGetResult() {
    }

    public void sdsCreateVEResult(boolean bl) {
    }

    public void sdsEntryResult(ADBEntry aDBEntry, boolean bl) {
    }

    public void sdsTEFileResult() {
    }

    public void sdsVEListGetResult(boolean bl, long[] lArray) {
    }

    public void showADBPickList(ADBDataSet[] aDBDataSetArray) {
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public boolean isSDSActive() {
        return false;
    }

    public String getStatus(int n) {
        return null;
    }

    public void sdsVEDeleteResult(boolean bl) {
    }

    public boolean isSDSListLineSetActive() {
        return false;
    }
}

