#pragma once
#include "game.h"
#include "layout.h"

// Boutons tactiles / joystick (masque de bits)
enum Btn : uint16_t {
    B_LEFT = 1, B_RIGHT = 2, B_UP = 4, B_DOWN = 8, B_FIRE = 16,
    B_PLAY = 32, B_SEL_PONG = 64, B_SEL_SI = 128, B_SEL_FROG = 256
};

// État de l'interface fourni par le contrôleur à la vue
struct UiState {
    GameType selected = GameType::Pong;
    bool     active   = false;      // une partie est en cours (vivante)
    bool     paused   = false;
    uint16_t held     = 0;          // boutons actuellement pressés
};

// Vue : dessine l'état du jeu. Pas d'Observer : la vue RELIT l'état à chaque image.
// Seules les entités qui ont bougé sont effacées puis redessinées (pas de clignotement).
class View {
public:
    void init();
    void startGame(GameType t);                      // change le thème, redessine tout
    void render(Game* g, const UiState& ui);
    void setPerfText(const char* s);                 // ligne de mesures sous le bouton Play

private:
    struct Cache { int level = -1, lives = -1, score = -1; bool active = false, paused = false;
                   int selected = -1; uint16_t held = 0xFFFF; };

    void paintBg(const Rect& r);                     // fond du thème, limité à r
    void drawEntity(Entity& e);
    void drawPanel(Game* g, const UiState& ui);
    void drawButton(const Rect& r, const char* label, uint32_t fill);
    void drawMessage(Game* g);
    void fillIn(const Rect& clip, int x, int y, int w, int h, uint32_t c);
    void box(int x, int y, int w, int h, uint32_t c);   // rectangle écran borné à la zone de jeu
    void textCentered(const Rect& r, int y, const char* s, int fontH, uint32_t fg, uint32_t bg);

    GameType theme_ = GameType::Pong;
    bool     hasTheme_ = false;
    bool     fullRedraw_ = true;
    bool     panelDirty_ = true;
    bool     msgShown_ = false;
    bool     perfDirty_ = false;
    char     perf_[48] = "";
    Cache    cache_;
    int      stars_[70][3];
};
