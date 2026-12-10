#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKWindow/NKMain.h"
#include "NKMath/NkVec.h"
#include "NKGui/Core/NkGuiDrawList.h"
#include "Plateau.h"

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class EcranDames : public NkCanvasGuiApp {
public:
    EcranDames() {
        Config().title = "Les dames du carrefour";
        Config().width = 800;
        Config().height = 800;
    }

    bool OnGuiInit() override {
        mPlateau.Initialiser();
        return true;
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override {
        float tailleCase = 80.0f;

        // 1. On dessine le damier
        for (int y = 0; y < TAILLE; y++) {
            for (int x = 0; x < TAILLE; x++) {
                nkgui::NkColor couleur;
                if ((x + y) % 2 == 0) {
                    couleur = nkgui::NkColor{240, 220, 180, 255}; // Beige
                } else {
                    couleur = nkgui::NkColor{100, 60, 40, 255};   // Marron
                }
                
                // CORRECTION : On utilise AddRectFilled pour remplir la case
                dl.AddRectFilled(
                    nkgui::NkRect{x * tailleCase, y * tailleCase, tailleCase, tailleCase},
                    couleur
                );
            }
        }

        // 2. On dessine les pions
        for (int y = 0; y < TAILLE; y++) {
            for (int x = 0; x < TAILLE; x++) {
                Case c = mPlateau.Lire(x, y);
                if (c.EstVide()) continue;

                float cx = x * tailleCase + tailleCase / 2.0f;
                float cy = y * tailleCase + tailleCase / 2.0f;
                float rayon = tailleCase * 0.35f;

                nkgui::NkColor couleurPion;
                if (c.EstBlanc()) {
                    couleurPion = nkgui::NkColor{255, 255, 255, 255}; // Blanc pur
                } else {
                    couleurPion = nkgui::NkColor{20, 20, 20, 255};    // Noir pur
                }

                // On utilise AddCircleFilled pour remplir le pion
                dl.AddCircleFilled(nkgui::NkVec2{cx, cy}, rayon, couleurPion);
            }
        }
    }

private:
    Plateau mPlateau;
};

int nkmain(const NkEntryState& etat) {
    return NkCanvasGuiApp::Run<EcranDames>(etat);
}