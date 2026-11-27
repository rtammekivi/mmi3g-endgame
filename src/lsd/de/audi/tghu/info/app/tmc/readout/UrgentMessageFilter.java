/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.log.LogChannel;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Set;
import org.dsi.ifc.tmc.TmcMessageExt;

public class UrgentMessageFilter {
    private HashMap shownMsgsMap;
    private ArrayList msgs;
    private LogChannel logger;

    public UrgentMessageFilter(LogChannel logChannel) {
        this.logger = logChannel;
        this.shownMsgsMap = new HashMap((int)16);
        this.msgs = new ArrayList((int)16);
        this.logger.log((int)10000000, (String)"[UrgentMessageFilter#ctor] Called.");
    }

    public void filterMessages(TmcMessageExt[] tmcMessageExtArray) {
        this.logger.log((int)10000000, (String)"[UrgentMessageFilter#filterMessages] Called, messages: %1", (long)((long)tmcMessageExtArray.length));
        this.msgs.clear();
        for (int i = 0; i < tmcMessageExtArray.length; ++i) {
            if (this.shownMsgsMap.get((Object)new Long((long)tmcMessageExtArray[i].getMessageID())) == null) {
                this.logger.log((int)10000000, (String)"[UrgentMessageFilter#filterMessages] Message was not shown yet, add to internal queue! Message: %1", (Object)tmcMessageExtArray[i]);
                this.msgs.add((Object)tmcMessageExtArray[i]);
            }
            else {
                this.logger.log((int)10000000, (String)"[UrgentMessageFilter#filterMessages] Message was already shown, ignore it! Message: %1", (Object)tmcMessageExtArray[i]);
            }
        }
        Set set = this.shownMsgsMap.keySet();
        Iterator iterator = set.iterator();
        boolean bl = false;
        while (iterator.hasNext()) {
            Long l = (Long)iterator.next();
            for (int i = 0; i < tmcMessageExtArray.length; ++i) {
                if (tmcMessageExtArray[i].getMessageID() == l.longValue()) {
                    bl = true;
                }
            }
            if (!bl) {
                iterator.remove();
                this.logger.log((int)10000000, (String)"[UrgentMessageFilter#filterMessages] Message with ID '%1' removed from map which contains shown msgs.", (long)l.longValue());
            }
            else {
                bl = false;
            }
        }
        this.logger.log((int)10000000, (String)"[UrgentMessageFilter#filterMessages] Map containing shown messages is of size: %1", (long)((long)this.shownMsgsMap.size()));
    }

    public void setMessageAsShown(TmcMessageExt tmcMessageExt) {
        this.shownMsgsMap.put((Object)new Long((long)tmcMessageExt.getMessageID()), (Object)tmcMessageExt);
    }

    public List getMessagesForShowing() {
        return this.msgs;
    }
}

