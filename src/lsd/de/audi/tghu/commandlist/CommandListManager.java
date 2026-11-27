/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.commandlist;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import java.util.ArrayList;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;

public class CommandListManager {
    protected LogChannel logger;
    protected CommandList activeCommandList;
    protected ArrayList commandlistQueue = new ArrayList();
    protected DSIListener defaultHandler;

    public CommandListManager(LogChannel logChannel, DSIListener dSIListener) {
        this.logger = logChannel;
        this.defaultHandler = dSIListener;
        this.logger.log(10000000, 2032027);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setActiveCommandList(CommandList commandList) {
        this.logger.log(10000000, 2032028);
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (this.activeCommandList != null) {
                this.logger.log(10000000, 2032029, (Object)this.activeCommandList, (Object)commandList);
                this.commandlistQueue.add(commandList);
            } else {
                this.logger.log(10000000, 2032030, (Object)commandList);
                this.activeCommandList = commandList;
                this.activeCommandList.start();
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public CommandList getActiveCommandList() {
        this.logger.log(10000000, 2032031);
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            this.logger.log(10000000, 2032032, (Object)this.activeCommandList);
            return this.activeCommandList;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void removeActiveCommandList(CommandList commandList) {
        this.logger.log(10000000, 2032033);
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (commandList != this.activeCommandList) {
                this.logger.log(10000, 2032034);
            }
            this.activeCommandList = null;
            this.logger.log(10000000, 2032035);
            if (this.commandlistQueue.size() > 0) {
                this.logger.log(10000000, 2032036);
                this.activeCommandList = (CommandList)this.commandlistQueue.remove(0);
                this.activeCommandList.start();
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public DSIListener getCurrentDSIListener() {
        this.logger.log(10000000, 2032037);
        DSIListener dSIListener = null;
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (this.activeCommandList != null) {
                dSIListener = this.activeCommandList.getCurrentCommand();
                if (dSIListener == null) {
                    this.logger.log(10000000, 2032038);
                    dSIListener = this.getDefaultHandler();
                } else {
                    this.logger.log(10000000, 2032039);
                }
            } else {
                this.logger.log(10000000, 2032040);
                dSIListener = this.getDefaultHandler();
            }
        }
        return dSIListener;
    }

    LogChannel getLogChannel() {
        return this.logger;
    }

    void handleDSIException(Exception exception) {
        this.logger.log(1000000, 2032041);
        this.handleDSIException(exception, exception.getMessage());
        this.logger.log(1000000, 2032042);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String toString() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            StringBuffer stringBuffer = new StringBuffer(300);
            stringBuffer.append("\nactive cmd list: ");
            stringBuffer.append("\n");
            if (this.activeCommandList != null) {
                stringBuffer.append(this.activeCommandList.toString());
            } else {
                stringBuffer.append("no active cmd list");
            }
            stringBuffer.append("\n\n");
            stringBuffer.append("queue content: ");
            stringBuffer.append("\n");
            stringBuffer.append(this.commandlistQueue);
            return stringBuffer.toString();
        }
    }

    private void handleDSIException(Exception exception, String string) {
        int n = 10000;
        this.logger.log(1000000, 2032041);
        if (exception instanceof DSIFatalException) {
            n = 1000;
        }
        this.logger.log(n, 2032043, (Object)string, (Throwable)exception);
        this.logger.log(1000000, 2032042);
    }

    public DSIListener getDefaultHandler() {
        this.logger.log(10000000, 2032044);
        return this.defaultHandler;
    }

}

