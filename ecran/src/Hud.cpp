#include "Hud.h"
#include "Regles.h"
#include <cstdio>

void Hud::TexteTour(const Plateau& p, char* buf, int size) {
    snprintf(buf, size, "Tour : %s", (p.JoueurCourant() == 1) ? "Blanc" : "Noir");
}

void Hud::TexteTemps(const Plateau& p, char* buf, int size) {
    snprintf(buf, size, "Temps restant : %.1f s", p.TempsRestant(p.JoueurCourant()));
}

void Hud::TexteScore(const Plateau& p, int joueur, char* buf, int size) {
        int score = Regles::ScoreJoueur(p, joueur);
        snprintf(buf, size, "Score %s : %d", (joueur == 1) ? "Blanc" : "Noir", score);
        }