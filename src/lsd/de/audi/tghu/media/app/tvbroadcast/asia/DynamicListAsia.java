/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.asia;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.tghu.media.app.tvbroadcast.DynamicList;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class DynamicListAsia
extends DynamicList {
    private int muteState = 1;
    private int casInfo = 0;
    private long activeServiceID;

    DynamicListAsia(TVContent tVContent) {
        super(tVContent);
    }

    protected void fill(ServiceInfo[] serviceInfoArray) {
        super.fill(serviceInfoArray);
        this.updateTVTypeColumn();
    }

    public void updateMuteState(int n) {
        this.muteState = n;
        this.updateTVTypeColumn();
    }

    protected void updateSelectedService(ProgramInfo programInfo) {
        this.casInfo = programInfo.casInfo;
        this.activeServiceID = programInfo.serviceInfo.id;
        super.updateSelectedService(programInfo);
        this.updateTVTypeColumn();
    }

    private void updateTVTypeColumn() {
        int n = this.getReceptionTVType();
        int n2 = this.getCASTVType();
        int n3 = n2 == 4 ? n : n2;
        this.list.beginTransaction();
        for (int i = 0, n4 = this.list.getLength(); i < n4; ++i) {
            ServiceInfo serviceInfo = this.getService(i);
            int n5 = 4;
            if (serviceInfo.id == this.activeServiceID) {
                n5 = n3;
            }
            if (n5 == 4) {
                n5 = TVUtil.convertToHMIType(serviceInfo.tvtype);
            }
            this.list.setCell(i, 1, new IntegerListCell(n5));
        }
        this.list.endTransaction();
    }

    private int getCASTVType() {
        switch (this.casInfo) {
            case 2: {
                return 8;
            }
            case 1: {
                return 7;
            }
        }
        return 4;
    }

    private int getReceptionTVType() {
        switch (this.muteState) {
            case 2: {
                return 10;
            }
            case 3: {
                return 9;
            }
        }
        return 4;
    }
}

