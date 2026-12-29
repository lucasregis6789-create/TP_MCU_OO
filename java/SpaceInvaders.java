import java.util.List;
import java.util.concurrent.CopyOnWriteArrayList;

public class SpaceInvaders extends Game implements Runnable {
    private static final int MAX_Y = 350;
    private volatile Enemies enemies;
    private List<Bullet> bullets = new CopyOnWriteArrayList<Bullet>();

    public SpaceInvaders(View view) {
        this.view = view;
        sprite = new Sprite("player.png", 0, 300, 400);
        sprite.setX((400 - sprite.sizeX()) / 2);
        sprite.setLives(3);

        spawnWave();
        updateInfo();
        new Thread(this).start();
    }

    private void spawnWave() {
        int rows = Math.min(2 + (level - 1) / 2, 4);
        enemies = new Enemies(this, 380, 300, 5, rows, 5);
        for (Entity e : enemies.getList()) {
            e.add(view);
            view.update(e);
        }
        new Thread(enemies).start();
    }

    public Enemies getEnemies() { return enemies; }
    
    @Override
    public void launchPlayerBullet() {
        if (sprite != null) {
            launchBullet(sprite.getX() + sprite.sizeX() / 2, sprite.getY(), -1);
        }
    }

    public void collisions() {
        for (Bullet bullet : bullets) {

            if (!bullet.isalive() || bullet.getY() < 0 || bullet.getY() > MAX_Y) {
                bullet.kill();
                bullets.remove(bullet);
                continue;
            }

            // missile ennemi contre le joueur
            Sprite p = sprite;
            if (p != null && bullet.getSpeed() > 0 && bullet.collides(p)) {
                p.hit();
                bullet.kill();
                bullets.remove(bullet);
                if (!p.isalive()) sprite = null;
                updateInfo();
                continue;
            }

            // missile du joueur contre les ennemis
            if (bullet.getSpeed() < 0) {
                for (Entity enemy : enemies.getList()) {
                    if (bullet.collides(enemy)) {
                        enemy.hit();
                        if (!enemy.isalive()) {
                            enemies.getList().remove(enemy);
                            score += 10;
                            updateInfo();
                        }
                        bullet.kill();
                        bullets.remove(bullet);
                        break;
                    }
                }
            }
        }
    }

    public List<Bullet> getBullets() { return bullets; }

    private void launchBullet(final int x, final int y, final int speed) {
        Bullet bullet = new Bullet(speed, "shoot1.png", x, y, 350, this);

        bullet.setX(x - bullet.sizeX() / 2);
        if (speed < 0) {
            bullet.setY(y - bullet.sizeY()+45);
        }

        bullets.add(bullet);                  // nouveau : stockage dans la liste
        bullet.add(view);
        new Thread(bullet).start();
    }

    private static final double SHOOT_PROBABILITY = 0.05;

    public void launchEnemyBullet() {
        bullets.removeIf(b -> !b.isalive());

        double levelFactor = 1 + 0.15 * (level - 1);
        for (Entity e : enemies.getList()) {
            double chance = Math.min(0.3, SHOOT_PROBABILITY * levelFactor * (1 + e.getY() / 300.0));
            if (Math.random() < chance) {
                launchBullet(e.getX() + e.sizeX() / 2, e.getY() + e.sizeY(), 1);
            }
        }
    }

    @Override
    public void run() {
        int tick = 0;
        while (alive) {
            try {
                Thread.sleep(10);
                if (isPause()) continue;
                collisions();

                if (sprite == null || enemies.hasLanded()) {
                    end(Result.LOST);
                    break;
                }
                if (enemies.getList().isEmpty()) {          // vague détruite : niveau suivant
                    nextLevel();
                    for (Bullet b : bullets) b.kill();
                    bullets.clear();
                    spawnWave();
                    continue;
                }

                tick++;
                if (tick % 50 == 0) launchEnemyBullet();
            } catch (InterruptedException e) {}
        }
    }
}