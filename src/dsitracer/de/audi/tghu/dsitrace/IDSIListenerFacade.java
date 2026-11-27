/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 */
package de.audi.tghu.dsitrace;

import org.dsi.ifc.base.DSIListener;

public interface IDSIListenerFacade
extends DSIListener {
    public DSIListener yyGetListenerObject();

    public int yyGetUUID();

    public String yyGetListenerType();
}

