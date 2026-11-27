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
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.slidinglist.poi.TelListRow;
import de.audi.tghu.navi.app.slidinglist.poi.TelUniqueListRow;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POISpellPhonenumberListener
implements MatchSpellerListener,
SlidingListModelListener {
    private NaviModelBank modelBank = Navigation.getModelBank();

    public POISpellPhonenumberListener() {
        this.setListeners();
    }

    private void setListeners() {
        this.modelBank.navDestEditPOITelMatchspeller.setMaxLength(128);
        this.modelBank.navDestEditPOITelMatchspeller.setSpellerListener(this);
        this.modelBank.navDestPOITelSlidingList.setListListener(this);
        this.modelBank.navDestPOITelUniqueSlidingList.setListListener(this);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        Navigation.getLogChannel().log(10000000, 263470, (long)n);
        CommandList commandList = this.specialSignTyped();
        if (commandList != null) {
            commandList.execute("POISpellPhonenumberListener#keyTyped");
        }
        Navigation.fireModelEvent(40084);
    }

    public void textChanged(int n, String string, char c) {
        this.modelBank.navDestEditPOITelMatchspeller.setStatus(0);
        CommandList commandList = new CommandList();
        boolean bl = DSIResponseContainer.getInstance().isLispIsUndoAvailable();
        boolean bl2 = Util.hasCharacter(this.modelBank.navDestEditPOITelMatchspeller.getValidChars(), 37);
        commandList.add(new SpellerTextChangedCommand(2, bl, bl2, string, c));
        commandList.add(new Command("POISpellPhonenumberListener#textChanged#jump5"){

            public void execute() {
                CommandList commandList = null;
                long l = DSIResponseContainer.getInstance().getLispValueListCount();
                if (0L < l && l < 6L) {
                    commandList = POISpellPhonenumberListener.this.specialSignTyped();
                    Navigation.fireModelEvent(40084);
                }
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        commandList.execute("POISpellPhonenumberListener#textChanged");
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(10000000, 263471, (Object)listRow, (long)n);
        String string;
        CommandList commandList;
        boolean bl2;
        if (n == 40209) {
            TelListRow telListRow = (TelListRow)listRow;
            int n3 = telListRow.getIcon();
            POIModelManager.updateCategoryNameAndIcon("<unknown>", n3, 0);
            boolean bl = telListRow.isToRefine();
            bl2 = telListRow.areChildrenAvailable();
            string = telListRow.getSelectionInput();
            this.updateAmbigiousTelModels(telListRow.getTelNumber(), bl);
            commandList = this.selectListItem(string, bl, bl2);
            commandList.execute("POISpellPhonenumberListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else if (n == 40211) {
            TelUniqueListRow telUniqueListRow = (TelUniqueListRow)listRow;
            int n4 = telUniqueListRow.getIcon();
            POIModelManager.updateCategoryNameAndIcon("<unknown>", n4, 0);
            bl2 = telUniqueListRow.areChildrenAvailable();
            string = telUniqueListRow.getSelectionInput();
            commandList = this.selectListItem(string, false, bl2);
            commandList.execute("POISpellPhonenumberListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else {
            Navigation.getLogChannel().log(100000, 263472, (long)n);
        }
    }

    private CommandList specialSignTyped() {
        CommandList commandList = null;
        boolean bl = DSIResponseContainer.getInstance().getLispValueListCount() == 1L;
        if (bl) {
            LIValuelistelement lIValuelistelement = POIDataManager.getInstance().getFirstElementOfPhonenumberSpeller();
            boolean bl3 = lIValuelistelement.isToRefine() && lIValuelistelement.isValidDestination();
            boolean bl4 = !lIValuelistelement.isValidDestination();
            String string = lIValuelistelement.getDataForSetInput();
            this.updateAmbigiousTelModels(lIValuelistelement.getData(), bl4);
            commandList = this.selectListItem(string, bl4, bl3);
        }
        return commandList;
    }

    private CommandList selectListItem(String string, boolean bl, boolean bl2) {
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        pOIContext.setChildrenAvailable(bl2);
        CommandList commandList;
        if (bl) {
            commandList = POIWorkflowManager.getInstance().preparePOISelection(string, 3, 3);
        } else {
            commandList = POIWorkflowManager.getInstance().preparePOISelection(string, -1, -1);
        }
        return commandList;
    }

    private void updateAmbigiousTelModels(String string, boolean bl) {
        this.modelBank.navDestPOITelUniqueChoice.setValue(bl ? 1 : 0);
        if (bl) {
            this.modelBank.navDestPOITelUniqueLabel.setText(string);
        }
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263473, (Object)listRow, (long)n);
        if (n == 40209) {
            TelListRow telListRow = (TelListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOITelSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(telListRow.getAnchor(), true, telListRow.getOffset(), slidingListModelApp, telListRow.getBuilder()));
            commandList.execute("POISpellPhonenumberListener#requestRowsAfter(TEL_LIST)");
        } else if (n == 40211) {
            TelUniqueListRow telUniqueListRow = (TelUniqueListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOITelUniqueSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(telUniqueListRow.getAnchor(), true, telUniqueListRow.getOffset(), slidingListModelApp, telUniqueListRow.getBuilder()));
            commandList.execute("POISpellPhonenumberListener#requestRowsAfter(TEL_UNIQUE_LIST)");
        }
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263474, (Object)listRow, (long)n);
        if (n == 40209) {
            TelListRow telListRow = (TelListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOITelSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(telListRow.getAnchor(), false, telListRow.getOffset(), slidingListModelApp, telListRow.getBuilder()));
            commandList.execute("POISpellPhonenumberListener#requestRowsBefore(TEL_LIST)");
        } else if (n == 40211) {
            TelUniqueListRow telUniqueListRow = (TelUniqueListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOITelUniqueSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(telUniqueListRow.getAnchor(), false, telUniqueListRow.getOffset(), slidingListModelApp, telUniqueListRow.getBuilder()));
            commandList.execute("POISpellPhonenumberListener#requestRowsBefore(TEL_UNIQUE_LIST)");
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

