// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.sysapp.SysApp;
import org.dsi.ifc.mostinfo.DeviceInfoData;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.util.SimpleIntObjectMap;
import org.dsi.ifc.mostinfo.DSIMOSTInfo;
import org.dsi.ifc.mostinfo.DSIMOSTInfoListener;
import de.audi.tghu.redengineering.app.DeviceDescription;
import de.audi.tghu.redengineering.app.EngineeringApp;
import de.audi.tghu.redengineering.app.Most;
import de.audi.tghu.redengineering.app.SystemInfo;

public class MostDSIHandler implements DSIMOSTInfoListener
{
    private boolean initialized;
    private DSIMOSTInfo dsiMost;
    private SimpleIntObjectMap devDesc;
    private int activeNBId;
    private int nodeCount;
    
    public MostDSIHandler() {
        this.initialized = false;
        this.devDesc = new SimpleIntObjectMap(20);
        this.activeNBId = -1;
        this.nodeCount = 0;
    }
    
    public void setDSIMost(final DSIMOSTInfo dsiMost) {
        this.dsiMost = dsiMost;
        this.init();
    }
    
    public void init() {
        if (this.dsiMost != null) {
            this.setNotification(new short[] { 2 });
        }
        this.initialized = true;
    }
    
    String getDate(final short n, final short n2) {
        final StringBuffer sb = new StringBuffer();
        final int n3 = n2 & 0x1F;
        if (n3 < 10) {
            sb.append("0");
        }
        sb.append(n3);
        sb.append(".");
        final int n4 = (n & 0x1) << 3 | n2 >> 5;
        if (n4 < 10) {
            sb.append("0");
        }
        sb.append(n4);
        sb.append(".");
        final int n5 = n >> 1;
        if (n5 < 10) {
            sb.append("0");
        }
        sb.append(n5);
        return sb.toString();
    }
    
    void getCoding(final DeviceDescription deviceDescription, final short[] array) {
        final byte[] shortArrayToByteArray = this.shortArrayToByteArray(array);
        if (shortArrayToByteArray.length > 10) {
            deviceDescription.swNumber = new String(shortArrayToByteArray, 0, 11);
        }
        else {
            deviceDescription.swNumber = "unknown";
        }
        if (shortArrayToByteArray.length > 15) {
            deviceDescription.swIndex = new String(shortArrayToByteArray, 12, 4);
        }
        else {
            deviceDescription.swIndex = "unknown";
        }
        if (shortArrayToByteArray.length > 41) {
            deviceDescription.deviceName = new String(shortArrayToByteArray, 26, 16);
        }
        else {
            deviceDescription.deviceName = "unknown";
        }
        if (shortArrayToByteArray.length > 44) {
            deviceDescription.hwIndex = new String(shortArrayToByteArray, 42, 3);
        }
        else {
            deviceDescription.hwIndex = "unknown";
        }
    }
    
    void extractMostVersions(final DeviceDescription deviceDescription, final short[] array) {
        deviceDescription.tranceiverVersion = "" + (array[1] >> 8) + "" + array[0];
        deviceDescription.netservicesVersion = "" + (array[1] << 8 >> 8) + "" + array[2];
        deviceDescription.netservisesRevision = "" + array[3] + "" + array[4];
    }
    
    void getEcuHWNumber(DeviceDescription deviceDescription, short[] sArray) {
        byte[] byArray = this.shortArrayToByteArray(sArray);
        deviceDescription.ecuHWNumber = new String(byArray, 0, 11);
    }
    
    private void requestNextInfo(boolean bl) {
        DeviceDescription deviceDescription;
        if (this.activeNBId == -1) {
            System.out.println("\n\nactiveNBId = -1, abort\n\n");
            return;
        }
        if (bl) {
            ++this.activeNBId;
        }
        if ((deviceDescription = (DeviceDescription)this.devDesc.get(this.activeNBId)) == null) {
            System.out.println("\n\nactiveNBId = -1, abort\n\n");
            return;
        }
        int n = deviceDescription.getNextStep();
        if (n == -1) {
            if (this.activeNBId + 1 < this.nodeCount) {
                ++this.activeNBId;
            } else {
                this.fillDeviceList(false);
                return;
            }
            n = ((DeviceDescription)this.devDesc.get(this.activeNBId)).getNextStep();
            if (n == -1) {
                this.fillDeviceList(false);
                return;
            }
        }
        this.getDeviceInfo((short)this.activeNBId, n);
    }
    
    public void fillDeviceList(final boolean b) {
        if (b && Most.modelPool.swdlMostConfigList.getLength() == 0) {
            final ListCell[] cells = new ListCell[4];
            cells[0] = new TextListCell("Dummy ");
            cells[1] = new TextListCell("0");
            cells[2] = new TextListCell("[0,0]");
            cells[3] = new ObjectListCell(new DeviceDescription((short)(-1)));
            Most.modelPool.swdlMostConfigList.addRow(cells);
        }
        else {
            Most.modelPool.swdlMostConfigList.clear();
            final Object[] values = this.devDesc.getValues();
            for (int i = 0; i < values.length; ++i) {
                if (values[i] == null) {
                    continue;
                }
                final ListCell[] cells = new ListCell[4];
                cells[0] = new TextListCell(((DeviceDescription)values[i]).deviceName);
                cells[1] = new TextListCell("" + ((DeviceDescription)values[i]).nBInstance);
                cells[2] = new TextListCell("[0,0]");
                cells[3] = new ObjectListCell(values[i]);
                Most.modelPool.swdlMostConfigList.addRow(cells);
            }
        }
    }
    
    public void deviceInfo(final int n, final int n2, final short n3, final int n4, final short[] array) {
        EngineeringApp.logDSI.log(1000000, 1114123, n, n2);
        try {
            if (n == 2) {
                DeviceDescription deviceDescription = (DeviceDescription)this.devDesc.get(n3);
                if (deviceDescription == null) {
                    deviceDescription = new DeviceDescription(n3);
                    this.devDesc.add(n3, deviceDescription);
                }
                switch (n4) {
                    case 160: {
                        this.extractMostVersions(deviceDescription, array);
                        break;
                    }
                    case 153: {
                        deviceDescription.dateCompile = this.getDate(array[0], array[1]);
                        deviceDescription.dateDataSet = this.getDate(array[2], array[3]);
                        break;
                    }
                    case 155: {
                        this.getCoding(deviceDescription, array);
                        break;
                    }
                    case 145: {
                        this.getEcuHWNumber(deviceDescription, array);
                        break;
                    }
                    default:
                }
                this.requestNextInfo(false);
            }
            else {
                this.getfBlockList(n2);
                this.requestNextInfo(true);
                EngineeringApp.logDSI.log(100000, 1114124, n);
            }
        }
        catch (final Exception ex) {
            EngineeringApp.logDSI.log(100000, 1114125);
            this.requestNextInfo(true);
        }
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        EngineeringApp.logDSI.log(10000, 1114126, s, n, n2);
    }
    
    public boolean isInitialized() {
        return this.initialized;
    }
    
    void setNotification(final short[] array) {
        try {
            this.dsiMost.setNotification(array, this);
        }
        catch (final DSIFatalException ex) {
            EngineeringApp.logDSI.log(10000, 1114127, ex);
        }
        catch (final DSINonFatalException ex2) {
            EngineeringApp.logDSI.log(10000, 1114127, ex2);
        }
    }
    
    void getDeviceInfo(final short n, final int n2) {
        EngineeringApp.logDSI.log(1000000, 1114128, n, n2);
        try {
            this.dsiMost.deviceInfo(n, n2);
        }
        catch (final DSINonFatalException ex) {
            EngineeringApp.logDSI.log(10000, 1114129, ex);
        }
        catch (final DSIFatalException ex2) {
            EngineeringApp.logDSI.log(10000, 1114130, ex2);
        }
    }
    
    void getfBlockList(final int n) {
        EngineeringApp.logDSI.log(1000000, 1114128, n);
        try {
            this.dsiMost.fBlockList(n);
        }
        catch (final DSINonFatalException ex) {
            EngineeringApp.logDSI.log(10000, 1114129, ex);
        }
        catch (final DSIFatalException ex2) {
            EngineeringApp.logDSI.log(10000, 1114130, ex2);
        }
    }
    
    public void updateDeviceInfoData(final DeviceInfoData deviceInfoData, final int n) {
        if (n == 1) {
            EngineeringApp.logDSI.log(1000000, 1114131, deviceInfoData);
        }
    }
    
    public void updateMostCommunicationState(final int n, final int n2) {
        if (n2 == 1) {
            this.setNotification(new short[] { 1, 3 });
            EngineeringApp.logDSI.log(1000000, 1114132, n);
            switch (n) {
                case 2: {
                    if (SystemInfo.useOfStatusLabelAllowed) {
                        SysApp.getInstance().getModelBank().tunDabDebugInfoLabel.setText("LOCK");
                    }
                    if (SysApp.getInstance().getModelBank().mostStatusChoice.getValue() == 1) {
                        SysApp.getInstance().getModelBank().mostStatusChoice.setValue(0);
                        Framework.getMessageDistributor().sendMessage(45);
                    }
                    SysApp.getInstance().stopLocalClockUpdate();
                    break;
                }
                case 1: {
                    if (SystemInfo.useOfStatusLabelAllowed) {
                        SysApp.getInstance().getModelBank().tunDabDebugInfoLabel.setText("UNLOCK");
                    }
                    if (SysApp.getInstance().getModelBank().mostStatusChoice.getValue() == 0) {
                        SysApp.getInstance().getModelBank().mostStatusChoice.setValue(1);
                        Framework.getMessageDistributor().sendMessage(45);
                    }
                    SysApp.getInstance().startLocalClockUpdate();
                    break;
                }
                default:
            }
        }
    }
    
    public void updateMostNodeCount(final short nodeCount, final int n) {
        if (n == 1) {
            EngineeringApp.logDSI.log(1000000, 1114133, nodeCount);
            this.nodeCount = nodeCount;
            for (short n2 = 0; n2 < nodeCount; ++n2) {
                final DeviceDescription deviceDescription = new DeviceDescription(n2);
                this.devDesc.add(n2, deviceDescription);
            }
            this.activeNBId = 0;
            this.requestNextInfo(false);
        }
    }
    
    public void fBlockList(final int n, final int n2, final int[] fblockList) {
        if (n == 2) {
            final DeviceDescription deviceDescription = (DeviceDescription)this.devDesc.get(n2);
            if (deviceDescription != null) {
                deviceDescription.fblockList = fblockList;
            }
        }
    }
    
    public void groupAddress(final int n, final short n2, final int n3, final int n4) {
    }
    
    private byte[] shortArrayToByteArray(final short[] array) {
        final byte[] array2 = new byte[array.length];
        for (int i = 0; i < array.length; ++i) {
            array2[i] = (byte)array[i];
            if (array2[i] < 32) {
                array2[i] = 32;
            }
        }
        return array2;
    }
}
