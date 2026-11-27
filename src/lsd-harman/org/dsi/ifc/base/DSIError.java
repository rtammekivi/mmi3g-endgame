/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.base;

public interface DSIError {
    public static final int ERROR_MOCCA_UNKNOWN = -1;
    public static final int ERROR_MOCCA_NOTINITIALIZED = 1;
    public static final int ERROR_MOCCA_VERSIONMISMATCH = 2;
    public static final int ERROR_MOCCA_BUSY = 4;
    public static final int ERROR_MOCCA_REQUESTERROR = 5;
    public static final int ERROR_MOCCA_RESPONSEERROR = 6;
    public static final int ERROR_MOCCA_INVALIDARGUMENT = 17;
    public static final int ERROR_MOCCA_INVALIDATTRIBUTE = 18;
    public static final int ERROR_MOCCA_INVALIDSTATE = 19;
    public static final int ERROR_MOCCA_NOTIMPLEMENTED_REQUEST = 10;
    public static final int ERROR_MOCCA_CRITICALTEMPERATURE = 4097;
    public static final int ERROR_MOCCA_CRITICALVOLTAGE = 4098;
    public static final int ERROR_MOCCA_LAST = 32768;
    public static final int ERROR_LISTENER_UPDATE_UNKNOWNFUNCTION = 8000;
    public static final int ERROR_LISTENER_RESPONSE_UNKNOWNFUNCTION = 8010;
    public static final int ERROR_LISTENER_RESPONSE_NONFATALEXCEPTION = 8011;
    public static final int ERROR_LISTENER_RESPONSE_FATALEXCEPTION = 8012;
    public static final int ERROR_LISTENER_RESPONSE_IOEXCEPTION = 8013;
    public static final int ERROR_LISTENER_UPDATE_CLASSCASTEXCEPTION = 8100;
    public static final int ERROR_LISTENER_RESPONSE_CLASSCASTEXCEPTION = 8101;
    public static final int ERROR_LISTENER_ADDLISTENER_CLASSCASTEXCEPTION = 8102;
    public static final int ERROR_DECODER_COMPILE = 8200;
}

