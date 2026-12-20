#include "Hud.h"
#include <cstdio>

void Hud::TexteTour(const Plateau& p, char* buf, int size) {
    snprintf(buf, size, "Tour : %s", (p.JoueurCourant() == 1) ? "Blanc" : "Noir");
}

void Hud::TexteTemps(const Plateau& p, char* buf, int size) {
    snprintf(buf, size, "Temps restant : %.1f s", p.TempsRestant(p.JoueurCourant()));
}

void Hud::TexteScore(const Plateau& p, int joueur, char* buf, int size) {
    int score = 20 - ((joueur == 1) ? p.NbPieces(2) : p.NbPieces(1));
    snprintf(buf, size, "Score : %d", score);
}