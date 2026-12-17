public class Threads {
    static int counter;
    static final Object lock = new Object();
    static final int[] queue = new int[16];
    static int head, tail, count;

    static void put(int v) throws InterruptedException {
        synchronized (queue) {
            while (count == queue.length) queue.wait();
            queue[tail] = v;
            tail = (tail + 1) % queue.length;
            count++;
            queue.notifyAll();
        }
    }

    static int take() throws InterruptedException {
        synchronized (queue) {
            while (count == 0) queue.wait();
            int v = queue[head];
            head = (head + 1) % queue.length;
            count--;
            queue.notifyAll();
            return v;
        }
    }

    public static void main(String[] args) throws Exception {
        Thread[] ts = new Thread[4];
        for (int i = 0; i < ts.length; i++) {
            ts[i] = new Thread() {
                public void run() {
                    for (int k = 0; k < 20000; k++) {
                        synchronized (lock) {
                            counter++;
                        }
                        if ((k & 1023) == 0) new StringBuffer().append(k).append("x").toString();
                    }
                }
            };
        }
        for (int i = 0; i < ts.length; i++) ts[i].start();
        for (int i = 0; i < ts.length; i++) ts[i].join();
        System.out.println("counter " + counter);

        final long[] sum = new long[1];
        Thread consumer = new Thread(new Runnable() {
            public void run() {
                try {
                    for (int i = 0; i < 5000; i++) sum[0] += take();
                } catch (InterruptedException e) {
                    System.out.println("unexpected interrupt");
                }
            }
        }, "consumer");
        consumer.start();
        for (int i = 0; i < 5000; i++) put(i);
        consumer.join();
        System.out.println("sum " + sum[0] + " " + consumer.getName() + " alive " + consumer.isAlive());

        Thread sleeper = new Thread() {
            public void run() {
                try {
                    Thread.sleep(100000);
                    System.out.println("woke normally");
                } catch (InterruptedException e) {
                    System.out.println("sleep interrupted " + Thread.currentThread().isInterrupted());
                }
            }
        };
        sleeper.start();
        Thread.sleep(50);
        sleeper.interrupt();
        sleeper.join();

        Thread waiter = new Thread() {
            public void run() {
                synchronized (lock) {
                    try {
                        lock.wait();
                        System.out.println("wait returned");
                    } catch (InterruptedException e) {
                        System.out.println("wait interrupted");
                    }
                }
            }
        };
        waiter.start();
        Thread.sleep(50);
        waiter.interrupt();
        waiter.join();

        long t0 = System.currentTimeMillis();
        synchronized (lock) {
            lock.wait(30);
        }
        long dt = System.currentTimeMillis() - t0;
        System.out.println("timed wait ok " + (dt >= 25 && dt < 2000));

        try {
            lock.notify();
        } catch (IllegalMonitorStateException e) {
            System.out.println("IllegalMonitorStateException");
        }

        Thread.currentThread().interrupt();
        System.out.println("interrupted " + Thread.interrupted() + " " + Thread.interrupted());
        System.out.println("main name " + Thread.currentThread().getName());
        System.out.println(new Thread().getName().startsWith("Thread-"));

        Thread late = new Thread() {
            public void run() {
                try {
                    Thread.sleep(50);
                } catch (InterruptedException e) {
                }
                System.out.println("late thread done");
            }
        };
        late.start();
        Thread boom = new Thread() {
            public void run() {
                throw new RuntimeException("boom");
            }
        };
        boom.start();
        boom.join();
        System.out.println("main done");
    }
}
