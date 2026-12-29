import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.CopyOnWriteArrayList;

public class Enemies implements Runnable {
    private List<Entity> sprites = new CopyOnWriteArrayList<Entity>();
    private int maxPositionX;
    private int maxPositionY;
    private int speed;
    private volatile boolean alive = true;

    private Game game;
    private volatile boolean landed = false;

    public Enemies(Game game, int maxPositionX, int maxPositionY, int speed, int rows, int cols) {
        this.game = game;    
        this.maxPositionX = maxPositionX;
        this.maxPositionY = maxPositionY;
        this.speed = speed;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Entity e = new Entity("enemy.png", 20 + c * 45, 20 + r * 38, 28);
                e.setLives(r == 0 ? 2 : 1);
                e.setHitMargin(e.sizeX() / 3, e.sizeY() / 3);   // avant : / 5
                sprites.add(e);
            }
        }
    }
    public boolean hasLanded() { return landed; }

    public int getSpeed() { return speed; }
    public List<Entity> getList() { return sprites; }
    public boolean isalive() { return alive; }

    public void kill() {
        alive = false;
        for (Entity e : sprites) e.kill();   // la vue retire les JLabel
    }

    public void move() {
        boolean edge = false;
        for (Entity e : sprites) {
            int nextX = e.getX() + speed;
            if (nextX < 0 || nextX + e.sizeX() > maxPositionX) {
                edge = true;
                break;
            }
        }

        if (edge) {
            speed = -speed;                       // on inverse la direction
            for (Entity e : sprites) e.move(0, 20);   // et on descend
        } else {
            for (Entity e : sprites) e.move(speed, 0);
        }

        for (Entity e : sprites) {
            if (e.getY() + e.sizeY() >= maxPositionY) {
                landed = true;
                alive = false;
                break;
            }
        }
}

    @Override
    public void run() {
        while (alive && game.isAlive() && !sprites.isEmpty()) {
            try {
                Thread.sleep(game.delay(50));
                if (!game.isPause()) move();
            } catch (InterruptedException e) {}
        }
        alive = false;
    }
}