/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.obexauthentication;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIObexAuthentication
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final short RT_SETAUTHENTICATIONINFO = 1000;
    public static final short RP_AUTHENTICATIONREQUIRED = 2000;
    public static final short RP_INDAUTHENTICATION = 2001;

    public void setAuthenticationInfo(String var1, String var2, String var3) throws DSINonFatalException, DSIFatalException;
}

