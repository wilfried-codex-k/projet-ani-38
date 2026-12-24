#include <cstdio>
#include "Plateau.h"
#include "Regles.h"
#include "Sauvegarde.h"

static int gOk = 0, gKo = 0;

static void Verifier(bool condition, const char *description) {
    if (condition) { gOk++; printf("  [OK]  %s\n", description); }
    else           { gKo++; printf("  [KO]  %s\n", description); }
}

int main() {
    printf("=== TESTS JALON 1 - Les dames du carrefour ===\n\n");

    {
        printf("Etape 1 : plateau initial\n");
        Plateau p;
        Verifier(p.NbPieces(1) == 20, "20 pions blancs");
        Verifier(p.NbPieces(2) == 20, "20 pions noirs");
        Verifier(p.JoueurCourant() == 1, "les blancs commencent");
        Verifier(!p.PartieTerminee(), "partie non terminee");
    }

    {
        printf("\nEtape 2 : damier correct\n");
        Plateau p;
        Verifier(p.Lire(0, 0).EstVide(), "(0,0) claire -> vide");
        Verifier(p.Lire(1, 0).valeur == 2, "(1,0) sombre -> pion noir");
        Verifier(p.Lire(1, 8).valeur == 1, "(1,8) sombre -> pion blanc");
        Verifier(p.Lire(9, 9).EstVide(), "(9,9) claire -> vide");
    }

    {
        printf("\nEtape 3 : changement de joueur\n");
        Plateau p;
        p.ChangerJoueur();
        Verifier(p.JoueurCourant() == 2, "apres changement -> noir");
        p.ChangerJoueur();
        Verifier(p.JoueurCourant() == 1, "re-changement -> blanc");
    }

    {
        printf("\nEtape 4 : ecriture / lecture\n");
        Plateau p;
        p.Ecrire(4, 4, 3);
        Verifier(p.Lire(4, 4).valeur == 3, "dame blanche en (4,4)");
        Verifier(p.Lire(4, 4).EstDame(), "EstDame() vrai");
        Verifier(p.Lire(4, 4).EstBlanc(), "EstBlanc() vrai");
        Verifier(!p.Lire(4, 4).EstNoir(), "EstNoir() faux");
    }

    {
        printf("\nEtape 5 : limites\n");
        Plateau p;
        Verifier(p.Lire(-1, 0).valeur == -1, "hors plateau renvoie -1");
        Verifier(p.Lire(0, 10).valeur == -1, "y=10 hors plateau -> -1");
        Verifier(p.EstDansPlateau(0, 0), "(0,0) dans le plateau");
        Verifier(!p.EstDansPlateau(10, 0), "(10,0) hors plateau");
    }

    {
        printf("\nEtape 6 : comptage\n");
        Plateau p;
        p.Ecrire(1, 0, 0);
        Verifier(p.NbPieces(2) == 19, "19 pions noirs apres retrait");
        Verifier(p.NbPieces(1) == 20, "20 blancs inchanges");
    }

    {
        printf("\nEtape 7 : fin de partie\n");
        Plateau p;
        for (int y = 0; y < TAILLE; y++)
            for (int x = 0; x < TAILLE; x++)
                if (p.Lire(x, y).EstNoir()) p.Ecrire(x, y, 0);
        Verifier(p.PartieTerminee(), "plus de noirs -> terminee");
        Verifier(p.NbPieces(2) == 0, "0 pion noir");
    }

    {
        printf("\nEtape 8 : hash deterministe\n");
        Plateau p1, p2;
        Verifier(p1.Hash() == p2.Hash(), "deux plateaux identiques -> meme hash");
        p1.Ecrire(4, 4, 3);
        Verifier(p1.Hash() != p2.Hash(), "apres modification -> hash different");
    }

    {
        printf("\nEtape 9 : regle des trois repetitions\n");
        Plateau p;
        p.NoterPosition(); p.NoterPosition(); p.NoterPosition();
        Verifier(p.EstNulle(), "3 fois la meme position -> nulle");
    }

    {
        printf("\nEtape 10 : la contrainte (le temps est la vie)\n");
        Plateau p;
        float tInitial = p.TempsRestant(1);
        p.PayerAction(1);
        Verifier(p.TempsRestant(1) < tInitial, "Une action coute du temps");
        p.PasserLeTemps(200.0f);
        Verifier(p.TempsEcoule() == true, "Le temps tombe a zero");
        Verifier(p.PartieTerminee() == true, "Partie finie si plus de temps");
    }

    {
        printf("\nEtape 11 : deplacement simple legal\n");
        Plateau p;
        Plateau q;
        q.Ecrire(0, 7, 0); // libère (0,7)
        Verifier(Regles::DeplacementSimpleLegal(q, {1,8}, {0,7}), "(1,8)->(0,7) legal apres liberation");
        Verifier(!Regles::DeplacementSimpleLegal(q, {1,8}, {1,7}), "(1,8)->(1,7) illegal");
    }

    {
        printf("\nEtape 12 : promotion\n");
        Plateau p;
        p.Ecrire(1, 1, 1);
        Regles::AppliquerDeplacement(p, {1,1}, {0,0});
        Verifier(p.Lire(0,0).EstDame(), "pion blanc promu en dame");
    }

    {
        printf("\nEtape 13 : prise\n");
        Plateau p;
        p.Ecrire(0, 6, 1);
        p.Ecrire(1, 5, 2);
        Regles::AppliquerPrise(p, {0,6}, {2,4});
        Verifier(p.Lire(1, 5).EstVide(), "la piece en (1,5) est retiree");
        Verifier(p.Lire(2, 4).valeur == 1, "le pion blanc est en (2,4)");
    }

    {
        printf("\nEtape 14 : prise illegale\n");
        Plateau p;
        Verifier(!Regles::PriseLegale(p, {0,6}, {2,4}), "prise sans piece a sauter = illegale");
        p.Ecrire(1, 5, 1);
        Verifier(!Regles::PriseLegale(p, {0,6}, {2,4}), "prise sur une piece amie = illegale");
    }

    {
        printf("\nEtape 15 : victoire et defaite\n");
        Plateau p;
        for (int y = 0; y < TAILLE; y++)
            for (int x = 0; x < TAILLE; x++)
                if (p.Lire(x, y).EstNoir()) p.Ecrire(x, y, 0);
        Verifier(p.PartieTerminee(), "plus de noirs -> partie terminee (victoire blanc)");
        Verifier(Regles::ScoreJoueur(p, 1) == 20, "score blanc = 20");
    }
    {
        printf("\nEtape 16 : sauvegarde et relecture\n");
        DonneesSauvegardees d;
        d.meilleurScore = 42;
        d.tempsInitial = 120.0f;
        d.joueurDernier = 2;
        Verifier(Sauvegarde::Enregistrer(d, "test_sauvegarde.txt"), "enregistrement OK");

        DonneesSauvegardees lues;
        Verifier(Sauvegarde::Charger(lues, "test_sauvegarde.txt"), "chargement OK");
        Verifier(lues.meilleurScore == 42, "meilleurScore relu = 42");
        Verifier(lues.tempsInitial == 120.0f, "tempsInitial relu = 120");
        Verifier(lues.joueurDernier == 2, "joueurDernier relu = 2");
    }

    printf("\n=== RESULTAT : %d OK, %d KO ===\n", gOk, gKo);
    return (gKo == 0) ? 0 : 1;
}