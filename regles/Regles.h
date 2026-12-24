#pragma once
#include "Plateau.h"

class Regles {
public:
    // Déplacement simple (sans prise)
    static bool DeplacementSimpleLegal(const Plateau& p, Position depart, Position arrivee);
    static void AppliquerDeplacement(Plateau& p, Position depart, Position arrivee);

    // Prise : vérifie que la case intermédiaire contient une pièce adverse et que l'arrivée est vide
    static bool PriseLegale(const Plateau& p, Position depart, Position arrivee);
    static void AppliquerPrise(Plateau& p, Position depart, Position arrivee);

    // Score = pièces adverses capturées
    static int ScoreJoueur(const Plateau& p, int joueur);
};