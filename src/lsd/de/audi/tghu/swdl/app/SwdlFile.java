/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.Utilities;

public class SwdlFile
extends SwdlItem {
    private static final int CHECKED = 1;
    private static final int UNCHECKED = 0;
    private DeviceInfoManager deviceInfoManager;
    int checked;
    int additionalInfo;
    long version;
    long targetVersion;

    public SwdlFile(DeviceInfoManager deviceInfoManager, SwdlItem swdlItem, int n, String string) {
        super(swdlItem, n, string);
        this.deviceInfoManager = deviceInfoManager;
        this.checked = 0;
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public long getVersion() {
        return this.version;
    }

    public void setVersion(long l) {
        this.version = l;
    }

    public long getTargetVersion() {
        return this.targetVersion;
    }

    public void setTargetVersion(long l) {
        this.targetVersion = l;
    }

    public void setAdditionalInfo(int n) {
        this.additionalInfo = n;
        this.checked = n == 1 || n == 6 ? 1 : 0;
    }

    public boolean isChecked() {
        return this.checked == 1;
    }

    public void select(int n) {
        this.getDeviceInfoManager().doSelectFile(n);
    }

    public ListCell[] toListRow(ListCell[] listCellArray, int n) {
        switch (n) {
            case 0: {
                ((TextListCell)listCellArray[0]).setText(this.getName());
                ((IntegerListCell)listCellArray[2]).setValue(this.getId());
                if (this.getDeviceInfoManager().isAccessSelection() || this.getDeviceInfoManager().isPreCondition()) {
                    ((IntegerListCell)listCellArray[1]).setValue(this.checked);
                    ((IntegerListCell)listCellArray[3]).setValue(2);
                    break;
                }
                ((TextListCell)listCellArray[1]).setText(Utilities.getSummaryAmountAsText(this.additionalInfo));
                ((IntegerListCell)listCellArray[3]).setValue(0);
                break;
            }
            case 1: {
                ((TextListCell)listCellArray[0]).setText(this.getVersions());
                ((IntegerListCell)listCellArray[2]).setValue(this.getId());
                ((IntegerListCell)listCellArray[3]).setValue(1);
                break;
            }
            default:
        }
        return listCellArray;
    }

    public String getVersions() {
        return "( " + Utilities.formatVersion(this.getVersion()) + " -> " + Utilities.formatVersion(this.getTargetVersion()) + " )";
    }

    public String toString() {
        return "SwdlFile( " + this.getId() + ", " + this.getName() + " )";
    }
}

