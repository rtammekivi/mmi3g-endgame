public class Final {
    static int finalized;

    static class Res {
        byte[] pad = new byte[1000];

        protected void finalize() {
            synchronized (Final.class) {
                finalized++;
            }
        }
    }

    static int count() {
        synchronized (Final.class) {
            return finalized;
        }
    }

    public static void main(String[] args) throws Exception {
        for (int i = 0; i < 2000; i++) new Res();
        for (int i = 0; i < 100 && count() == 0; i++) {
            System.gc();
            Thread.sleep(20);
        }
        System.out.println("finalized " + (count() > 0));
        Res kept = new Res();
        System.gc();
        Thread.sleep(50);
        System.out.println("kept " + (kept.pad.length));
    }
}
