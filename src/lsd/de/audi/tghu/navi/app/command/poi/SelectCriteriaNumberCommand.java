// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command.poi;

import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.Command;

public class SelectCriteriaNumberCommand extends Command
{
    private boolean poiValueListResponded;
    private int criteriaNumber;
    private ValuelistelementHandler valuelistelementHandler;
    
    public SelectCriteriaNumberCommand(final int criteriaNumber, final ValuelistelementHandler valuelistelementHandler) {
        this.criteriaNumber = criteriaNumber;
        this.valuelistelementHandler = valuelistelementHandler;
    }
    
    public void execute() {
        LIValuelistelement liValuelistelement = null;
        final LIValuelistelement[] list = DSIResponseContainer.getInstance().getLispValueList().getList();
        if (list != null) {
            for (int i = 0; i < list.length; ++i) {
                if (list[i].criteriaNumber == this.criteriaNumber) {
                    liValuelistelement = list[i];
                    break;
                }
            }
        }
        if (liValuelistelement != null) {
            if (this.valuelistelementHandler != null) {
                this.valuelistelementHandler.handleFoundValuelistelement(liValuelistelement);
            }
            final String data = liValuelistelement.data;
            try {
                Command.logChannel.log(1000000, 262630, data);
                Navigation.getInstance().getDSINav().lispSetInput(data, true);
            }
            catch (final Exception ex) {
                this.getCommandList().commandAborted(ex);
            }
        }
        else {
            final String string = "CriteriaNumber " + this.criteriaNumber + " not found in current liValueList";
            Command.logChannel.log(10000, 262631, string);
            this.getCommandList().commandAborted(string);
        }
    }
    
    private void checkFinished() {
        if (this.poiValueListResponded) {
            this.getCommandList().commandFinished();
        }
    }
    
    public void poiValueList(final LIValuelist poiValueList, final long poiValueListCount) {
        Command.logChannel.log(1000000, "SelectCriteriaNumberCommand#poiValueList() - (# %1)", poiValueListCount);
        DSIResponseContainer.getInstance().setPOIValueList(poiValueList);
        DSIResponseContainer.getInstance().setPOIValueListCount(poiValueListCount);
        this.poiValueListResponded = true;
        this.checkFinished();
    }
    
    public interface ValuelistelementHandler
    {
        void handleFoundValuelistelement(final LIValuelistelement p0);
    }
}
