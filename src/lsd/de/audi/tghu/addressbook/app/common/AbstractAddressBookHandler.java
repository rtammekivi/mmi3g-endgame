// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.addressbook.app.common;

import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import java.util.LinkedList;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.addressbook.DSIAddressbookListener;

public abstract class AbstractAddressBookHandler implements DSIAddressbookListener, ADBListDSIGateway
{
    protected DSIAddressbook dsiAdr;
    public LogChannel log;
    protected boolean dsiAdrReady;
    protected LinkedList viewWindowRequestQueue;
    protected boolean viewRequestActive;
    public static final int DEFAULT_VIEW_WINDOW_SIZE = 20;
    public static final int TOP_DEST_VIEW_WINDOW_SIZE = 2000;
    protected ADBListHandler adbListHandler;
    private long lastEntryFocused;
    private ChoiceModelApp newEntryAvailableChoice;
    private ChoiceModelApp waitSyncEntryChoice;
    protected ChoiceModelApp waitSyncListChoice;
    private MatchspellerModelApp matchspellerModel;
    private ListModelApp matchspellerPreviewList;
    public static final int DEFAULT_SPELLER_PREVIEW_LIST_SIZE = 4;
    private boolean viewStarted;
    private int matchspellerWaitForDSIResponses;
    
    public AbstractAddressBookHandler(final LogChannel log) {
        this.dsiAdrReady = false;
        this.viewWindowRequestQueue = new LinkedList();
        this.viewRequestActive = false;
        this.lastEntryFocused = 0L;
        this.viewStarted = false;
        this.matchspellerWaitForDSIResponses = 0;
        this.log = log;
    }
    
    public void setModels(final ChoiceModelApp newEntryAvailableChoice, final ChoiceModelApp waitSyncEntryChoice, final ChoiceModelApp waitSyncListChoice, final MatchspellerModelApp matchspellerModel, final ListModelApp matchspellerPreviewList) {
        this.newEntryAvailableChoice = newEntryAvailableChoice;
        this.waitSyncEntryChoice = waitSyncEntryChoice;
        this.waitSyncListChoice = waitSyncListChoice;
        this.matchspellerModel = matchspellerModel;
        this.matchspellerPreviewList = matchspellerPreviewList;
        if (matchspellerPreviewList != null) {
            this.matchspellerPreviewList.setMaxColumns(3);
            this.matchspellerPreviewList.setMaxRows(4);
        }
    }
    
    public void setDSIAdr(final DSIAddressbook dsiAdr) {
        this.log.log(10000000, 458894, dsiAdr);
        this.dsiAdr = dsiAdr;
        if (dsiAdr == null) {
            return;
        }
        try {
            dsiAdr.setNotification(new short[] { 5, 1, 2, 3, 4 }, this);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "Exception setting notification handler.");
        }
        this.log.log(10000000, 458895);
    }
    
    protected DSIAddressbook getDSIAdr() throws Exception {
        if (this.dsiAdr != null && this.dsiAdrReady) {
            return this.dsiAdr;
        }
        this.log.log(100000, 458896);
        throw new Exception("AbstractAddressBookHandler#getDSIAdr(): Address book dsi implementation not available or not ready.");
    }
    
    public LogChannel getLog() {
        return this.log;
    }
    
    public boolean isDSIAdrReady() {
        return this.dsiAdr != null && this.dsiAdrReady;
    }
    
    public ADBListHandler getADBListHandler() {
        return this.adbListHandler;
    }
    
    public void setLastEntryFocused(final long lastEntryFocused) {
        this.lastEntryFocused = lastEntryFocused;
    }
    
    public long getLastEntryFocused() {
        return this.lastEntryFocused;
    }
    
    public boolean isViewStarted() {
        return this.viewStarted;
    }
    
    public void matchspellerWaitForDSIResponses(final int n) {
        if (this.matchspellerWaitForDSIResponses == 0 && n < 0) {
            return;
        }
        this.matchspellerWaitForDSIResponses += n;
        if (this.matchspellerWaitForDSIResponses == 0) {
            this.matchspellerModel.setStatus(1);
        }
    }
    
    public void triggerStartView(final int n) {
        this.log.log(10000000, 458897, n);
        this.viewStarted = true;
        this.waitSyncListChoice.setStatus(0);
        final long n2 = (n == 3) ? 2000L : 20L;
        try {
            synchronized (this) {
                this.viewWindowRequestQueue.addLast(new ViewWindowRequestInfo(-1, 20, -1L, n));
                if (this.viewRequestActive) {
                    this.log.log(10000000, 458898);
                }
                else {
                    this.viewRequestActive = true;
                    this.getDSIAdr().startView(n, n2);
                }
            }
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerStartView(): Exception starting view.");
        }
    }
    
    public void triggerViewWindow(final long n, final int n2) {
        this.log.log(10000000, 458899, n, n2);
        this.waitSyncListChoice.setStatus(0);
        try {
            synchronized (this) {
                this.viewWindowRequestQueue.addLast(new ViewWindowRequestInfo(n2, 20, n, -1));
                if (this.viewRequestActive) {
                    this.log.log(10000000, 458900);
                }
                else {
                    this.viewRequestActive = true;
                    this.getDSIAdr().viewWindow(n, n2);
                }
            }
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerViewWindow(): Exception requesting view window.");
        }
    }
    
    public void triggerGetAddressEntry(final long n) {
        this.log.log(10000000, 458901, n);
        this.waitSyncEntryChoice.setStatus(0);
        try {
            this.getDSIAdr().getEntry(n);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerGetAddressEntry(): Exception getting address entry");
        }
    }
    
    public void triggerCreateOrUpdateEntry(final ADBEntry adbEntry, final boolean b) {
        this.waitSyncEntryChoice.setStatus(0);
        try {
            if (adbEntry.entryID == 0L) {
                this.log.log(10000000, 458902, adbEntry.getPersonalData().getLastName());
                this.getDSIAdr().insertEntry(adbEntry);
            }
            else {
                this.log.log(10000000, 458903, adbEntry.getPersonalData().getLastName());
                this.getDSIAdr().updateEntry(adbEntry, b);
            }
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerCreateOrUpdateEntry(): Exception creating or updating entry.");
        }
    }
    
    public void triggerStartSpeller(final int n) {
        this.log.log(10000000, 458904);
        this.matchspellerModel.clear();
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIAdr().startSpeller(n, 4L);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerStartSpeller(): Exception starting speller.");
        }
    }
    
    public void triggerSpellerRemoveChar() {
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIAdr().spellerRemoveChar();
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerSpellerRemoveChar(): Exception removing speller character.");
        }
    }
    
    public void triggerSpellerAddChars(final String s) {
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIAdr().spellerAddChars(s);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AbstractAddressBookHandler#triggerSpellerAddChars(): Exception adding speller characters.");
        }
    }
    
    public void updateAdbState(final int n, final int n2) {
        this.log.log(10000000, 458905, n, n2);
        if (n2 != 1) {
            this.log.log(10000000, 458906);
            return;
        }
        if (n == 1) {
            this.dsiAdrReady = true;
            this.log.log(1000000, 458907);
        }
        else {
            this.dsiAdrReady = false;
            this.log.log(1000000, 458908, n);
        }
    }
    
    public void updateNewEntryAvailable(final boolean value, final int n) {
        if (n != 1) {
            return;
        }
        if (this.newEntryAvailableChoice != null) {
            this.newEntryAvailableChoice.setValue(value ? 1 : 0);
        }
    }
    
    public void viewResult(final int n, final ADBDataSet[] array) {
        this.log.log(10000000, 458909, array, array.length, n);
        if (n != 0) {
            this.log.log(10000, 458910);
        }
        boolean b = true;
        synchronized (this) {
            if (this.viewWindowRequestQueue.isEmpty()) {
                this.log.log(100000, 458911);
            }
            else {
                final ViewWindowRequestInfo viewWindowRequestInfo = (ViewWindowRequestInfo)this.viewWindowRequestQueue.removeFirst();
                this.adbListHandler.updateAddressList(array, viewWindowRequestInfo);
                if (viewWindowRequestInfo.getType() == 3 && array.length == 0) {
                    b = false;
                }
            }
        }
        if (b) {
            this.waitSyncListChoice.setStatus(1);
            this.matchspellerWaitForDSIResponses(-1);
        }
        this.handleViewWindowRequestQueue();
    }
    
    public void spellerResult(final int n, final ADBDataSet[] array, final long n2, final String s, final String s2, final boolean b) {
        this.log.log(10000000, 458912, array, "" + array.length, s);
        this.log.log(10000000, 458913, n2, n);
        this.updateMatchspellerModels(array, n2, s, s2, b);
        this.matchspellerModel.setStatus(1);
    }
    
    public void handleDSIException(final Exception ex, final String s) {
        int n = 10000;
        if (ex instanceof DSIFatalException) {
            n = 1000;
        }
        this.log.log(n, s, ex);
    }
    
    private void updateMatchspellerModels(final ADBDataSet[] array, final long n, final String validChars, final String text, final boolean fullMatch) {
        this.matchspellerModel.setText(text);
        this.matchspellerModel.setValidChars(validChars);
        this.matchspellerModel.setMatchCount((int)n, 0);
        this.matchspellerModel.setFullMatch(fullMatch);
        this.matchspellerPreviewList.beginTransaction();
        this.matchspellerPreviewList.clear();
        for (int i = 0; i < array.length; ++i) {
            this.matchspellerPreviewList.addRow(new ListCell[] { new IntegerListCell(ADBUtils.getEntryTypeChoiceModelValue((int)array[i].entryType)), new TextListCell(array[i].generalDescription), new LongListCell(array[i].entryID) });
        }
        this.matchspellerPreviewList.endTransaction();
    }
    
    protected void handleViewWindowRequestQueue() {
        this.log.log(10000000, 458914);
        ViewWindowRequestInfo viewWindowRequestInfo = null;
        synchronized (this) {
            if (this.viewWindowRequestQueue.isEmpty()) {
                this.log.log(10000000, 458915);
                this.viewRequestActive = false;
                return;
            }
            this.log.log(10000000, 458916);
            viewWindowRequestInfo = (ViewWindowRequestInfo)this.viewWindowRequestQueue.getFirst();
        }
        if (viewWindowRequestInfo.getType() == -1) {
            final long n = (viewWindowRequestInfo.getViewType() == 3) ? 2000L : 20L;
            try {
                this.log.log(10000000, 458917);
                this.getDSIAdr().startView(viewWindowRequestInfo.getViewType(), n);
            }
            catch (final Exception ex) {
                this.handleDSIException(ex, "AbstractAddressBookHandler#handleViewWindowRequestQueue(): Exception starting view.");
            }
        }
        else {
            try {
                this.log.log(10000000, 458918);
                this.getDSIAdr().viewWindow(viewWindowRequestInfo.getRefEntryId(), viewWindowRequestInfo.getType());
            }
            catch (final Exception ex2) {
                this.handleDSIException(ex2, "AbstractAddressBookHandler#handleViewWindowRequestQueue(): Exception requesting view window.");
            }
        }
    }
}
