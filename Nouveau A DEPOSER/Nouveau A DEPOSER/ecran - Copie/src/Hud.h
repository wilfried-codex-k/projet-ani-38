#pragma once
#include "Plateau.h"

// Affiche le HUD : tour du joueur, temps restant, score
// Retourne le texte à dessiner (par Maelle)
class Hud {
public:
    static void TexteTour(const Plateau& p, char* buffer, int size);
    static void TexteTemps(const Plateau& p, char* buffer, int size);
    static void TexteScore(const Plateau& p, int joueur, char* buffer, int size);
};