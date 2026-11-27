/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.tmc.TmcMessageExt
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.tmc.TmcMessageExt;

public final class Transport_tmc
extends TransportUtils {

    public static void packTmcMessageExt(Buffer buffer, TmcMessageExt tmcMessageExt) {
        if (tmcMessageExt == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tmc.TmcMessageExt.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.messageID));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.streetSignId));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.directionOfRoad1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.directionOfRoad2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.startLocation));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.endLocation));
        buffer.append(":");
        TransportUtils.packStringArray(buffer, tmcMessageExt.eventText);
        buffer.append(":");
        TransportUtils.packIntArray(buffer, tmcMessageExt.iconListId);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.onRoute));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.eventAverageSpeed));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.eventDuration));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.isBidirectional));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.hasGeoPos));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.geoPosLongitude));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.geoPosLatitude));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.eventDelay));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.distanceToEvent));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.messageCount));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.versionInfo));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.attentionPoint1));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.attentionPoint2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.providerName));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.timeStamp));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.roadName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.isArea));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.shouldBeAnnounced));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.roadNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tmcMessageExt.urbanFlag));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.reserved));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.locationID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.urgent));
        buffer.append(":");
        buffer.append(Short.toString(tmcMessageExt.countryCodeTMC));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.roadClass));
        buffer.append(":");
        TransportUtils.packIntArray(buffer, tmcMessageExt.eventCode);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tmcMessageExt.rawData));
        buffer.append(":");
        buffer.append(Long.toString(tmcMessageExt.affectedRoadLength));
        buffer.append("}");
    }

    public static void packTmcMessageExtArray(Buffer buffer, TmcMessageExt[] tmcMessageExtArray) {
        if (tmcMessageExtArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tmc.TmcMessageExt.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tmcMessageExtArray.length; ++i) {
            buffer.append(":");
            Transport_tmc.packTmcMessageExt(buffer, tmcMessageExtArray[i]);
        }
        buffer.append("}");
    }

}

