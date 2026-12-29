public class Frogger extends Game implements Runnable {
    private static final int STEP = 40;
    private static final int START_Y = 310;
    private static final int GOAL_Y = 30;
    private static final int[] LANE_SPEEDS = { 2, -3, 2, -2, 3, -2 };

    private Traffic traffic;
    private int crossings = 0;

    public Frogger(View view) {
        this.view = view;

        sprite = new Sprite("frog.png", 0, START_Y, 400, 28);
        sprite.setHitMargin(6, 6);
        sprite.setLives(3);
        resetFrog();

        traffic = new Traffic(this, 400, 270, STEP, LANE_SPEEDS);
        for (Car c : traffic.getCars()) {
            c.add(view);
            view.update(c);
        }

        updateInfo();
        new Thread(traffic).start();
        new Thread(this).start();
    }

    private void resetFrog() {
        sprite.setX((400 - sprite.sizeX()) / 2);
        sprite.setY(START_Y);
        sprite.move(0, 0);                       // notifie la vue
    }

    @Override
    public void moveUp() {
        Sprite p = sprite;
        if (p != null && p.getY() - STEP >= 0) p.move(0, -STEP);
    }

    @Override
    public void moveDown() {
        Sprite p = sprite;
        if (p != null && p.getY() + STEP <= START_Y) p.move(0, STEP);
    }

    @Override
    public void run() {
        while (alive) {
            try {
                Thread.sleep(10);
                if (isPause()) continue;
                Sprite p = sprite;

                // collision avec un véhicule
                for (Car car : traffic.getCars()) {
                    if (car.collides(p)) {
                        p.hit();
                        updateInfo();
                        if (!p.isalive()) {
                            end(Result.LOST);
                            return;
                        }
                        resetFrog();
                        break;
                    }
                }

                // arrivée en haut
                if (p.getY() <= GOAL_Y) {
                    score += 100;
                    nextLevel();                 // le trafic accélère via Game.delay()
                    resetFrog();
                }
            } catch (InterruptedException e) {}
        }
    }
}