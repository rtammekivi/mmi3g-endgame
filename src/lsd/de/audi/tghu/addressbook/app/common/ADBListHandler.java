// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.addressbook.app.common;

import de.audi.atip.hmi.modelaccess.HMIModelApp;
import org.dsi.ifc.addressbook.ADBDataSet;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.hmi.model.SlidingListModelListener;

public class ADBListHandler implements SlidingListModelListener
{
    public static final int LIST_BUFFER_SIZE = 10;
    protected SlidingListModelApp listModel;
    public LogChannel log;
    protected ADBListDSIGateway gateway;
    private ListRow lastFocusedListRow;
    private ListRow rowBeforeFocusedRow;
    private ListRow rowAfterFocusedRow;
    private int lastFocusedCursorPos;
    private boolean setCursorOnPreviousPageResponse;
    private int statemachineId;
    private int currentViewSize;
    private ChoiceModelApp phoneNoAvailableChoiceModel;
    private ChoiceModelApp navDestAvailableChoiceModel;
    private ModelGroup modelGroup;
    
    public ADBListHandler(final SlidingListModelApp listModel, final ADBListDSIGateway gateway, final LogChannel log) {
        this.statemachineId = 0;
        this.currentViewSize = -1;
        this.modelGroup = new ModelGroup();
        this.log = log;
        this.listModel = listModel;
        this.gateway = gateway;
        listModel.setListListener(this);
        listModel.setMaxColumns(6);
        listModel.jumpToStartOfListSupported(true);
        listModel.jumpToEndOfListSupported(true);
    }
    
    public void setStateMachineId(final int statemachineId) {
        this.statemachineId = statemachineId;
    }
    
    public void updateViewSize(final int currentViewSize) {
        this.currentViewSize = currentViewSize;
    }
    
    public void setSoftkeyModels(final ChoiceModelApp phoneNoAvailableChoiceModel, final ChoiceModelApp navDestAvailableChoiceModel) {
        this.phoneNoAvailableChoiceModel = phoneNoAvailableChoiceModel;
        this.navDestAvailableChoiceModel = navDestAvailableChoiceModel;
    }
    
    public void updateAddressList(final ADBDataSet[] array, final ViewWindowRequestInfo viewWindowRequestInfo) {
        final ListRow[] array2 = new ListRow[array.length];
        for (int i = 0; i < array.length; ++i) {
            array2[i] = this.createListRow(array[i]);
        }
        if (viewWindowRequestInfo.getType() == -1) {
            this.log.log(10000000, 458874, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.addHint(16);
            this.listModel.set(array2, true, viewWindowRequestInfo.getCount() != array.length, 10);
            this.listModel.removeHint(16);
            this.gateway.setListEmpty(array.length == 0);
        }
        else if (viewWindowRequestInfo.getType() == 0) {
            this.log.log(10000, 458875);
        }
        else if (viewWindowRequestInfo.getType() == 3) {
            if (array2.length > 0) {
                final boolean startOfList = isStartOfList(array2, viewWindowRequestInfo.getRefEntryId(), viewWindowRequestInfo.getCount());
                final boolean endOfList = isEndOfList(array2, viewWindowRequestInfo.getRefEntryId(), viewWindowRequestInfo.getCount(), this.log);
                this.log.log(10000000, 458876, startOfList, endOfList);
                this.modelGroup.add(this.listModel);
                this.listModel.set(array2, startOfList, endOfList, 10);
                this.gateway.setListEmpty(false);
                this.listModel.setFocusedCursorPosition(this.lastFocusedListRow, this.lastFocusedCursorPos);
                this.modelGroup.flush();
                this.modelGroup.remove(this.listModel);
            }
            else {
                this.log.log(10000000, 458877);
                if (this.rowAfterFocusedRow != null) {
                    this.lastFocusedListRow = this.rowAfterFocusedRow;
                    final long adbEntryUID = ((UniqueListRow)this.rowAfterFocusedRow).getAdbEntryUID();
                    this.gateway.triggerViewWindow(adbEntryUID, 3);
                    this.rowAfterFocusedRow = null;
                }
                else if (this.rowBeforeFocusedRow != null) {
                    this.lastFocusedListRow = this.rowBeforeFocusedRow;
                    final long adbEntryUID = ((UniqueListRow)this.rowBeforeFocusedRow).getAdbEntryUID();
                    this.gateway.triggerViewWindow(adbEntryUID, 3);
                    this.rowBeforeFocusedRow = null;
                }
                else {
                    this.lastFocusedListRow = null;
                    this.gateway.triggerViewWindow(0L, 4);
                }
            }
        }
        else if (viewWindowRequestInfo.getType() == 1) {
            this.log.log(10000000, 458878, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.appendAtEnd(array2, viewWindowRequestInfo.getCount() != array.length);
        }
        else if (viewWindowRequestInfo.getType() == 2) {
            this.log.log(10000000, 458879, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.appendAtStart(array2, viewWindowRequestInfo.getCount() != array.length);
            if (this.setCursorOnPreviousPageResponse) {
                this.setCursorOnPreviousPageResponse = false;
                this.listModel.setFocusedCursorPosition(this.lastFocusedListRow, this.lastFocusedCursorPos);
            }
        }
        else if (viewWindowRequestInfo.getType() == 4) {
            this.log.log(10000000, 458880, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.addHint(16);
            this.listModel.set(array2, true, viewWindowRequestInfo.getCount() != array.length, 10);
            this.listModel.removeHint(16);
            this.gateway.setListEmpty(array.length == 0);
        }
        else if (viewWindowRequestInfo.getType() == 5) {
            this.log.log(10000000, 458881, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.set(array2, viewWindowRequestInfo.getCount() != array.length, true, 10, (byte)1);
            this.gateway.setListEmpty(array.length == 0);
        }
        else if (viewWindowRequestInfo.getType() == 6) {
            this.log.log(10000000, 458882, viewWindowRequestInfo.getCount() != array.length);
            this.listModel.set(array2, false, viewWindowRequestInfo.getCount() != array.length, 10);
            this.gateway.setListEmpty(array.length == 0);
        }
        else {
            this.log.log(10000, 458883, viewWindowRequestInfo.getType());
        }
    }
    
    protected ListRow createListRow(final ADBDataSet set) {
        return new AddressBookListRow(set);
    }
    
    public void itemFocused(final int n, final ListRow lastFocusedListRow, final int lastFocusedCursorPos, final int n2) {
        long adbEntryUID = 0L;
        if (lastFocusedListRow != null) {
            adbEntryUID = ((UniqueListRow)lastFocusedListRow).getAdbEntryUID();
            this.rowBeforeFocusedRow = this.listModel.getPreviousRow(lastFocusedListRow);
            this.rowAfterFocusedRow = this.listModel.getNextRow(lastFocusedListRow);
            if (lastFocusedListRow instanceof AddressBookListRow) {
                if (this.phoneNoAvailableChoiceModel != null) {
                    this.phoneNoAvailableChoiceModel.setValue((((AddressBookListRow)lastFocusedListRow).getPhoneNumberCount() > 0) ? 1 : 0);
                }
                if (this.navDestAvailableChoiceModel != null) {
                    this.navDestAvailableChoiceModel.setValue((((AddressBookListRow)lastFocusedListRow).getNavigable() > 0) ? 1 : 0);
                }
            }
        }
        else {
            if (this.phoneNoAvailableChoiceModel != null) {
                this.phoneNoAvailableChoiceModel.setValue(0);
            }
            if (this.navDestAvailableChoiceModel != null) {
                this.navDestAvailableChoiceModel.setValue(0);
            }
        }
        this.log.log(10000000, 458884, adbEntryUID, lastFocusedCursorPos);
        this.gateway.setLastEntryFocused(adbEntryUID);
        this.lastFocusedListRow = lastFocusedListRow;
        this.lastFocusedCursorPos = lastFocusedCursorPos;
    }
    
    public void itemSelected(final int n, final ListRow listRow, final int n2) {
        this.gateway.triggerGetAddressEntry(((UniqueListRow)listRow).getAdbEntryUID());
        this.listModel.fireEvent(this.statemachineId);
    }
    
    public void requestRowsAfter(final int n, final ListRow listRow, final int n2) {
        final long adbEntryUID = ((UniqueListRow)listRow).getAdbEntryUID();
        this.log.log(10000000, 458885, adbEntryUID, n2);
        this.gateway.triggerViewWindow(adbEntryUID, 1);
    }
    
    public void requestRowsBefore(final int n, final ListRow listRow, final int n2) {
        final long adbEntryUID = ((UniqueListRow)listRow).getAdbEntryUID();
        this.log.log(10000000, 458886, adbEntryUID, n2);
        this.gateway.triggerViewWindow(adbEntryUID, 2);
    }
    
    public void rebuildListFromStart(final int n) {
        this.log.log(10000000, 458887);
        this.gateway.triggerViewWindow(0L, 4);
    }
    
    public void rebuildListFromEnd(final int n) {
        this.log.log(10000000, 458888);
        this.gateway.triggerViewWindow(0L, 5);
    }
    
    public void scrollingActive(final int n, final boolean b) {
    }
    
    public void fastScrolling(final int n, final byte b, final ListRow listRow) {
        final int entryPositionInList = ((AddressBookListRow)this.lastFocusedListRow).getEntryPositionInList();
        final int max = Math.max(this.currentViewSize / 10, 10);
        if (b == 1) {
            final int min = Math.min(entryPositionInList + max, this.currentViewSize - 4);
            this.log.log(10000000, 458889, min);
            this.gateway.triggerViewWindow(min, 6);
        }
        else if (b == 0) {
            final int max2 = Math.max(entryPositionInList - max, 0);
            this.log.log(10000000, 458890, max2);
            this.gateway.triggerViewWindow(max2, 6);
        }
        else {
            this.log.log(10000, 458891, b);
        }
    }
    
    static boolean isStartOfList(final ListRow[] array, final long n, final int n2) {
        int n3 = 0;
        for (int i = 0; i < array.length; ++i) {
            if (((UniqueListRow)array[i]).getAdbEntryUID() == n) {
                n3 = i;
                break;
            }
        }
        return n3 == n2 ? false : true;
    }
    
    static boolean isEndOfList(final ListRow[] array, final long n, final int n2, final LogChannel logChannel) {
        logChannel.log(10000000, 458892, n);
        int n3 = 0;
        for (int i = 0; i < array.length; ++i) {
            if (((UniqueListRow)array[i]).getAdbEntryUID() == n) {
                n3 = i;
                break;
            }
        }
        logChannel.log(10000000, 458893, n3, array.length, n2);
        return array.length - n3 >= n2 ? false : true;
    }
}
