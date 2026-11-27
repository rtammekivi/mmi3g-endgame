/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.osgi.framework.ServiceReference
 *  org.osgi.service.log.LogService
 */
package de.audi.tghu.dsitrace.extension;

import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.TraceAppenderLogService;
import de.audi.tghu.dsitrace.extension.IUserFunction;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;

public abstract class AbstractUserFunction
implements IUserFunction {
    private LogService fLog;
    private ServiceReference fLogChannel;
    public static final int LOG_ERROR = 1;
    public static final int LOG_WARNING = 2;
    public static final int LOG_INFO = 3;
    public static final int LOG_DEBUG = 4;

    final void init(IExtensionPointRegistry iExtensionPointRegistry) {
        LogService logService = (LogService)iExtensionPointRegistry.getExtensionPoint(org.osgi.service.log.LogService.class);
        if (logService != null && logService instanceof TraceAppenderLogService) {
            this.fLogChannel = TraceAppenderLogService.newLogChannelServiceReference(this.getClass().getName());
            if (this.fLogChannel != null) {
                this.fLog = logService;
            }
        }
    }

    public void log(int n, String string) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, string);
        }
    }

    public void log(int n, String string, Throwable throwable) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, string, throwable);
        }
    }


}

