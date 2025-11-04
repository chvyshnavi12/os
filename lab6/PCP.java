import java.util.LinkedList;

public class PCP {
    public static void main(String[] args) throws InterruptedException {
        final PC pc = new PC();

        // Producer thread
        Thread t1 = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    pc.produce();
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
            }
        });

        // Consumer thread
        Thread t2 = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    pc.consume();
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
            }
        });

        t1.start();
        t2.start();

        t1.join();
        t2.join();
    }

    // Shared class
    public static class PC {
        LinkedList<Integer> list = new LinkedList<>();
        int capacity = 2; // buffer size

        // Producer method
        public void produce() throws InterruptedException {
            int value = 0;
            while (true) {
                synchronized (this) {
                    // Wait if buffer is full
                    while (list.size() == capacity)
                        wait();

                    System.out.println("Producer produced: " + value);
                    list.add(value++);

                    // Notify consumer that something is produced
                    notify();

                    // Simulate production time
                    Thread.sleep(1000);
                }
            }
        }

        // Consumer method
        public void consume() throws InterruptedException {
            while (true) {
                synchronized (this) {
                    // Wait if buffer is empty
                    while (list.size() == 0)
                        wait();

                    int val = list.removeFirst();
                    System.out.println("Consumer consumed: " + val);

                    // Notify producer that space is available
                    notify();

                    // Simulate consumption time
                    Thread.sleep(1000);
                }
            }
        }
    }
}
