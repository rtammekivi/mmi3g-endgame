/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISPRequestValueList;
import de.audi.tghu.navi.app.command.poi.SpellerTextChangedCommand;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDataManager;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.slidinglist.poi.POINameRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameUniqueSearchModuleRow;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POISpellPOIByNameListener
implements MatchSpellerListener,
SlidingListModelListener {
    private NaviModelBank modelBank = Navigation.getModelBank();

    public POISpellPOIByNameListener() {
        this.setListeners();
    }

    private void setListeners() {
        this.modelBank.navDestPOIClassNameinputSpellerMatchspeller.setMaxLength(128);
        this.modelBank.navDestPOIClassNameinputSpellerMatchspeller.setSpellerListener(this);
        this.modelBank.navDestPOIClassNameinputListSlidingList.setListListener(this);
        this.modelBank.navDestPOIClassNameinputListUniqSlidingList.setListListener(this);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        Navigation.getLogChannel().log(10000000, 263499, (long)n);
        CommandList commandList = this.specialSignTyped();
        if (commandList != null) {
            commandList.execute("POISpellPOIByNameListener#keyTyped");
        }
        Navigation.fireModelEvent(40140);
    }

    public void textChanged(int n, String string, char c) {
        this.modelBank.navDestPOIClassNameinputSpellerMatchspeller.setStatus(0);
        CommandList commandList = new CommandList();
        boolean bl = DSIResponseContainer.getInstance().isLispIsUndoAvailable();
        boolean bl2 = Util.hasCharacter(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller.getValidChars(), 37);
        commandList.add(new SpellerTextChangedCommand(4, bl, bl2, string, c));
        commandList.add(new Command("POISpellPOIByNameListener#textChanged#jump5"){

            public void execute() {
                CommandList commandList = null;
                long l = DSIResponseContainer.getInstance().getLispValueListCount();
                if (0L < l && l < 6L) {
                    commandList = POISpellPOIByNameListener.this.specialSignTyped();
                    Navigation.fireModelEvent(40140);
                }
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        commandList.execute("POISpellPOIByNameListener#textChanged");
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(10000000, 263500, (Object)listRow, (long)n);
        String string;
        CommandList commandList;
        boolean bl2;
        if (n == 40137) {
            POINameRow pOINameRow = (POINameRow)listRow;
            string = pOINameRow.getSelectionInput();
            boolean bl = pOINameRow.isToRefine();
            bl2 = pOINameRow.areChildrenAvailable();
            this.updateAmbigiousPOIModels(pOINameRow.getPOIName(), bl);
            commandList = this.selectListItem(string, bl, bl2);
            commandList.execute("POISpellPOIByNameListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else if (n == 40139) {
            POINameUniqueSearchModuleRow pOINameUniqueSearchModuleRow = (POINameUniqueSearchModuleRow)listRow;
            string = pOINameUniqueSearchModuleRow.getSelectionInput();
            bl2 = pOINameUniqueSearchModuleRow.areChildrenAvailable();
            commandList = this.selectListItem(string, false, bl2);
            commandList.execute("POISpellPOIByNameListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else {
            Navigation.getLogChannel().log(100000, 263501, (long)n);
        }
    }

    private CommandList specialSignTyped() {
        CommandList commandList = null;
        boolean bl = DSIResponseContainer.getInstance().getLispValueListCount() == 1L;
        if (bl) {
            LIValuelistelement lIValuelistelement = POIDataManager.getInstance().getFirstElementOfPOIByNameSpeller();
            boolean bl3 = lIValuelistelement.isToRefine() && lIValuelistelement.isValidDestination();
            boolean bl4 = !lIValuelistelement.isValidDestination();
            String string = lIValuelistelement.getDataForSetInput();
            this.updateAmbigiousPOIModels(lIValuelistelement.data, bl4);
            commandList = this.selectListItem(string, bl4, bl3);
        }
        return commandList;
    }

    private CommandList selectListItem(String string, boolean bl, boolean bl2) {
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        pOIContext.setChildrenAvailable(bl2);
        CommandList commandList = null;
        if (bl) {
            commandList = POIWorkflowManager.getInstance().preparePOISelection(string, 3, 5);
        } else {
            commandList = POIWorkflowManager.getInstance().preparePOISelection(string, -1, -1);
        }
        return commandList;
    }

    private void updateAmbigiousPOIModels(String string, boolean bl) {
        this.modelBank.navDestPOINamePOIambiguousChoice.setValue(bl ? 1 : 0);
        if (bl) {
            this.modelBank.navDestPOINameNameinputListUniqLabel.setText(Util.unrollRotatingEntry(string));
        }
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263502, (Object)listRow, (long)n);
        if (n == 40137) {
            POINameRow pOINameRow = (POINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassNameinputListSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameRow.getAnchor(), true, pOINameRow.getOffset(), slidingListModelApp, pOINameRow.getBuilder()));
            commandList.execute("POISpellPOIByNameListener#requestRowsAfter(NAME_LIST)");
        } else if (n == 40139) {
            POINameUniqueSearchModuleRow pOINameUniqueSearchModuleRow = (POINameUniqueSearchModuleRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassNameinputListUniqSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameUniqueSearchModuleRow.getAnchor(), true, pOINameUniqueSearchModuleRow.getOffset(), slidingListModelApp, pOINameUniqueSearchModuleRow.getBuilder()));
            commandList.execute("POISpellPOIByNameListener#requestRowsAfter(NAME_UNIQUE_LIST)");
        }
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263503, (Object)listRow, (long)n);
        if (n == 40137) {
            POINameRow pOINameRow = (POINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassNameinputListSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameRow.getAnchor(), false, pOINameRow.getOffset(), slidingListModelApp, pOINameRow.getBuilder()));
            commandList.execute("POISpellPOIByNameListener#requestRowsBefore(NAME_LIST)");
        } else if (n == 40139) {
            POINameUniqueSearchModuleRow pOINameUniqueSearchModuleRow = (POINameUniqueSearchModuleRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassNameinputListUniqSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameUniqueSearchModuleRow.getAnchor(), false, pOINameUniqueSearchModuleRow.getOffset(), slidingListModelApp, pOINameUniqueSearchModuleRow.getBuilder()));
            commandList.execute("POISpellPOIByNameListener#requestRowsBefore(NAME_UNIQUE_LIST)");
        }
    }

    public void rebuildListFromStart(int n) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }
}

