/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.media.app.tvbroadcast.ServiceList;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVNormAreaSublist;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import de.audi.tghu.media.app.tvbroadcast.storage.MemoryListSaver;
import java.util.Arrays;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class MemoryList
extends ServiceList
implements ListListener,
ChoiceListener {
    public static final int ACCESS_MODE_LOAD = 0;
    public static final int ACCESS_MODE_SAVE = 1;
    public static final int ACCESS_MODE_DELETE = 2;
    public static final int ACCESS_MODE_UNDEF = 3;
    public static final int MAX_ROWS = 120;
    private static final int COLS = 4;
    private static final int COL_INDEX_TEXT = 0;
    private static final int COL_NAME_TEXT = 1;
    private static final int COL_TYPE_HMI_INT = 2;
    private static final int COL_SERVICE_OBJECT = 3;
    private static final int HMI_MODE_STORE = 0;
    private static final int HMI_MODE_MOVE = 1;
    private static final ListCell EMPTY_LABEL_CELL = new TextListCell("");
    private static final ListCell EMPTY_TYPE_CELL = new IntegerListCell(6);
    private final MemoryListSaver memoryListSaver;
    private final TVNormAreaSublist tvNormAreaSublist;
    private int accessMode = 3;
    private ActiveMoveService activeMoveService = null;

    MemoryList(TVContent tVContent) {
        super(tVContent, tVContent.modelBank.tvMemoryList);
        this.tvNormAreaSublist = new TVNormAreaSublist(this.tv.dsi);
        this.memoryListSaver = new MemoryListSaver(this, this.tv.storage);
        this.tv.modelBank.tvMemoryListModeChoice.setChoiceListener(this);
        this.list.setListListener(this);
        ATIPThreadPool.getDefault().execute(new Runnable(){

            public void run() {
                Thread.currentThread().setName(Thread.currentThread().getName() + "TV MemoryList Initializer");
                ServiceInfo[] serviceInfoArray = MemoryList.this.tv.storage.loadMemoryList();
                MemoryList.this.setServices(serviceInfoArray);
                MemoryList.this.tvNormAreaSublist.fill(serviceInfoArray);
            }
        });
    }

    public void init(int n) {
        this.accessMode = n;
        if (this.activeMoveService != null) {
            this.updateMemoryList(this.activeMoveService.index, this.activeMoveService.service);
            this.activeMoveService = null;
        }
        ServiceInfo serviceInfo = this.tv.storage.getTunedService();
        int n2 = this.getIndex(serviceInfo);
        this.tv.logger.main.log(10000000, "MemoryList.init(%3) --> [%2] %1", (Object)serviceInfo, (long)n2, (long)n);
        this.tv.modelBank.tvMemoryListModeChoice.setValue(n2 == -1 ? 0 : 1);
        switch (this.accessMode) {
            case 0: {
                this.tv.logger.main.log(10000000, 132175);
                this.updateSelectedService(serviceInfo);
                break;
            }
            case 1: {
                if (n2 == -1) {
                    int n3 = this.getFirstFreeIndex();
                    this.tv.logger.main.log(10000000, "MemoryList.init( ACCESS_MODE_SAVE ) => STORE (select first free entry %1)", (long)n3);
                    this.list.setSelected(n3);
                    break;
                }
                this.tv.logger.main.log(10000000, "MemoryList.init( ACCESS_MODE_SAVE ) => MOVE (select entry %1)", (long)n2);
                this.list.setSelected(n2);
                this.activeMoveService = new ActiveMoveService(n2, this.getService(n2));
                this.updateMemoryList(n2, null);
                break;
            }
            case 2: {
                this.tv.logger.main.log(10000000, 132178);
                this.list.setSelected(this.getFirstOccupiedIndex());
                break;
            }
            default: {
                this.tv.logger.main.log(10000, 132179);
                this.list.setSelected(-1);
            }
        }
    }

    int getServiceObjectColumn() {
        return 3;
    }

    public void startFullScreenTimer() {
        if (this.accessMode == 0) {
            super.startFullScreenTimer();
        }
    }

    void updateSelectedService(ServiceInfo serviceInfo) {
        if (this.accessMode == 0) {
            super.updateSelectedService(serviceInfo);
        }
    }

    public void deleteAllStoredServices() {
        super.tv.logger.main.log(10000000, 132180);
        final ServiceInfo[] services = new ServiceInfo[120];
        Arrays.fill(services, null);
        this.setServices(services);
        super.list.setSelected(-1);
        super.tv.storage.removeMemoryList();
        this.tvNormAreaSublist.clear();
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (this.accessMode) {
            case 2: {
                this.tv.logger.hmi.log(10000000, "MemoryList.itemSelected(%1): Memory list mode = DELETE", (long)n2);
                this.deleteService(n2);
                break;
            }
            case 0: {
                this.tv.logger.hmi.log(10000000, "MemoryList.itemSelected(%1): Memory list mode = LOAD", (long)n2);
                this.longPressedTimer.start();
                ServiceInfo serviceInfo = this.getService(n2);
                if (serviceInfo != null) {
                    this.tv.dsi.selectService(serviceInfo);
                }
                break;
            }
            case 1: {
                this.tv.logger.hmi.log(10000000, "MemoryList.itemSelected(%1): Memory list mode = SAVE", (long)n2);
                this.storeService(n2);
                this.activeMoveService = null;
                this.tv.modelBank.tvMemoryListModeChoice.setValue(1);
                break;
            }
            default: {
                this.tv.logger.main.log(10000, "MemoryList.itemSelected(%1): Memory list mode not defined!", (long)n2);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        if (this.accessMode == 0) {
            super.itemReleased(n, n2, n3);
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        super.itemFocused(n, n2, n3);
        if (n2 >= 0) {
            this.tv.modelBank.tvCurrentStationSaveIndexLabel.setText(n2 + 1 + ":");
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.tv.modelBank.tvMemoryListModeChoice.fireEvent(0);
    }

    private void updateMemoryList(int n, ServiceInfo serviceInfo) {
        this.tv.logger.main.log(10000000, "MemoryList.updateMemoryList(%2, %1)", (Object)serviceInfo, (long)n);
        ListCell[] listCellArray = new ListCell[4];
        listCellArray[0] = new TextListCell(n + 1 + ":");
        if (serviceInfo != null) {
            listCellArray[1] = new TextListCell(serviceInfo.name);
            listCellArray[2] = new IntegerListCell(TVUtil.convertToHMIType(serviceInfo.tvtype));
            listCellArray[3] = new ObjectListCell(serviceInfo);
        } else {
            listCellArray[1] = EMPTY_LABEL_CELL;
            listCellArray[2] = EMPTY_TYPE_CELL;
            listCellArray[3] = null;
        }
        this.list.setRow(n, listCellArray);
    }

    private void setServices(ServiceInfo[] serviceInfoArray) {
        this.list.setMaxColumns(4);
        this.list.setMaxRows(120);
        this.list.clear();
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            ServiceInfo serviceInfo = serviceInfoArray[i];
            ListCell[] listCellArray = new ListCell[4];
            listCellArray[0] = new TextListCell(i + 1 + ":");
            if (serviceInfo == null) {
                listCellArray[1] = EMPTY_LABEL_CELL;
                listCellArray[2] = EMPTY_TYPE_CELL;
                listCellArray[3] = null;
            } else {
                listCellArray[1] = new TextListCell(serviceInfo.name);
                listCellArray[2] = new IntegerListCell(TVUtil.convertToHMIType(serviceInfo.tvtype));
                listCellArray[3] = new ObjectListCell(serviceInfo);
            }
            this.list.addRow(listCellArray);
        }
    }

    private int getFirstFreeIndex() {
        int n = this.list.getLength();
        for (int i = 0; i < n; ++i) {
            ServiceInfo serviceInfo = this.getService(i);
            if (serviceInfo == null) {
                return i;
            }
        }
        return 0;
    }

    private int getFirstOccupiedIndex() {
        int n = this.list.getLength();
        for (int i = 0; i < n; ++i) {
            ServiceInfo serviceInfo = this.getService(i);
            if (serviceInfo != null) {
                return i;
            }
        }
        return 0;
    }

    private int getMemoryListIndex(ServiceInfo serviceInfo) {
        if (serviceInfo == null) {
            return -1;
        }
        for (int i = 0, n = this.list.getLength(); i < n; ++i) {
            ObjectListCell objectListCell = (ObjectListCell)this.list.getCell(i, 3);
            if (objectListCell != null) {
                ServiceInfo serviceInfo2 = (ServiceInfo)objectListCell.value;
                if (!(serviceInfo.id != serviceInfo2.id || serviceInfo.tvtype != serviceInfo2.tvtype)) {
                    return i;
                }
            }
        }
        return -1;
    }

    private void deleteService(int n) {
        this.updateMemoryList(n, null);
        this.memoryListSaver.save();
        this.tvNormAreaSublist.fill(this.getServices());
    }

    private void storeService(int n) {
        this.list.fireEvent(0);
        ServiceInfo serviceInfo = this.tv.storage.getTunedService();
        int n2 = this.getMemoryListIndex(serviceInfo);
        if (n2 > -1) {
            this.tv.logger.hmi.log(10000000, 132185, (Object)serviceInfo.name, (long)n2);
            this.updateMemoryList(n2, null);
        }
        this.updateMemoryList(n, serviceInfo);
        this.tvNormAreaSublist.add(serviceInfo);
        this.memoryListSaver.save();
    }

    private static class ActiveMoveService {
        final int index;
        final ServiceInfo service;

        public ActiveMoveService(int n, ServiceInfo serviceInfo) {
            this.index = n;
            this.service = serviceInfo;
        }
    }
}

