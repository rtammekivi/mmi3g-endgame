// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.redengineering.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.base.Framework;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SWDLModelBank;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.redengineering.app.DeviceDescription;
import de.audi.tghu.redengineering.app.MostDSIHandler;

public class Most implements ListListener
{
    static SWDLModelBank modelPool;
    private MostDSIHandler dsiHandler;
    
    public Most() {
        Most.modelPool = SwdlApp.modelPool;
        Most.modelPool.swdlMostConfigList.clear();
        Most.modelPool.swdlMostConfigList.setMaxRows(150);
        Most.modelPool.swdlMostConfigList.setMaxColumns(4);
        Most.modelPool.swdlMostConfigList.setListListener(this);
        if (Framework.isWindows()) {
            final DeviceDescription deviceDescription = new DeviceDescription((short)0);
            deviceDescription.dateCompile = "01.01.2007";
            deviceDescription.dateDataSet = "12.02.2007";
            deviceDescription.ecuHWNumber = "H07BHe";
            deviceDescription.manuCodIndex = "manuCodIndex";
            deviceDescription.netservicesVersion = "1.0";
            deviceDescription.netservisesRevision = "2.0";
            deviceDescription.tranceiverVersion = "1.2";
            final ListCell[] cells = new ListCell[4];
            cells[0] = new TextListCell("Device 1");
            cells[1] = new TextListCell("0x100");
            cells[2] = new TextListCell("[12,5]");
            cells[3] = new ObjectListCell(deviceDescription);
            Most.modelPool.swdlMostConfigList.addRow(cells);
        }
        this.dsiHandler = new MostDSIHandler();
    }
    
    public void itemSelected(int n, int n2, int n3) {
        TextListCell textListCell = (TextListCell)Most.modelPool.swdlMostConfigList.getCell(n2, 0);
        ObjectListCell objectListCell = (ObjectListCell)Most.modelPool.swdlMostConfigList.getCell(n2, 3);
        DeviceDescription deviceDescription = (DeviceDescription)objectListCell.value;
        Most.modelPool.mostConfigDeviceNameLabel.setText(textListCell.getText());
        Most.modelPool.mostConfigHwIndexLabel.setText(deviceDescription.hwIndex);
        Most.modelPool.mostConfigHwNumberLabel.setText(deviceDescription.ecuHWNumber);
        Most.modelPool.mostConfigSwDateLabel.setText(deviceDescription.dateCompile);
        Most.modelPool.mostConfigSwIndexLabel.setText(deviceDescription.swIndex);
        Most.modelPool.mostConfigSwNumberLabel.setText(deviceDescription.swNumber);
        Most.modelPool.swdlMostDetailDevLabel.setText(textListCell.getText());
        Most.modelPool.swdlMostDetailNetServVerLabel.setText(deviceDescription.netservicesVersion);
        Most.modelPool.swdlMostDetailNetServRevLabel.setText(deviceDescription.netservisesRevision);
        Most.modelPool.swdlMostDetailTransVersLabel.setText(deviceDescription.tranceiverVersion);
        Most.modelPool.swdlMostDetailInstlIdLabel.setText("" + deviceDescription.nBInstance);
        Most.modelPool.swdlEngModeDetailFblockList.clear();
        for (int i = 0; i < deviceDescription.fblockList.length; ++i) {
            ListCell[] listCellArray = new ListCell[2];
            listCellArray[0] = new IntegerListCell(deviceDescription.fblockList[i]);
            listCellArray[1] = new TextListCell("");
            Most.modelPool.swdlEngModeDetailFblockList.addRow(listCellArray);
        }
        Most.modelPool.swdlMostConfigList.fireEvent(0);
    }
    
    public void itemReleased(final int n, final int n2, final int n3) {
    }
    
    public void itemFocused(final int n, final int n2, final int n3) {
    }
    
    public void hmiActivated() {
        if (!this.dsiHandler.isInitialized()) {
            this.dsiHandler.init();
        }
    }
    
    public MostDSIHandler getDsiHandler() {
        return this.dsiHandler;
    }
}
