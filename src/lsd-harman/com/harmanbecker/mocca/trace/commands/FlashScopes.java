// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.commands;

import java.io.OutputStream;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.scopes.BinaryPersistence;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;

public class FlashScopes extends ACommandHandler
{
    private ScopeManager mgr;
    private BinaryPersistence persist;
    
    public FlashScopes(final IMessageCreator messageCreator, final ScopeManager mgr) {
        super(messageCreator);
        this.mgr = mgr;
        this.persist = new BinaryPersistence(this.mgr.getProcessName());
    }
    
    public void execute(final int n, final OutputStream outputStream) {
        switch (n) {
            case 1: {
                if (this.persist.storePersistence(this.mgr)) {
                    this.getMessageCreator().createLogMessage((byte)64, 256, null).send(outputStream);
                    break;
                }
                break;
            }
            case 0: {
                if (this.persist.remove()) {
                    this.getMessageCreator().createLogMessage((byte)64, 258, null).send(outputStream);
                    break;
                }
                break;
            }
            default: {
                this.warn("Java-Tracer.FlashScopes:unknown flash scopes subtype: " + n, null);
                break;
            }
        }
    }
}
