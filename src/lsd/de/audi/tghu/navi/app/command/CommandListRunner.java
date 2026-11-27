/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.CommandListQueue;

public class CommandListRunner
implements Runnable {
    private LogChannel logChannel;
    private CommandListQueue queue;

    public CommandListRunner(LogChannel logChannel, CommandListQueue commandListQueue) {
        this.logChannel = logChannel;
        this.queue = commandListQueue;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void run() {
        Thread.currentThread().setName(Thread.currentThread().getName() + "Nav CommandList Worker");
        while (true) {
            CommandList commandList;
            synchronized (commandList = this.queue.waitForNextActive()) {
                this.logChannel.log(1000000, 262521, (Object)commandList);
                long l = System.currentTimeMillis();
                while (commandList.hasNext()) {
                    Command command = commandList.next();
                    long l2 = command.getTimeout();
                    int n = commandList.getPos() + 1;
                    int n2 = commandList.size();
                    this.logChannel.log(1000000, 262522, (Object)command, (long)n, (long)n2);
                    long l3 = System.currentTimeMillis();
                    try {
                        command.execute();
                    }
                    catch (Exception exception) {
                        this.logChannel.log(10000, 262523, (Object)command, (Object)commandList, (Throwable)exception);
                        break;
                    }
                    if (l2 == -1L) {
                        while (commandList.hasActiveCommand()) {
                            try {
                                commandList.wait();
                            }
                            catch (InterruptedException interruptedException) {
                                Thread.interrupted();
                            }
                        }
                    } else {
                        boolean bl = true;
                        while (commandList.hasActiveCommand()) {
                            if (bl) {
                                long l4 = l3 + l2 + 1L - System.currentTimeMillis();
                                if (l4 > 0L) {
                                    try {
                                        commandList.wait(l4);
                                    }
                                    catch (InterruptedException interruptedException) {
                                        Thread.interrupted();
                                    }
                                } else if (!OperationManager.getInstance().isFullyOperable()) {
                                    this.logChannel.log(100000, "CommandListRunner#run() - time is up for '%1', but navigation seems to be not operable any longer!", (Object)command);
                                    bl = false;
                                } else {
                                    String string = "Command '" + command + "' did not respond in time";
                                    this.logChannel.log(10000, 262524, (Object)string);
                                    commandList.commandAborted(string);
                                    break;
                                }
                            } else {
                                this.logChannel.log(100000, "CommandListRunner#run() - timeouts currently disabled for '%1'!", (Object)command);
                                try {
                                    commandList.wait();
                                }
                                catch (InterruptedException interruptedException) {
                                    Thread.interrupted();
                                }
                            }
                        }
                    }
                }
                switch (commandList.getStatus()) {
                    case 1: {
                        this.logChannel.log(10000, "CommandListRunner#run() - Active command list %1 has been stopped!", (Object)commandList);
                        break;
                    }
                    case 2: {
                        this.logChannel.log(10000, 262525, (Object)commandList);
                        break;
                    }
                    default:
                }
                long l5 = System.currentTimeMillis();
                long l6 = l5 - l;
                long l7 = l - commandList.getQueuingTime();
                this.logChannel.log(1000000, 262526, (Object)commandList.getName(), l6, l7);
            }
        }
    }
}

