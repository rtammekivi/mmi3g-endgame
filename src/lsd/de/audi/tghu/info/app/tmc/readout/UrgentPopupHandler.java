// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc.readout;

import de.audi.tghu.info.app.tmc.TMCDetailMessageRow;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.info.app.ModelAccess;
import org.dsi.ifc.tmc.TmcMessageExt;
import java.util.ArrayList;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;
import java.util.List;
import de.audi.tghu.info.app.InfoHMIApplication;
import de.audi.atip.log.LogChannel;

public class UrgentPopupHandler
{
    private LogChannel logger;
    private InfoHMIApplication hmiApp;
    private List msgs;
    private UrgentMessageFilter msgFilter;
    private TMCListRowBuilder listRowBuilder;
    
    public UrgentPopupHandler(final LogChannel logger) {
        this.logger = logger;
        this.msgs = new ArrayList(10);
        this.msgFilter = new UrgentMessageFilter(logger);
    }
    
    public void setHmiApplication(final InfoHMIApplication hmiApp) {
        this.hmiApp = hmiApp;
    }
    
    public void setListRowBuilder(final TMCListRowBuilder listRowBuilder) {
        this.listRowBuilder = listRowBuilder;
    }
    
    public void urgentPopupRemoved() {
        boolean showNextPopup = false;
        synchronized (this) {
            this.logger.log(10000000, 328411);
            showNextPopup = this.showNextPopup();
        }
        if (showNextPopup) {
            this.logger.log(10000000, "[UrgentPopupHandler#urgentPopupRemoved] Call HMI application for showing popup.");
            this.hmiApp.showPopup(50001);
        }
        else {
            this.logger.log(10000000, "[UrgentPopupHandler#urgentPopupRemoved] Do not show popup.");
        }
    }
    
    public void updateTmcUrgentMessages(final TmcMessageExt[] array) {
        boolean showNextPopup = false;
        synchronized (this) {
            this.logger.log(10000000, 328412);
            this.msgFilter.filterMessages(array);
            this.msgs = this.msgFilter.getMessagesForShowing();
            showNextPopup = this.showNextPopup();
        }
        if (showNextPopup) {
            this.logger.log(10000000, "[UrgentPopupHandler#updateTmcUrgentMessages] Call HMI application for showing popup.");
            this.hmiApp.showPopup(50001);
        }
        else {
            this.logger.log(10000000, "[UrgentPopupHandler#updateTmcUrgentMessages] Do not show popup.");
        }
    }
    
    private boolean showNextPopup() {
        if (!this.msgs.isEmpty()) {
            this.logger.log(10000000, 328414);
            final TmcMessageExt messageAsShown = (TmcMessageExt)this.msgs.remove(0);
            this.logger.log(10000000, 328415, messageAsShown);
            final InfoModelBank models = ModelAccess.getModels();
            ((ListModelApp)models.getModel(50035)).clear();
            final TMCDetailMessageRow row = this.listRowBuilder.buildDetailRow(messageAsShown);
            ((ListModelApp)models.getModel(50035)).addRow(row.getCells());
            this.msgFilter.setMessageAsShown(messageAsShown);
            return true;
        }
        this.logger.log(10000000, 328416);
        return false;
    }
}
