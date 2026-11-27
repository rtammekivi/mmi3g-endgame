// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.command.ext.Monitor;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import java.util.ArrayList;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.command.CommandList;

public class CommandListQueue
{
    private LogChannel logChannel;
    private ArrayList queue;
    private CommandList active;
    private ChoiceModelApp waitSyncMonitor;
    
    public CommandListQueue() {
        this.logChannel = Framework.getLogChannel("App.Navi.Commandlist");
        this.queue = new ArrayList();
        this.active = null;
        this.waitSyncMonitor = Navigation.getModelBank().navEditWaitSyncChoice;
    }
    
    public void add(final CommandList list) {
        this.logChannel.log(10000000, 262453, list.getName());
        synchronized (this.queue) {
            this.prologue(list);
            this.queue.add(list);
            this.queue.notifyAll();
        }
    }
    
    public CommandList waitForNextActive() {
        synchronized (this.queue) {
            if (this.active != null) {
                this.epilogue(this.active);
            }
            this.active = null;
            while (this.queue.isEmpty()) {
                try {
                    this.queue.wait();
                }
                catch (final InterruptedException ex) {
                    Thread.interrupted();
                }
            }
            this.active = (CommandList)this.queue.remove(0);
            return this.active;
        }
    }
    
    public CommandList peekActiveCommandList() {
        synchronized (this.queue) {
            return this.active;
        }
    }
    
    public void abortExecution(final String s) {
        this.logChannel.log(10000000, "CommandListQueue#abortExecution( %1 )", s);
        synchronized (this.queue) {
            for (int size = this.queue.size(), i = 0; i < size; ++i) {
                final CommandList list = (CommandList)this.queue.get(i);
                this.logChannel.log(10000000, "CommandListQueue#abortExecution() - aborting queued list: %1", list);
                list.stop(s);
            }
        }
        final CommandList peekActiveCommandList = this.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            this.logChannel.log(10000000, "CommandListQueue#abortExecution() - aborting active list: %1", peekActiveCommandList);
            synchronized (peekActiveCommandList) {
                peekActiveCommandList.stop(s);
            }
        }
    }
    
    public String printStatus() {
        final StringBuffer sb = new StringBuffer();
        synchronized (this.queue) {
            if (this.active != null) {
                sb.append("active commandlist: ").append(this.active);
            }
            else {
                sb.append("no active commandlist");
            }
            sb.append('\n');
            final int size = this.queue.size();
            if (size > 0) {
                for (int i = 0; i < size; ++i) {
                    final CommandList commandList = (CommandList)this.queue.get(i);
                    sb.append("Queue #").append(i).append(": ").append(commandList);
                }
            }
            else {
                sb.append("empty commandlist queue");
            }
        }
        return sb.toString();
    }
    
    private void prologue(final CommandList list) {
        final int mode = list.getMode();
        this.logChannel.log(10000000, 262454, mode);
        list.setQueuingTime(System.currentTimeMillis());
        if (mode == 0) {
            Util.setModelStatus(this.waitSyncMonitor, 0);
        }
        final Monitor monitor = list.getMonitor();
        if (monitor != null) {
            monitor.prologue(list);
        }
    }
    
    private void epilogue(CommandList commandList) {
        int n = commandList.getMode();
        this.logChannel.log(10000000, 262455, (long)n);
        if (n == 0) {
            int n2 = this.queue.size();
            boolean bl = false;
            for (int i = 0; i < n2 && !bl; ++i) {
                CommandList commandList2 = (CommandList)this.queue.get(i);
                bl |= commandList2.getMode() == 0;
            }
            if (!bl) {
                Util.setModelStatus(this.waitSyncMonitor, 1);
            } else {
                this.logChannel.log(10000000, 262456);
            }
        }
        Monitor monitor;
        if ((monitor = commandList.getMonitor()) != null) {
            monitor.epilogue(commandList);
        }
    }
}
