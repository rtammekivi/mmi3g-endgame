// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.AbstractListModelApp;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.modelaccess.TooltipModelGUI;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;

public class TooltipModel extends ListModel implements TooltipModelApp, TooltipModelGUI
{
    private TooltipListener listener;
    
    public TooltipModel(final int n) {
        super(n);
        this.listener = AbstractModel.DUMMY_LISTENER;
    }
    
    public TooltipModel(final int n, final int n2) {
        super(n, n2);
        this.listener = AbstractModel.DUMMY_LISTENER;
    }
    
    public int getModelType() {
        return 13;
    }
    
    public void setListener(final TooltipListener listener) {
        if (listener != null) {
            this.listener = listener;
        }
    }
    
    public void setData(final ListRow[] array) {
        if (array == null || array.length == 0) {
            return;
        }
        synchronized (super.mutex) {
            this.clear();
            for (int i = 0; i < array.length; ++i) {
                this.addRow(array[i].cells);
            }
        }
        super.fireModelUpdateEvent(12, 0, 0);
    }
    
    public void updateData(final int n, final int n2, final ListCell listCell) {
        this.setCell(n, n2, listCell);
        super.fireModelUpdateEvent(10, n, n2);
    }
    
    public void requestTooltipData(final HMIModelGUI hmiModelGUI, final int n, final boolean b) {
        switch (hmiModelGUI.getModelType()) {
            case 4: {
                try {
                    this.listener.tooltipDataRequested(super.id, hmiModelGUI.getID(), n, b);
                }
                catch (final Exception ex) {
                    this.handleListenerException(ex);
                }
                break;
            }
            case 10:
            case 12: {
                final ListRow visibleRow = ((AbstractListModelApp)hmiModelGUI).getVisibleRow(n);
                if (visibleRow != null) {
                    try {
                        this.listener.tooltipDataRequested(super.id, hmiModelGUI.getID(), visibleRow, b);
                    }
                    catch (final Exception ex2) {
                        this.handleListenerException(ex2);
                    }
                    break;
                }
                AbstractModel.LC.log(10000, 1966123, super.id, n, hmiModelGUI.getID());
                break;
            }
            default: {
                AbstractModel.LC.log(10000, 1966124, super.id, hmiModelGUI.getModelType());
                break;
            }
        }
    }
    
    public void tooltipVisible(final HMIModelGUI hmiModelGUI) {
        try {
            this.listener.tooltipVisible(super.id, hmiModelGUI.getID());
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public void tooltipHidden(final HMIModelGUI hmiModelGUI) {
        this.clear();
        try {
            this.listener.tooltipHidden(super.id, hmiModelGUI.getID());
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public void fireModelUpdateEvent(final int n) {
    }
    
    public void fireModelUpdateEvent(final int n, final int n2, final int n3) {
    }
    
    public void fireModelUpdateEvent(final int n, final int n2) {
    }
}
