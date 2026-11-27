/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.offroad;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.offroad.TrDeleteTraceCommand;
import de.audi.tghu.navi.app.command.offroad.TrRenameTraceCommand;
import de.audi.tghu.navi.app.command.offroad.TrStartGuidanceCommand;
import de.audi.tghu.navi.app.command.offroad.TrStartTraceRecordingCommand;
import de.audi.tghu.navi.app.command.offroad.TrStopTraceRecordingCommand;
import de.audi.tghu.navi.app.command.offroad.TrStoreTraceCommand;
import java.util.Date;
import org.dsi.ifc.navigation.NavTraceListData;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;
import org.dsi.ifc.navigation.RouteOptions;

public class OffroadBTListener
implements ButtonListener,
ListListener,
SpellerListener {
    private NaviModelBank modelBank = Navigation.getModelBank();
    private static LogChannel logChannel;
    private long currentTraceId = -1L;
    private String currentTraceName;
    private DateMetric dateTimeLongMetric = new DateMetric(new Date(), 4);

    public OffroadBTListener() {
        logChannel = Navigation.getLogChannel();
        logChannel.log(10000000, 263441);
    }

    public void keyTyped(int n) {
        logChannel.log(10000000, 263442);
        CommandList commandList = null;
        RouteOptions routeOptions = null;
        switch (n) {
            case 40385: {
                commandList = new CommandList();
                commandList.add(new TrStartTraceRecordingCommand(0));
                break;
            }
            case 40388: {
                commandList = new CommandList();
                commandList.add(new TrStopTraceRecordingCommand());
                break;
            }
            case 40389: {
                this.dateTimeLongMetric.setDate(new Date());
                this.modelBank.navOffrBTStoreSpeller.setText(this.dateTimeLongMetric.format());
                break;
            }
            case 40376: {
                break;
            }
            case 40382: {
                this.modelBank.navOffrBTRenameTraceSpeller.setText(this.currentTraceName);
                break;
            }
            case 40384: {
                commandList = new CommandList();
                routeOptions = new RouteOptions(262144L, 0L);
                commandList.add(new TrStartGuidanceCommand(this.currentTraceId, routeOptions, true));
                break;
            }
            case 40383: {
                commandList = new CommandList();
                routeOptions = new RouteOptions(393216L, 0L);
                commandList.add(new TrStartGuidanceCommand(this.currentTraceId, routeOptions, true));
                break;
            }
            case 40387: {
                commandList = new CommandList();
                routeOptions = new RouteOptions();
                commandList.add(new TrStartGuidanceCommand(this.currentTraceId, routeOptions, true));
                break;
            }
            case 40386: {
                commandList = new CommandList();
                routeOptions = new RouteOptions(131072L, 0L);
                commandList.add(new TrStartGuidanceCommand(this.currentTraceId, routeOptions, true));
                break;
            }
            case 40381: {
                commandList = new CommandList();
                commandList.add(new TrRenameTraceCommand(this.currentTraceId, this.modelBank.navOffrBTRenameTraceSpeller.getText()));
                break;
            }
            case 40390: {
                commandList = new CommandList();
                commandList.add(new TrStoreTraceCommand(this.modelBank.navOffrBTStoreSpeller.getText()));
                break;
            }
            case 40372: {
                commandList = new CommandList();
                commandList.add(new RGStopGuidanceCommand());
                break;
            }
            case 40373: {
                commandList = new CommandList();
                commandList.add(new RGStopGuidanceCommand());
                break;
            }
            default: {
                logChannel.log(10000, 263443);
            }
        }
        if (commandList != null) {
            commandList.execute("OffroadBTListener.keyTyped");
        }
        Navigation.fireModelEvent(n);
        logChannel.log(10000000, 263444);
    }

    public void keyPressed(int n) {
        logChannel.log(10000000, 263445);
    }

    public void keyReleased(int n) {
        logChannel.log(10000000, 263446);
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
        logChannel.log(10000000, 263447);
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 263448);
        CommandList commandList = null;
        ListModelApp listModelApp = (ListModelApp)((Object)Navigation.getModelBank().getModel(n));
        switch (n) {
            case 40377: {
                String string = ((TextListCell)listModelApp.getCell(n2, 0)).getText();
                long l;
                l = ((LongListCell)listModelApp.getCell(n2, 1)).getValue();
                this.currentTraceId = l;
                this.currentTraceName = string;
                break;
            }
            case 40374: {
                String string = ((TextListCell)listModelApp.getCell(n2, 0)).getText();
                long l = ((LongListCell)listModelApp.getCell(n2, 1)).getValue();
                commandList = new CommandList();
                commandList.add(new TrDeleteTraceCommand(l));
                Navigation.getModelBank().navOffrBTDeletedNameLabel.setText(string);
                if (this.currentTraceId == l) {
                    this.currentTraceId = -1L;
                    this.currentTraceName = null;
                }
                break;
            }
            default: {
                logChannel.log(10000, 263449);
            }
        }
        if (commandList != null) {
            commandList.execute("OffroadBTListener.itemSelected");
        }
        Navigation.fireModelEvent(n);
        logChannel.log(10000000, 263450);
    }

    public void textChanged(int n, String string) {
        logChannel.log(10000000, 263451);
    }

    public void commandPressed(int n, int n2) {
        logChannel.log(10000000, 263452);
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray) {
        if (navTraceListDataArray != null) {
            this.modelBank.navOffrBTNrOfStoredPathsChoice.setValue(navTraceListDataArray.length);
            this.modelBank.navOffrBTDeleteList.setStatus(0);
            this.modelBank.navOffrBTLoadList.setStatus(0);
            this.modelBank.navOffrBTDeleteList.beginTransaction();
            this.modelBank.navOffrBTLoadList.beginTransaction();
            this.modelBank.navOffrBTDeleteList.clear();
            this.modelBank.navOffrBTLoadList.clear();
            ListCell[] listCellArray;
            for (int i = 0; i < navTraceListDataArray.length; ++i) {
                listCellArray = new ListCell[]{new TextListCell(navTraceListDataArray[i].getName()), new LongListCell(navTraceListDataArray[i].getTraceID())};
                this.modelBank.navOffrBTDeleteList.addRow(listCellArray);
                this.modelBank.navOffrBTLoadList.addRow(listCellArray);
            }
            this.modelBank.navOffrBTDeleteList.endTransaction();
            this.modelBank.navOffrBTLoadList.endTransaction();
            this.modelBank.navOffrBTDeleteList.setStatus(1);
            this.modelBank.navOffrBTLoadList.setStatus(1);
        }
    }

    public void updateTrOperatingMode(int n) {
        if (n == 3) {
            Navigation.getModelBank().navOffrBTRecordingChoice.setValue(0);
        } else {
            Navigation.getModelBank().navOffrBTRecordingChoice.setValue(1);
        }
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization) {
        int n = navTraceMemoryUtilization.getUtilization() * 100 / 255;
        if (n == 100) {
            int n2 = this.modelBank.navOffrMemoryMessageFullChoice.getValue();
            this.modelBank.navOffrMemoryMessageFullChoice.setValue(n2 == 1 ? 0 : 1);
            this.modelBank.navOffrBTMemoryStatusChoice.setValue(2);
        } else if (n > 90) {
            int n3 = this.modelBank.navOffrMemoryMessageNearlyFullChoice.getValue();
            this.modelBank.navOffrMemoryMessageNearlyFullChoice.setValue(n3 == 1 ? 0 : 1);
            this.modelBank.navOffrBTMemoryStatusChoice.setValue(1);
        } else {
            this.modelBank.navOffrBTMemoryStatusChoice.setValue(0);
        }
    }

    public long getCurrentTraceId() {
        return this.currentTraceId;
    }

    public void setCurrentTraceId(long l) {
        this.currentTraceId = l;
    }

    public String getCurrentTraceName() {
        return this.currentTraceName;
    }

    public void setCurrentTraceName(String string) {
        this.currentTraceName = string;
    }
}

