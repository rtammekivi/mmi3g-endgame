// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.ATIPEvent;
import java.util.Stack;
import de.audi.atip.hmi.event.ATIPEventListener;

public class EventFactory implements de.audi.atip.hmi.event.EventFactory
{
    private ATIPEventListener eventReceiver;
    private Stack modelUpdateEventStack;
    
    public EventFactory(final ATIPEventListener eventReceiver) {
        this.modelUpdateEventStack = new Stack();
        this.eventReceiver = eventReceiver;
    }
    
    public void dispose(final ATIPEvent atipEvent) {
        final ModelUpdateEvent[] nestedEvents = ((ModelUpdateEvent)atipEvent).getNestedEvents();
        ((ModelUpdateEvent)atipEvent).setNestedEvents(null);
        this.modelUpdateEventStack.push(atipEvent);
        if (nestedEvents != null) {
            for (int i = 0; i < nestedEvents.length; ++i) {
                if (nestedEvents[i] != null) {
                    this.dispose(nestedEvents[i]);
                }
            }
        }
    }
    
    public synchronized ModelUpdateEvent getModelUpdateEvent() {
        if (this.modelUpdateEventStack.isEmpty()) {
            final ModelUpdateEvent modelUpdateEvent = new ModelUpdateEvent(this.eventReceiver, 10301);
            modelUpdateEvent.setEventFactory(this);
            this.modelUpdateEventStack.push(modelUpdateEvent);
        }
        return (ModelUpdateEvent)this.modelUpdateEventStack.pop();
    }
}
