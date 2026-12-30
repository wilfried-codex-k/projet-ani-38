#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKWindow/NKMain.h"
#include "NKMath/NkVec.h"
#include "NKGui/Core/NkGuiDrawList.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKTime/NkClock.h"
#include "Hud.h"
#include "Plateau.h"
#include <cstdio>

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
        // Chargement de la sauvegarde au démarrage (Jalon 4 correction)
        Sauvegarde::Charger(mSauvegarde, "sauvegarde.txt");

        NkEvents().AddEventCallback<NkMouseButtonPressEvent>([this](NkMouseButtonPressEvent* e) {
            if (e->IsLeft()) {
                int caseX = (int)(e->GetX() / 80.0f);
                int caseY = (int)(e->GetY() / 80.0f);
                mDernierClicX = caseX;
                mDernierClicY = caseY;
            }
        });

        return true;
    }

    void OnTick(float32 deltaTime) override {
        float tempsMs = deltaTime * 1000.0f;
        
        if (mPlateau.PartieTerminee() && !mSauvegardeFaite) {
            mSauvegarde.meilleurScore = 20 - mPlateau.NbPieces(mPlateau.JoueurCourant() == 1 ? 2 : 1);
            mSauvegarde.joueurDernier = mPlateau.JoueurCourant();
            Sauvegarde::Enregistrer(mSauvegarde, "sauvegarde.txt");
            mSauvegardeFaite = true;
        }

        char titre[256];
        if (mDernierClicX != -1) {
            snprintf(titre, sizeof(titre), "Clic: (%d, %d) | Temps image: %.2f ms",
                     mDernierClicX, mDernierClicY, tempsMs);
        } else {
            snprintf(titre, sizeof(titre), "Temps image: %.2f ms", tempsMs);
        }
        Window().SetTitle(titre);
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override {
        float tailleCase = 80.0f;

        // --- 1. Damier ---
        for (int y = 0; y < TAILLE; y++) {
            for (int x = 0; x < TAILLE; x++) {
                nkgui::NkColor couleur;
                if ((x + y) % 2 == 0) {
                    couleur = nkgui::NkColor{240, 220, 180, 255};
                } else {
                    couleur = nkgui::NkColor{100, 60, 40, 255};
                }
                dl.AddRectFilled(
                    nkgui::NkRect{x * tailleCase, y * tailleCase, tailleCase, tailleCase},
                    couleur
                );
            }
        }

        // --- 2. Pions ---
        for (int y = 0; y < TAILLE; y++) {
            for (int x = 0; x < TAILLE; x++) {
                Case c = mPlateau.Lire(x, y);
                if (c.EstVide()) continue;

                float cx = x * tailleCase + tailleCase / 2.0f;
                float cy = y * tailleCase + tailleCase / 2.0f;
                float rayon = tailleCase * 0.35f;

                nkgui::NkColor couleurPion;
                if (c.EstBlanc()) {
                    couleurPion = nkgui::NkColor{255, 255, 255, 255};
                } else {
                    couleurPion = nkgui::NkColor{20, 20, 20, 255};
                }

                dl.AddCircleFilled(nkgui::NkVec2{cx, cy}, rayon, couleurPion);
            }
        }

        // --- 3. Surbrillance de la case selectionnee (J5) ---
        if (mDernierClicX >= 0 && mDernierClicX < TAILLE &&
            mDernierClicY >= 0 && mDernierClicY < TAILLE) {
            dl.AddRectOutline(
                nkgui::NkRect{mDernierClicX * tailleCase, mDernierClicY * tailleCase,
                              tailleCase, tailleCase},
                nkgui::NkColor{255, 255, 0, 255},
                4.0f
            );
        }

        // --- 4. HUD (par Maelle) ---
        char bufTour[64], bufTemps[64], bufScore[64];
        Hud::TexteTour(mPlateau, bufTour, sizeof(bufTour));
        Hud::TexteTemps(mPlateau, bufTemps, sizeof(bufTemps));
        Hud::TexteScore(mPlateau, mPlateau.JoueurCourant(), bufScore, sizeof(bufScore));

        nkgui::NkGuiFont* guiFont = FontBody();
        const NkFont* face = guiFont ? guiFont->Face() : nullptr;
        uint32 texId = guiFont ? guiFont->TexId() : 0u;

        if (face) {
            dl.AddText(face, texId, nkgui::NkVec2{10.f, 30.f}, bufTour,  nkgui::NkColor{255,255,255,255});
            dl.AddText(face, texId, nkgui::NkVec2{10.f, 50.f}, bufTemps, nkgui::NkColor{255,255,255,255});
            dl.AddText(face, texId, nkgui::NkVec2{10.f, 70.f}, bufScore, nkgui::NkColor{255,255,255,255});
        }
    }

private:
    Plateau mPlateau;
    int mDernierClicX = -1;
    int mDernierClicY = -1;
    DonneesSauvegardees mSauvegarde;
    bool mSauvegardeFaite = false;
};

int nkmain(const NkEntryState& etat) {
    return NkCanvasGuiApp::Run<EcranDames>(etat);
}