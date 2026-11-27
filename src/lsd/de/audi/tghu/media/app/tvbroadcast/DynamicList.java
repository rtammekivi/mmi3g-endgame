/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.tvbroadcast.ServiceList;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class DynamicList
extends ServiceList
implements ListListener {
    private static final ListCell CELL_ADDED_BY_HMI = new IntegerListCell(1);
    private static final ListCell CELL_ADDED_BY_TUNER = new IntegerListCell(0);
    protected static final int COL_SERVICE_NAME_TEXT = 0;
    protected static final int COL_TYPE_HMI_INT = 1;
    protected static final int COL_SERVICE_OBJECT = 2;
    protected static final int COL_SERVICE_ADDED_BY = 3;
    private static final int COLS = 4;

    public DynamicList(TVContent tVContent) {
        super(tVContent, tVContent.modelBank.tvDynamicStationList);
        this.list.setMaxColumns(4);
        this.list.setListListener(this);
    }

    int getServiceObjectColumn() {
        return 2;
    }

    protected void fill(ServiceInfo[] serviceInfoArray) {
        try {
            this.tv.logger.main.log(10000000, 132140, (long)serviceInfoArray.length);
            this.beginTransaction();
            this.list.clear();
            this.list.setMaxRows(serviceInfoArray.length + 1);
            for (int i = 0; i < serviceInfoArray.length; ++i) {
                this.list.addRow(this.buildRow(serviceInfoArray[i], i + 1, CELL_ADDED_BY_TUNER));
            }
            this.endTransaction();
        }
        catch (Exception exception) {
            this.tv.logger.main.log(10000, 132141, (Throwable)exception);
            this.abortTransaction();
        }
        ServiceInfo serviceInfo = this.tv.storage.getTunedService();
        if (serviceInfo != null) {
            this.updateSelectedService(serviceInfo);
        }
    }

    protected void updateSelectedService(ProgramInfo programInfo) {
        this.updateSelectedService(programInfo.serviceInfo);
    }

    protected void updateSelectedService(ServiceInfo serviceInfo) {
        int n = this.getIndex(serviceInfo);
        int n2 = this.list.getLength();
        this.tv.logger.main.log(10000000, 132142, (Object)serviceInfo, (long)n);
        try {
            this.beginTransaction();
            if (n2 > 0 && n != 0 && CELL_ADDED_BY_HMI.equals(this.list.getCell(0, 3))) {
                this.tv.logger.main.log(10000000, 132143, (Object)this.getService(0));
                this.list.removeRow(0);
            }
            if (n == -1) {
                this.tv.logger.main.log(10000000, 132144);
                this.list.insertRow(0, this.buildRow(serviceInfo, 1, CELL_ADDED_BY_HMI));
            }
            this.endTransaction();
            this.list.setSelected(this.getIndex(serviceInfo));
        }
        catch (Exception exception) {
            this.tv.logger.main.log(10000, 132145, (Object)serviceInfo, (Throwable)exception);
            this.abortTransaction();
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        ServiceInfo serviceInfo = this.getService(n2);
        this.tv.logger.hmi.log(10000000, 132146, (Object)serviceInfo, (long)n2);
        if (serviceInfo != null) {
            this.longPressedTimer.start();
            this.tv.dsi.selectService(serviceInfo);
        }
    }

    protected ListCell[] buildRow(ServiceInfo serviceInfo, int n, ListCell listCell) {
        int n2 = TVUtil.convertToHMIType(serviceInfo.getTvtype());
        ListCell[] listCellArray = new ListCell[4];
        listCellArray[0] = new TextListCell(serviceInfo.name);
        listCellArray[1] = new IntegerListCell(n2);
        listCellArray[2] = new ObjectListCell(serviceInfo);
        listCellArray[3] = listCell;
        return listCellArray;
    }
}

