/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.DSIDiagHMIAttribsListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;

public final class DSIDiagHMIAttribsProxy
extends AbstractBaseTraceProxy
implements DSIDiagHMIAttribs {

    public DSIDiagHMIAttribsProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSIDiagHMIAttribsListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

}

