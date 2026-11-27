/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.sds.NaviSDSHandlerImpl;
import de.audi.tghu.navi.app.sds.SDSPOINameRow;

class PickListListener
implements ListListener {
    static final int MAX_PLF_LINES = 60;
    private LogChannel lc;
    private NaviSDSHandlerImpl sdsHandler;

    PickListListener(LogChannel logChannel, NaviSDSHandlerImpl naviSDSHandlerImpl) {
        this.lc = logChannel;
        this.sdsHandler = naviSDSHandlerImpl;
        NaviModelBank naviModelBank = Navigation.getModelBank();
        this.initPickList(naviModelBank.navSDSPopupList, 2);
        this.initPickList(naviModelBank.navSDSPOINameList, SDSPOINameRow.getMaxColumns());
        this.lc.log(10000000, 263936);
    }

    private void initPickList(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            return;
        }
        listModelApp.setListListener(this);
        listModelApp.setMaxRows(60);
        listModelApp.setMaxColumns(n);
        listModelApp.setSelected(0);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.lc.log(10000000, 263937, (long)n, (long)n2);
        if (this.sdsHandler.isListLineDataRequired()) {
            this.lc.log(10000000, 263938);
            this.sdsHandler.sdsListLineDataGet(n2);
        } else {
            this.lc.log(10000000, 263939);
            this.sdsHandler.entrySelected();
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        this.lc.log(10000000, 263940, (long)n, (long)n2);
    }

    public void itemFocused(int n, int n2, int n3) {
        this.lc.log(10000000, 263941, (long)n, (long)n2);
    }
}

