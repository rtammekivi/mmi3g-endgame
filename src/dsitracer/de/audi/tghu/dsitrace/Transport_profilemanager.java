/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.profilemanager.ProfileInfo
 *  org.dsi.ifc.profilemanager.ProfileSize
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.profilemanager.ProfileInfo;
import org.dsi.ifc.profilemanager.ProfileSize;

public final class Transport_profilemanager
extends TransportUtils {

    public static void packProfileInfo(Buffer buffer, ProfileInfo profileInfo) {
        if (profileInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.profilemanager.ProfileInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(profileInfo.num));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(profileInfo.name));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(profileInfo.pin));
        buffer.append(":");
        TransportUtils.packLongArray(buffer, profileInfo.accessRightsToProfile);
        buffer.append("}");
    }

    public static void packProfileInfoArray(Buffer buffer, ProfileInfo[] profileInfoArray) {
        if (profileInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.profilemanager.ProfileInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < profileInfoArray.length; ++i) {
            buffer.append(":");
            Transport_profilemanager.packProfileInfo(buffer, profileInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packProfileSize(Buffer buffer, ProfileSize profileSize) {
        if (profileSize == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.profilemanager.ProfileSize.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(profileSize.num));
        buffer.append(":");
        buffer.append(Long.toString(profileSize.size));
        buffer.append("}");
    }

    public static void packProfileSizeArray(Buffer buffer, ProfileSize[] profileSizeArray) {
        if (profileSizeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.profilemanager.ProfileSize.class.getName());
        buffer.append("[]");
        for (int i = 0; i < profileSizeArray.length; ++i) {
            buffer.append(":");
            Transport_profilemanager.packProfileSize(buffer, profileSizeArray[i]);
        }
        buffer.append("}");
    }

}

