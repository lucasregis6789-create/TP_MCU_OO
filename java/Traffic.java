import java.util.List;
import java.util.concurrent.CopyOnWriteArrayList;

public class Traffic implements Runnable {
    private List<Car> cars = new CopyOnWriteArrayList<Car>();
    private Game game;
    private int maxPositionX;

    public Traffic(Game game, int maxPositionX, int firstLaneY, int laneStep, int[] laneSpeeds) {
        this.game = game;
        this.maxPositionX = maxPositionX;

        for (int lane = 0; lane < laneSpeeds.length; lane++) {
            int laneY = firstLaneY - lane * laneStep;
            boolean truck = (lane % 2 == 1);
            String img = truck ? "truck.png" : "car.png";
            int width = truck ? 64 : 40;

            for (int k = 0; k < 2; k++) {          // 2 véhicules par voie
                Car c = new Car(img, k * 200 + (lane * 37) % 150, laneY, width, laneSpeeds[lane]);
                c.setY(laneY + (28 - c.sizeY()) / 2);      // centré sur la voie
                c.setHitMargin(c.sizeX() / 8, c.sizeY() / 6);
                cars.add(c);
            }
        }
    }

    public List<Car> getCars() { return cars; }

    private void move() {
        for (Car c : cars) {
            int nx = c.getX() + c.speed;
            if (c.speed > 0 && nx > maxPositionX) nx = -c.sizeX();
            if (c.speed < 0 && nx + c.sizeX() < 0) nx = maxPositionX;
            c.move(nx - c.getX(), 0);
        }
    }

    @Override
    public void run() {
        while (game.isAlive()) {
            try {
                Thread.sleep(game.delay(20));
                if (!game.isPause()) move();
            } catch (InterruptedException e) {}
        }
    }
}