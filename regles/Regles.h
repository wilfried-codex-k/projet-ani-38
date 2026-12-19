#pragma once
#include "Plateau.h"

struct Coup {
    Position depart;
    Position arrivee;
    int prise; // nombre de pièces prises par ce coup (0, 1 ou plus)
};

class Regles {
public:
    // Renvoie true si le déplacement simple est légal
    static bool DeplacementSimpleLegal(const Plateau& p, Position depart, Position arrivee);

    // Applique un déplacement (sans prise), gère la promotion
    static void AppliquerDeplacement(Plateau& p, Position depart, Position arrivee);

    // Applique une prise simple (pion ou dame) : enlève la pièce prise
    static void AppliquerPrise(Plateau& p, Position depart, Position arrivee, Position prise);

    // Compte les pièces prises par le joueur
    static int ScoreJoueur(const Plateau& p, int joueur);
};