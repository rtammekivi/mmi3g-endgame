/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.calllists.ListEntry
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.calllists.ListEntry;

public final class Transport_calllists
extends TransportUtils {

    public static void packListEntry(Buffer buffer, ListEntry listEntry) {
        if (listEntry == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.calllists.ListEntry.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(listEntry.clEntryID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.clNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.clName));
        buffer.append(":");
        buffer.append(Long.toString(listEntry.clEntryType));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clYear));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clMonth));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clDay));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clHour));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clMinute));
        buffer.append(":");
        buffer.append(Short.toString(listEntry.clSecond));
        buffer.append("}");
    }

    public static void packListEntryArray(Buffer buffer, ListEntry[] listEntryArray) {
        if (listEntryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.calllists.ListEntry.class.getName());
        buffer.append("[]");
        for (int i = 0; i < listEntryArray.length; ++i) {
            buffer.append(":");
            Transport_calllists.packListEntry(buffer, listEntryArray[i]);
        }
        buffer.append("}");
    }

}

