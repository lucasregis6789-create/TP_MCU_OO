public class Pong extends Game implements Runnable {
    private volatile Entity ball;
    private int speedX = 1;
    private int speedY = 1;
    private int bounces = 0;

    public Pong(View view) {
        this.view = view;

        sprite = new Sprite("paddle.png", 0, 330, 400, 60);
        sprite.setHitMargin(0, 0);                    // pas de marge pour la raquette
        sprite.setX((400 - sprite.sizeX()) / 2);
        sprite.setLives(3);

        spawnBall();
        updateInfo();
        new Thread(this).start();
    }

    private void spawnBall() {
        ball = new Entity("ball.png", 190, 40, 15);
        ball.add(view);
        view.update(ball);
        speedX = 1;
        speedY = 1;
    }

    private void moveBall() {
        Entity b = ball;
        Sprite p = sprite;
        if (b == null || p == null) return;

        if (b.getX() + b.sizeX() >= 385) speedX = -1;
        if (b.getX() <= 0) speedX = 1;
        if (b.getY() <= 0) speedY = 1;
        if (b.collides(p) && speedY > 0) {
            speedY = -1;
            bounces++;
            score += 10;
            updateInfo();
        }

        b.move(speedX, speedY);

        if (bounces >= 5) {                       // niveau réussi
            bounces = 0;
            nextLevel();
        }
        if (b.getY() > p.getY() + p.sizeY()) {
            b.kill();
            p.hit();
            updateInfo();
            if (!p.isalive()) {
                ball = null;
                end(Result.LOST);
            } else {
                spawnBall();
            }
        }
    }

    @Override
    public void run() {
        while (alive) {
            try {
                Thread.sleep(delay(10));
                if (!isPause()) moveBall();
            } catch (InterruptedException e) {}
        }
    }
}