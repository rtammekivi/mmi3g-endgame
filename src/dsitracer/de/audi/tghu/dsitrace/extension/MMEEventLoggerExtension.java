// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.extension;

import java.io.IOException;
import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandler;
import de.audi.tghu.dsitrace.extension.mmecli.ExecTask;
import java.util.StringTokenizer;
import java.util.ArrayList;
import de.audi.tghu.dsitrace.TraceAppenderLogService;
import java.util.Properties;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;
import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandlerFactory;
import de.audi.tghu.dsitrace.IRunnableExtension;

public class MMEEventLoggerExtension implements IRunnableExtension, IMessageLineHandlerFactory
{
    private static final String MMECLI_EXECUTABLE = "/bin/mmecli";
    private static final String PROP_EXECUTABLE = "executable";
    private static final String PROP_ARGUMENTS = "args";
    private static final String PROP_START_DELAY = "startDelay";
    private LogService fLog;
    private ServiceReference fLogChannel;
    private long fStartDelay;
    
    public MMEEventLoggerExtension() {
        this.fStartDelay = 60000L;
    }
    
    public void start(final IExtensionPointRegistry extensionPointRegistry, final Properties properties) throws Exception {
        final LogService fLog = (LogService)extensionPointRegistry.getExtensionPoint(LogService.class);
        if (fLog != null && fLog instanceof TraceAppenderLogService) {
            this.fLogChannel = TraceAppenderLogService.newLogChannelServiceReference("mmecli");
            if (this.fLogChannel != null) {
                this.fLog = fLog;
            }
        }
        final String exec = properties.getProperty("executable", "/bin/mmecli").trim();
        final String trim2 = properties.getProperty("args", "-e").trim();
        final ArrayList list = new ArrayList();
        final StringTokenizer stringTokenizer = new StringTokenizer(trim2, "@", false);
        while (stringTokenizer.hasMoreTokens()) {
            final String nextToken = stringTokenizer.nextToken();
            list.add(nextToken);
        }
        final String[] args = (String[])list.toArray(new String[list.size()]);
        final String property = properties.getProperty("startDelay");
        if (property != null) {
            try {
                final long long1 = Long.parseLong(property);
                if (long1 > 0L) {
                    this.fStartDelay = long1;
                }
            }
            catch (final Exception ex) {}
        }
        final Thread thread = new Thread(new Runnable() {
            public void run() {
                try {
                    Thread.sleep(MMEEventLoggerExtension.this.fStartDelay);
                }
                catch (final InterruptedException ex) {}
                final ExecTask execTask = new ExecTask();
                execTask.setExecutable(exec);
                execTask.addArguments(args);
                execTask.setMessageLineHandlerFactory(MMEEventLoggerExtension.this);
                execTask.execute();
            }
        });
        thread.start();
    }
    
    public void stop(final IExtensionPointRegistry extensionPointRegistry) throws Exception {
        this.fLog = null;
        this.fLogChannel = null;
    }
    
    public void log(final int n, final String s) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, s);
        }
    }
    
    public void log(final int n, final String s, final Throwable t) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, s, t);
        }
    }
    
    public IMessageLineHandler createHandler(final int n) {
        return new DefaultLineHandler(n);
    }
    
    private final class DefaultLineHandler implements IMessageLineHandler
    {
        private int level;
        
        public DefaultLineHandler(final int level) {
            this.level = level;
        }
        
        public void handleMessageLine(final String s) {
            MMEEventLoggerExtension.this.log(this.level, s);
        }
        
        public void handleFlush() throws IOException {
        }
    }
}
