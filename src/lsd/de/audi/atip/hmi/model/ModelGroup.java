// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ModelInternals;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import java.util.ArrayList;
import de.audi.atip.log.LogChannel;

public class ModelGroup
{
    private static final LogChannel LC;
    private final ArrayList eventList;
    
    public ModelGroup() {
        this.eventList = new ArrayList();
    }
    
    public void add(final HMIModelApp hmiModelApp) {
        try {
            ((ModelInternals)hmiModelApp).register(this);
        }
        catch (final NullPointerException ex) {
            ModelGroup.LC.log(10000, 1966165, ex);
        }
    }
    
    public void remove(final HMIModelApp hmiModelApp) {
        try {
            ((ModelInternals)hmiModelApp).register(null);
        }
        catch (final NullPointerException ex) {
            ModelGroup.LC.log(10000, 1966166, ex);
        }
    }
    
    public void flush() {
        final int size;
        ModelUpdateEvent[] nestedEvents;
        synchronized (this.eventList) {
            size = this.eventList.size();
            if (size > 0) {
                nestedEvents = new ModelUpdateEvent[size];
                this.eventList.toArray(nestedEvents);
                this.eventList.clear();
            }
            else {
                nestedEvents = null;
            }
        }
        ModelGroup.LC.log(10000000, 1966167, size);
        if (nestedEvents != null) {
            final HMIService hmIservice = AbstractModelBank.getHMIservice();
            final ModelUpdateEvent modelUpdateEvent = hmIservice.getModelUpdateEvent();
            modelUpdateEvent.setModelType(100);
            modelUpdateEvent.setNestedEvents(nestedEvents);
            hmIservice.postModelUpdateEvent(modelUpdateEvent);
        }
    }
    
    void addEvent(final ModelUpdateEvent modelUpdateEvent) {
        ModelGroup.LC.log(10000000, 1966168, modelUpdateEvent.getID(), modelUpdateEvent.getUpdateType());
        synchronized (this.eventList) {
            this.eventList.add(modelUpdateEvent);
        }
    }
    
    static {
        LC = AbstractModelBank.getModelLogChannel();
    }
}
