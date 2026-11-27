/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.tvbroadcast.LongPressedTimer;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVFullscreenTimer;
import org.dsi.ifc.tvtuner.ServiceInfo;

public abstract class ServiceList {
    private static final int SWITCH_FULL_SCREEN = 0;
    private static final int SWITCH_MEMORY_SAVE = 1;
    private final TVFullscreenTimer fullScreenTimer;
    protected final TVContent tv;
    protected final ListModelApp list;
    final LongPressedTimer longPressedTimer;

    ServiceList(TVContent tVContent, ListModelApp listModelApp) {
        this.tv = tVContent;
        this.list = listModelApp;
        this.fullScreenTimer = new TVFullscreenTimer(tVContent, this);
        this.longPressedTimer = new LongPressedTimer(this);
    }

    abstract int getServiceObjectColumn();

    public void startFullScreenTimer() {
        this.tv.logger.timer.log(10000000, 132189);
        this.fullScreenTimer.start();
    }

    public void stopFullScreenTimer() {
        this.tv.logger.timer.log(10000000, 132190);
        this.fullScreenTimer.stop();
    }

    public void itemFocused(int n, int n2, int n3) {
        this.tv.logger.hmi.log(10000000, "ServiceList.itemFocused(%1, %2)", (long)n, (long)n2);
        this.startFullScreenTimer();
    }

    public void itemReleased(int n, int n2, int n3) {
        this.longPressedTimer.switchScreen();
    }

    void updateSelectedService(ServiceInfo serviceInfo) {
        int n = this.getIndex(serviceInfo);
        this.list.setSelected(n);
    }

    int getIndex(ServiceInfo serviceInfo) {
        try {
            for (int i = 0, n = this.list.getLength(); i < n; ++i) {
                ServiceInfo serviceInfo2 = this.getService(i);
                if (!(serviceInfo2 == null || serviceInfo.id != serviceInfo2.id || serviceInfo.tvtype != serviceInfo2.tvtype)) {
                    return i;
                }
            }
        }
        catch (Exception exception) {
            return -1;
        }
        return -1;
    }

    boolean contains(ServiceInfo serviceInfo) {
        return this.getIndex(serviceInfo) != -1;
    }

    ServiceInfo getSelectedService() {
        int n = this.list.getSelected();
        if (n == -1) {
            return null;
        }
        return this.getService(n);
    }

    void switchToMemorySaveScreen() {
        this.tv.memoryList.init(1);
        this.tv.modelBank.tvSwichScreenChoice.setValue(1);
        this.list.fireEvent(0);
    }

    void switchToFullScreen() {
        this.tv.logger.main.log(10000000, 132191);
        this.tv.modelBank.tvSwichScreenChoice.setValue(0);
        this.list.fireEvent(0);
    }

    public ServiceInfo getService(int n) {
        try {
            if (n < 0 || n >= this.list.getLength()) {
                return null;
            }
            ObjectListCell objectListCell = (ObjectListCell)this.list.getCell(n, this.getServiceObjectColumn());
            if (objectListCell == null) {
                return null;
            }
            return (ServiceInfo)objectListCell.value;
        }
        catch (Exception exception) {
            return null;
        }
    }

    public ServiceInfo[] getServices() {
        ServiceInfo[] serviceInfoArray = new ServiceInfo[this.list.getLength()];
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            serviceInfoArray[i] = this.getService(i);
        }
        return serviceInfoArray;
    }

    ServiceInfo getNextService() {
        int n = this.list.getSelected();
        ServiceInfo serviceInfo = this.searchNextService(n + 1);
        if (serviceInfo == null) {
            serviceInfo = this.searchNextService(0);
        }
        return serviceInfo;
    }

    ServiceInfo getPreviousService() {
        int n = this.list.getSelected();
        ServiceInfo serviceInfo = this.searchPreviousService(n - 1);
        if (serviceInfo == null) {
            serviceInfo = this.searchPreviousService(this.list.getLength() - 1);
        }
        return serviceInfo;
    }

    void beginTransaction() {
        if (!this.list.isTransactionRunning()) {
            this.list.beginTransaction();
        }
    }

    void endTransaction() {
        if (this.list.isTransactionRunning()) {
            this.list.endTransaction();
        }
    }

    void abortTransaction() {
        if (this.list.isTransactionRunning()) {
            this.list.abortTransaction();
        }
    }

    private ServiceInfo searchNextService(int n) {
        for (int i = n, n2 = this.list.getLength(); i < n2; ++i) {
            ServiceInfo serviceInfo = this.getService(i);
            if (serviceInfo != null) {
                return serviceInfo;
            }
        }
        return null;
    }

    private ServiceInfo searchPreviousService(int n) {
        for (int i = n; i >= 0; --i) {
            ServiceInfo serviceInfo = this.getService(i);
            if (serviceInfo != null) {
                return serviceInfo;
            }
        }
        return null;
    }
}

