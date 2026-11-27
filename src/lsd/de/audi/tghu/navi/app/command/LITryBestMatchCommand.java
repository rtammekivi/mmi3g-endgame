// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command;

import org.dsi.ifc.navigation.LocationDescriptor;
import org.dsi.ifc.navigation.TryBestMatchResultData;
import de.audi.tghu.navi.app.Navigation;
import org.dsi.ifc.addressbook.ADBEntry;

public class LITryBestMatchCommand extends Command
{
    private ADBEntry entry;
    private short adrIndex;
    
    public LITryBestMatchCommand(final ADBEntry entry, final short adrIndex) {
        this.entry = entry;
        this.adrIndex = adrIndex;
    }
    
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262462);
            Navigation.getInstance().getDSINav().liTryBestMatch((short)0, this.entry, this.adrIndex);
        }
        catch (final Exception ex) {
            this.getCommandList().commandAborted(ex);
        }
    }
    
    public void liTryBestMatchResult(final short n, final TryBestMatchResultData tryBestMatchResultData) {
        Command.logChannel.log(10000000, 262463);
        final LocationDescriptor[] location = tryBestMatchResultData.location.location;
        final short[] locationDescriptorStates = tryBestMatchResultData.locationDescriptorStates;
        int selectionCriterion = -1;
        for (int i = 0; i < location.length; ++i) {
            Command.logChannel.log(10000000, "locationDesc[%2]: %1 state: %3 (0=OK)", location[i].getData(), i, locationDescriptorStates[i]);
            if (locationDescriptorStates[i] != 0 && selectionCriterion == -1) {
                selectionCriterion = location[i].selectionCriterion;
            }
        }
        if (selectionCriterion != -1) {
            tryBestMatchResultData.location.clearSelectionCriteria(selectionCriterion);
        }
        DSIResponseContainer.getInstance().setTryBestMatchResultData(tryBestMatchResultData);
        this.getCommandList().commandFinished();
    }
}
