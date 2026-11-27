// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.addressbook.app.sds;

import de.audi.atip.sds.SDSService;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.model.ListListener;

public class AddressBookPickListHandler implements ListListener
{
    private static final int POPUP_NONE = 0;
    private AddressBookSDSHandlerImpl sdsHandler;
    private LogChannel sds;
    private HMIService hmi;
    private AddressBookModelBank models;
    private int popupID;
    
    AddressBookPickListHandler(final LogChannel sds, final AddressBookSDSHandlerImpl sdsHandler, final AddressBookModelBank models, final HMIService hmi) {
        this.popupID = 0;
        this.sds = sds;
        this.sdsHandler = sdsHandler;
        this.hmi = hmi;
        this.models = models;
        this.models.adrSDSPopupList.setMaxRows(50);
        this.models.adrSDSPopupList.setMaxColumns(2);
        this.models.adrSDSPopupList.setListListener(this);
    }
    
    public void itemSelected(final int n, final int n2, final int n3) {
        this.sds.log(10000000, 459021, n, n2);
        if (this.popupID != 70001 && this.popupID != 70003) {
            this.sds.log(100000, "AddressBookPickListHandler#itemSelected: popupID=%1 != %2|%3 => ADR_SDS_POPUP|ADR_SDS_TEL_MAIN_POPUP not active!", this.popupID, 70001L, 70003L);
            return;
        }
        if (this.sdsHandler.isListLineDataRequired()) {
            this.sds.log(10000000, 459022);
            this.sdsHandler.sdsListLineDataGet(n2);
        }
        else {
            this.sds.log(10000000, 459023);
            this.sdsHandler.entrySelected();
        }
    }
    
    public void itemReleased(final int n, final int n2, final int n3) {
        this.sds.log(10000000, 459024, n, n2);
    }
    
    public void itemFocused(final int n, final int n2, final int n3) {
        this.sds.log(10000000, 459025, n, n2);
    }
    
    boolean fillPickListModel(final String[] array, final int[] array2, final ListModelApp listModelApp) {
        this.sds.log(10000000, 459027, array, array2);
        listModelApp.clear();
        if (array2 == null || array == null) {
            this.sds.log(10000, 459028);
            return false;
        }
        final ListCell[] array3 = new ListCell[2];
        final int length = array.length;
        final int length2 = array2.length;
        if (length2 != length) {
            this.sds.log(10000, 459029, length2, length);
            return false;
        }
        if (listModelApp.getMaxRows() < length) {
            listModelApp.setMaxRows(length);
        }
        for (int i = 0; i < length; ++i) {
            array3[0] = new IntegerListCell(array2[i]);
            array3[1] = new TextListCell(array[i]);
            this.sds.log(10000000, 459030, array[i], array2[i]);
            listModelApp.addRow(array3);
        }
        return true;
    }
    
    void showADRPopup() {
        this.sds.log(10000000, 459031);
        this.popupID = 70001;
        this.hmi.showPopup(this.popupID);
    }
    
    void showADRNavMainPopup() {
        this.sds.log(10000000, 459032);
        this.popupID = 70002;
        this.hmi.showPopup(this.popupID);
    }
    
    void showADRTelMainPopup() {
        this.sds.log(10000000, 459033);
        this.popupID = 70003;
        this.hmi.showPopup(this.popupID);
    }
    
    void showADRDetail() {
        this.sds.log(10000000, 459034);
        this.models.adrDetailMainCursorPosChoice.setValue(0);
        this.hmi.fireSMEvent(0, 1015);
    }
    
    void removeCurrentADBPopup(final boolean b, final SDSService sdsService) {
        this.sds.log(10000000, 459035, b);
        if (this.popupID == 0) {
            this.sds.log(10000000, 459036);
            return;
        }
        if (this.popupID == 70001) {
            this.sds.log(10000000, "removeCurrentADBPopup: Removing ADR SDS popup and video context!");
            sdsService.removeVideoContext(36);
        }
        else if (this.popupID == 70002) {
            this.sds.log(10000000, "removeCurrentADBPopup: Removing ADR NAV main popup and video context!");
            sdsService.removeVideoContext(0);
        }
        else if (this.popupID == 70003) {
            if (!b) {
                this.sds.log(10000000, 459039);
                return;
            }
            this.sds.log(10000000, 459040);
            sdsService.removeVideoContext(36);
        }
        else {
            this.sds.log(100000, 459041, this.popupID);
        }
        this.hmi.removePopup(this.popupID);
        this.popupID = 0;
    }
}
