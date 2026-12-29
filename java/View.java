import java.awt.BasicStroke;
import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FlowLayout;
import java.awt.Font;
import java.awt.GradientPaint;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.Image;
import java.awt.RenderingHints;
import java.awt.event.ComponentAdapter;
import java.awt.event.ComponentEvent;
import java.util.HashMap;
import java.util.Hashtable;
import java.util.Map;
import java.util.Random;
import javax.swing.BorderFactory;
import javax.swing.ImageIcon;
import javax.swing.JButton;
import javax.swing.JComboBox;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.SwingConstants;
import javax.swing.SwingUtilities;
import javax.swing.Timer;
import javax.swing.UIManager;

public class View implements Observer {
    public static final int WORLD_W = 400;
    public static final int WORLD_H = 400;

    static {
        try {
            for (UIManager.LookAndFeelInfo lf : UIManager.getInstalledLookAndFeels()) {
                if ("Nimbus".equals(lf.getName())) {
                    UIManager.setLookAndFeel(lf.getClassName());
                    break;
                }
            }
        } catch (Exception e) { }
    }

    JFrame frame = new JFrame("Arcade");
    JButton button = new JButton("Play");
    JComboBox<String> comboBox = new JComboBox<String>(new String[] { "Pong", "SpaceInvaders", "Frogger" });
    JLabel info = new JLabel(" ");
    JLabel message = new JLabel("", SwingConstants.CENTER);
    GamePanel panel = new GamePanel();
    Hashtable<Entity, JLabel> table = new Hashtable<Entity, JLabel>();

    private Map<String, ImageIcon> iconCache = new HashMap<String, ImageIcon>();
    private volatile double scale = 1;
    private volatile int offX = 0, offY = 0;
    private volatile TypeGame theme = null;
    private String currentMessage = "";

    private final int[][] stars = new int[70][3];
    {
        Random r = new Random(42);
        for (int[] s : stars) {
            s[0] = r.nextInt(WORLD_W);
            s[1] = r.nextInt(WORLD_H);
            s[2] = 1 + r.nextInt(2);
        }
    }

    public View() {
        panel.setLayout(null);

        message.setForeground(Color.WHITE);
        message.setFont(new Font("Arial", Font.BOLD, 28));
        panel.add(message);                           // ajouté en premier : au premier plan
        setMessageText("Choisis un jeu\net clique sur Play");

        button.setFocusable(false);
        comboBox.setFocusable(false);
        info.setForeground(new Color(220, 225, 240));
        info.setHorizontalAlignment(SwingConstants.RIGHT);
        info.setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 12));

        JPanel left = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 6));
        left.setOpaque(false);
        left.add(comboBox);
        left.add(button);

        JPanel bar = new JPanel(new BorderLayout());
        bar.setBackground(new Color(24, 28, 44));
        bar.add(left, BorderLayout.WEST);
        bar.add(info, BorderLayout.CENTER);

        panel.addComponentListener(new ComponentAdapter() {
            @Override
            public void componentResized(ComponentEvent e) { relayout(); }
        });

        frame.add(bar, BorderLayout.NORTH);
        frame.add(panel, BorderLayout.CENTER);
        frame.setMinimumSize(new Dimension(460, 500));
        frame.setSize(520, 600);
        frame.setLocationRelativeTo(null);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setVisible(true);
        SwingUtilities.invokeLater(this::relayout);
    }

    // ---------- accesseurs utilisés par le contrôleur et les jeux ----------

    public String getTypeGame() { return (String) comboBox.getSelectedItem(); }

    public void setTheme(TypeGame t) {
        theme = t;
        SwingUtilities.invokeLater(() -> panel.repaint());
    }

    public void setButtonText(String text) {
        SwingUtilities.invokeLater(() -> button.setText(text));
    }

    public void setInfo(String text) {
        SwingUtilities.invokeLater(() -> info.setText(text));
    }

    public void showMessage(String text) {
        SwingUtilities.invokeLater(() -> {
            setMessageText(text);
            panel.repaint();
        });
    }

    // message temporaire (changement de niveau)
    public void flashMessage(final String text, int ms) {
        SwingUtilities.invokeLater(() -> {
            setMessageText(text);
            Timer t = new Timer(ms, e -> {
                if (currentMessage.equals(text)) message.setVisible(false);
            });
            t.setRepeats(false);
            t.start();
        });
    }

    // retire l'affichage de la partie précédente
    public void clear() {
        SwingUtilities.invokeLater(() -> {
            for (JLabel l : table.values()) panel.remove(l);
            table.clear();
            message.setVisible(false);
            panel.repaint();
        });
    }

    public void addListeners(Controller controller) {
        frame.addKeyListener(controller);
        button.addActionListener(controller);
        comboBox.addActionListener(controller);
    }

    // ---------- observer : un JLabel par entité ----------

    @Override
    public void update(Observable obs) {
        SwingUtilities.invokeLater(() -> {
            Entity entity = (Entity) obs;
            JLabel jlabel = table.get(entity);

            if (!entity.isalive() && jlabel != null) {
                panel.remove(jlabel);
                table.remove(entity);
            } else if (entity.isalive() && jlabel == null) {
                jlabel = new JLabel();
                table.put(entity, jlabel);
                panel.add(jlabel);
                place(entity, jlabel);
            } else if (entity.isalive() && jlabel != null) {
                place(entity, jlabel);
            }
            panel.repaint();
        });
    }

    // ---------- mise à l'échelle monde -> écran ----------

    private void setMessageText(String text) {
        currentMessage = text;
        message.setText("<html><div style='text-align:center'>"
                + text.replace("\n", "<br>") + "</div></html>");
        message.setVisible(true);
    }

    private void relayout() {
        int w = panel.getWidth(), h = panel.getHeight();
        if (w <= 0 || h <= 0) return;

        scale = Math.min(w / (double) WORLD_W, h / (double) WORLD_H);
        offX = (int) ((w - WORLD_W * scale) / 2);
        offY = (int) ((h - WORLD_H * scale) / 2);

        iconCache.clear();
        for (Map.Entry<Entity, JLabel> en : table.entrySet()) place(en.getKey(), en.getValue());

        message.setFont(message.getFont().deriveFont((float) Math.max(14, 28 * scale)));
        message.setBounds(offX, offY + (int) ((WORLD_H - 100) / 2 * scale),
                (int) (WORLD_W * scale), (int) (100 * scale));
        panel.repaint();
    }

    private void place(Entity e, JLabel l) {
        int w = Math.max(1, (int) Math.round(e.sizeX() * scale));
        int h = Math.max(1, (int) Math.round(e.sizeY() * scale));

        Integer prev = (Integer) l.getClientProperty("w");
        if (prev == null || prev.intValue() != w) {
            l.setIcon(scaledIcon(e.getOriginalImage(), w, h));
            l.putClientProperty("w", w);
        }
        l.setBounds(offX + (int) Math.round(e.getX() * scale),
                offY + (int) Math.round(e.getY() * scale), w, h);
    }

    private ImageIcon scaledIcon(Image img, int w, int h) {
        String key = System.identityHashCode(img) + "@" + w + "x" + h;
        return iconCache.computeIfAbsent(key,
                k -> new ImageIcon(img.getScaledInstance(w, h, Image.SCALE_SMOOTH)));
    }

    // ---------- skin : fond de la zone de jeu ----------

    private class GamePanel extends JPanel {
        GamePanel() { setBackground(new Color(10, 12, 24)); }

        @Override
        protected void paintComponent(Graphics g0) {
            super.paintComponent(g0);
            Graphics2D g = (Graphics2D) g0.create();
            g.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
            g.translate(offX, offY);
            g.scale(scale, scale);
            g.setClip(0, 0, WORLD_W, WORLD_H);
            paintWorld(g);
            g.dispose();
        }
    }

    private void paintWorld(Graphics2D g) {
        TypeGame t = theme;

        if (t == TypeGame.FROGGER) {
            g.setColor(new Color(46, 125, 50));                  // herbe : arrivée et départ
            g.fillRect(0, 0, WORLD_W, 64);
            g.fillRect(0, 304, WORLD_W, WORLD_H - 304);
            g.setColor(new Color(59, 63, 74));                   // route
            g.fillRect(0, 64, WORLD_W, 240);
            g.setColor(new Color(255, 235, 59));
            g.fillRect(0, 60, WORLD_W, 4);                       // ligne d'arrivée
            g.setColor(new Color(230, 230, 230, 150));
            g.setStroke(new BasicStroke(2, BasicStroke.CAP_BUTT, BasicStroke.JOIN_MITER,
                    10, new float[] { 14, 12 }, 0));
            for (int i = 1; i < 6; i++) g.drawLine(0, 64 + 40 * i, WORLD_W, 64 + 40 * i);

        } else if (t == TypeGame.SPACEINVADERS) {
            g.setPaint(new GradientPaint(0, 0, new Color(5, 5, 26), 0, WORLD_H, new Color(35, 20, 90)));
            g.fillRect(0, 0, WORLD_W, WORLD_H);
            g.setColor(new Color(255, 255, 255, 170));
            for (int[] s : stars) g.fillOval(s[0], s[1], s[2], s[2]);

        } else if (t == TypeGame.PONG) {
            g.setColor(new Color(8, 14, 14));
            g.fillRect(0, 0, WORLD_W, WORLD_H);
            g.setColor(new Color(22, 44, 32));
            g.setStroke(new BasicStroke(1));
            for (int i = 40; i < WORLD_W; i += 40) g.drawLine(i, 0, i, WORLD_H);
            for (int i = 40; i < WORLD_H; i += 40) g.drawLine(0, i, WORLD_W, i);
            g.setColor(new Color(0, 230, 118));
            g.setStroke(new BasicStroke(3));
            g.drawRect(2, 2, WORLD_W - 4, WORLD_H - 4);

        } else {
            g.setPaint(new GradientPaint(0, 0, new Color(16, 20, 44), 0, WORLD_H, new Color(40, 28, 80)));
            g.fillRect(0, 0, WORLD_W, WORLD_H);
        }
    }
}