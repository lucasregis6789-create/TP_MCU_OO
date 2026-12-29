import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import javax.swing.Timer;

public class Controller implements KeyListener, ActionListener {
    private Game game;
    private View view;
    private GameFactory factory = new GameFactory();
    private TypeGame currentType;
    private boolean switching = false;

    public Controller(View view) {
        this.view = view;
        view.addListeners(this);
    }

    private TypeGame selectedType() {
        String choice = view.getTypeGame();
        if ("Pong".equals(choice)) return TypeGame.PONG;
        if ("Frogger".equals(choice)) return TypeGame.FROGGER;
        return TypeGame.SPACEINVADERS;
    }

    private void startGame() {
        view.clear();
        currentType = selectedType();
        view.setTheme(currentType);

        game = factory.createGame(currentType, view);
        if (game != null) {
            game.getSprite().add(view);
            view.update(game.getSprite());
            view.setButtonText("Pause");
        }
    }

    @Override
    public void actionPerformed(ActionEvent event) {
        Object source = event.getSource();

        // changement de jeu pendant une partie : on ferme l'ancien et on lance le nouveau
        if (source == view.comboBox) {
            if (game != null && game.isAlive() && !switching && selectedType() != currentType) {
                switching = true;
                game.stop();
                Timer t = new Timer(150, e -> {
                    startGame();
                    switching = false;
                });
                t.setRepeats(false);
                t.start();
            }
            return;
        }

        if (source != view.button || switching) return;

        if (game != null && game.isAlive()) {
            game.togglePlayPause();                              // Play <-> Pause
            view.setButtonText(game.isPause() ? "Play" : "Pause");
        } else {
            startGame();                                         // nouvelle partie
        }
    }

    @Override
    public void keyPressed(KeyEvent kev) {
        if (game == null || !game.isAlive() || game.isPause()) return;
        switch (kev.getKeyCode()) {
            case KeyEvent.VK_LEFT:  game.moveLeft();  break;
            case KeyEvent.VK_RIGHT: game.moveRight(); break;
            case KeyEvent.VK_UP:    game.moveUp();    break;
            case KeyEvent.VK_DOWN:  game.moveDown();  break;
            case KeyEvent.VK_SPACE: game.launchPlayerBullet(); break;
        }
    }

    @Override public void keyReleased(KeyEvent arg0) { }
    @Override public void keyTyped(KeyEvent arg0) { }
}