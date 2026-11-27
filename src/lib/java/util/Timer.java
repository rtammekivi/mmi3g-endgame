// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import com.ibm.oti.util.Msg;

public class Timer
{
    private TimerImpl impl;
    private Object finalizer;
    
    public Timer(final boolean b) {
        this.finalizer = new Object() {
            public void finalize() {
                synchronized (Timer.this.impl) {
                    Timer.this.impl.finished = true;
                    Timer.this.impl.notify();
                }
            }
        };
        this.impl = new TimerImpl(b);
    }
    
    public Timer() {
        this.finalizer = new Object() {
            public void finalize() {
                synchronized (Timer.this.impl) {
                    Timer.this.impl.finished = true;
                    Timer.this.impl.notify();
                }
            }
        };
        this.impl = new TimerImpl(false);
    }
    
    public void cancel() {
        this.impl.cancel();
    }
    
    public void schedule(final TimerTask timerTask, final Date date) {
        if (date.getTime() < 0L) {
            throw new IllegalArgumentException();
        }
        final long n = date.getTime() - System.currentTimeMillis();
        this.scheduleImpl(timerTask, (n < 0L) ? 0L : n, -1L, false);
    }
    
    public void schedule(final TimerTask timerTask, final long n) {
        if (n < 0L) {
            throw new IllegalArgumentException();
        }
        this.scheduleImpl(timerTask, n, -1L, false);
    }
    
    public void schedule(final TimerTask timerTask, final long n, final long n2) {
        if (n < 0L || n2 <= 0L) {
            throw new IllegalArgumentException();
        }
        this.scheduleImpl(timerTask, n, n2, false);
    }
    
    public void schedule(final TimerTask timerTask, final Date date, final long n) {
        if (n <= 0L || date.getTime() < 0L) {
            throw new IllegalArgumentException();
        }
        final long n2 = date.getTime() - System.currentTimeMillis();
        this.scheduleImpl(timerTask, (n2 < 0L) ? 0L : n2, n, false);
    }
    
    public void scheduleAtFixedRate(final TimerTask timerTask, final long n, final long n2) {
        if (n < 0L || n2 <= 0L) {
            throw new IllegalArgumentException();
        }
        this.scheduleImpl(timerTask, n, n2, true);
    }
    
    public void scheduleAtFixedRate(final TimerTask timerTask, final Date date, final long n) {
        if (n <= 0L || date.getTime() < 0L) {
            throw new IllegalArgumentException();
        }
        final long n2 = date.getTime() - System.currentTimeMillis();
        this.scheduleImpl(timerTask, (n2 < 0L) ? 0L : n2, n, true);
    }
    
    private void scheduleImpl(final TimerTask timerTask, final long n, final long period, final boolean fixedRate) {
        synchronized (this.impl) {
            if (this.impl.cancelled) {
                throw new IllegalStateException(Msg.getString("K00f3"));
            }
            final long when = n + System.currentTimeMillis();
            if (when < 0L) {
                throw new IllegalArgumentException(Msg.getString("K00f5"));
            }
            if (timerTask.isScheduled()) {
                throw new IllegalStateException(Msg.getString("K00f6"));
            }
            if (timerTask.isCancelled()) {
                throw new IllegalStateException(Msg.getString("K00f7"));
            }
            timerTask.when = when;
            timerTask.period = period;
            timerTask.fixedRate = fixedRate;
            this.impl.insertTask(timerTask);
        }
    }
    
    private static final class TimerImpl extends Thread
    {
        private boolean cancelled;
        private boolean finished;
        private TimerTree tasks;
        
        TimerImpl(final boolean daemon) {
            this.cancelled = false;
            this.finished = false;
            this.tasks = new TimerTree();
            this.setDaemon(daemon);
            this.start();
        }
        
        public void run() {
            while (true) {
                TimerTask task;
                synchronized (this) {
                    if (this.cancelled) {
                        return;
                    }
                    if (this.tasks.isEmpty()) {
                        if (this.finished) {
                            return;
                        }
                        try {
                            this.wait();
                        }
                        catch (final Exception ex) {}
                        continue;
                    }
                    else {
                        final long currentTimeMillis = System.currentTimeMillis();
                        final TimerNode minimum = this.tasks.minimum();
                        task = minimum.task;
                        if (task.isCancelled()) {
                            this.tasks.delete(minimum);
                            continue;
                        }
                        final long n = task.when - currentTimeMillis;
                        if (n > 0L) {
                            try {
                                this.wait(n);
                            }
                            catch (final Exception ex2) {}
                            continue;
                        }
                        task.setScheduledTime(task.when);
                        this.tasks.delete(minimum);
                        if (task.period >= 0L) {
                            if (task.fixedRate) {
                                final TimerTask timerTask = task;
                                timerTask.when += task.period;
                            }
                            else {
                                task.when = System.currentTimeMillis() + task.period;
                            }
                            this.insertTask(task);
                        }
                        else {
                            task.when = 0L;
                        }
                    }
                }
                try {
                    task.run();
                }
                catch (final Exception ex3) {}
            }
        }
        
        private void insertTask(final TimerTask timerTask) {
            this.tasks.insert(new TimerNode(timerTask));
            this.notify();
        }
        
        public synchronized void cancel() {
            this.cancelled = true;
            this.tasks = new TimerTree();
            this.notify();
        }
        
        private static final class TimerNode
        {
            TimerNode parent;
            TimerNode left;
            TimerNode right;
            TimerTask task;
            
            public TimerNode(final TimerTask task) {
                this.task = task;
            }
        }
        
        private static final class TimerTree
        {
            TimerNode root;
            
            TimerTree() {
            }
            
            boolean isEmpty() {
                return this.root == null;
            }
            
            void insert(final TimerNode right) {
                TimerNode parent = null;
                TimerNode timerNode = this.root;
                while (timerNode != null) {
                    parent = timerNode;
                    if (right.task.when < timerNode.task.when) {
                        timerNode = timerNode.left;
                    }
                    else {
                        timerNode = timerNode.right;
                    }
                }
                if ((right.parent = parent) == null) {
                    this.root = right;
                }
                else if (right.task.when < parent.task.when) {
                    parent.left = right;
                }
                else {
                    parent.right = right;
                }
            }
            
            void delete(final TimerNode timerNode) {
                TimerNode successor;
                if (timerNode.left == null || timerNode.right == null) {
                    successor = timerNode;
                }
                else {
                    successor = this.successor(timerNode);
                }
                TimerNode right;
                if (successor.left != null) {
                    right = successor.left;
                }
                else {
                    right = successor.right;
                }
                if (right != null) {
                    right.parent = successor.parent;
                }
                if (successor.parent == null) {
                    this.root = right;
                }
                else if (successor == successor.parent.left) {
                    successor.parent.left = right;
                }
                else {
                    successor.parent.right = right;
                }
                if (successor != timerNode) {
                    timerNode.task = successor.task;
                }
            }
            
            private TimerNode successor(TimerNode timerNode) {
                if (timerNode.right != null) {
                    return this.minimum(timerNode.right);
                }
                TimerNode timerNode2;
                for (timerNode2 = timerNode.parent; timerNode2 != null && timerNode == timerNode2.right; timerNode = timerNode2, timerNode2 = timerNode2.parent) {}
                return timerNode2;
            }
            
            private TimerNode minimum(TimerNode left) {
                while (left.left != null) {
                    left = left.left;
                }
                return left;
            }
            
            TimerNode minimum() {
                return this.minimum(this.root);
            }
        }
    }
}
