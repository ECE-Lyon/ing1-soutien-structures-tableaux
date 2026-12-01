/*
 * main.c  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Programme principal du jeu "Touché-Coulé".
 * Il utilise les fonctions que VOUS codez dans fonctions.c.
 *
 * Astuce : ./bataille 42  lance une partie avec la graine aléatoire 42
 *          (utile à partir de la partie 6 pour rejouer la même partie).
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bataille.h"

/* Lit un entier entre min et max (fonction fournie). */
static int lire_choix(int min, int max)
{
    char ligne[50];
    int x;

    while (1) {
        printf("Votre choix (%d-%d) : ", min, max);
        if (fgets(ligne, 50, stdin) == NULL) {
            return min;
        }
        if (sscanf(ligne, "%d", &x) == 1 && x >= min && x <= max) {
            return x;
        }
    }
}

/* Affiche un message correspondant au résultat d'un tir de l'ordinateur. */
static void annoncer_tir_ordinateur(Plateau *cible, Coord c, int resultat)
{
    char nom[TAILLE_NOM];

    printf("L'ordinateur tire en %c%d : ", 'A' + c.ligne, c.colonne + 1);
    switch (resultat) {
        case RATE:   printf("plouf.\n");  break;
        case TOUCHE: printf("TOUCHE !\n"); break;
        case COULE:
            nom_navire(cible->flotte[cible->navires[c.ligne][c.colonne]].type, nom);
            printf("TOUCHE-COULE ! Votre %s est au fond de l'eau.\n", nom);
            break;
        default:     printf("tir invalide.\n"); break;
    }
}

static int flotte_complete(Plateau *p, char qui[])
{
    if (p->nb_navires != NB_NAVIRES) {
        printf("\n[!] La flotte %s n'a que %d navire(s) sur %d.\n", qui, p->nb_navires, NB_NAVIRES);
        printf("    Codez d'abord les parties 1 a 3, puis placer_flotte_fixe (partie 4).\n");
        return 0;
    }
    return 1;
}


/* ===================================================================== */
/*                               MODE SOLO                               */
/* ===================================================================== */

static void partie_solo(char nom[])
{
    Plateau ennemi;
    int nb_tirs = 0, resultat, total_cases, touches, abandon = 0;

    initialiser_plateau(&ennemi);
    placer_flotte_aleatoire(&ennemi);
    if (!flotte_complete(&ennemi, "ennemie")) {
        return;
    }
    total_cases = cases_restantes(ennemi.flotte, ennemi.nb_navires);

    printf("\nUne flotte ennemie se cache dans la grille. Vous avez %d tirs.\n", MAX_TIRS);
    printf("Legende :  . inconnu   o dans l'eau   X touche\n");

    while (!flotte_coulee(ennemi.flotte, ennemi.nb_navires) && nb_tirs < MAX_TIRS) {
        printf("\n");
        afficher_grille(&ennemi, 0);
        printf("Tir %d/%d  |  Navires coules : %d/%d  |  Plus grand navire a flot : %d cases\n",
               nb_tirs + 1, MAX_TIRS,
               compter_coules(ennemi.flotte, ennemi.nb_navires), ennemi.nb_navires,
               plus_grand_navire_restant(ennemi.flotte, ennemi.nb_navires));

        resultat = tour_joueur(&ennemi);
        if (resultat == TIR_INVALIDE) {
            abandon = 1;
            break;
        }
        nb_tirs++;
    }

    touches = total_cases - cases_restantes(ennemi.flotte, ennemi.nb_navires);

    printf("\n========== FIN DE LA PARTIE ==========\n");
    afficher_grille(&ennemi, 1);
    if (abandon) {
        printf("\nPartie interrompue.\n");
    } else if (flotte_coulee(ennemi.flotte, ennemi.nb_navires)) {
        mettre_en_majuscules(nom);
        printf("\nVICTOIRE, %s ! Flotte coulee en %d tirs.\n", nom, nb_tirs);
    } else {
        printf("\nDefaite... Il restait %d case(s) de navire a toucher.\n",
               cases_restantes(ennemi.flotte, ennemi.nb_navires));
    }
    if (nb_tirs > 0) {
        printf("Precision : %d touche(s) sur %d tirs, soit %.0f %%\n",
               touches, nb_tirs, 100.0 * touches / nb_tirs);
    }
}


/* ===================================================================== */
/*                         MODE DUEL CONTRE L'ORDI                       */
/* ===================================================================== */

static void partie_duel(char nom[])
{
    Plateau joueur, ordi;
    Coord c;
    int resultat, tours = 0, victoire = 0, abandon = 0;

    initialiser_plateau(&joueur);
    initialiser_plateau(&ordi);
    placer_flotte_aleatoire(&joueur);
    placer_flotte_aleatoire(&ordi);
    if (!flotte_complete(&joueur, "du joueur") || !flotte_complete(&ordi, "de l'ordinateur")) {
        return;
    }

    printf("\nLegende :  # votre navire   o dans l'eau   X touche\n");

    while (tours < TAILLE * TAILLE) {
        printf("\n--- VOTRE FLOTTE (%s) ---\n", nom);
        afficher_grille(&joueur, 1);
        printf("\n--- FLOTTE ENNEMIE ---\n");
        afficher_grille(&ordi, 0);

        resultat = tour_joueur(&ordi);
        if (resultat == TIR_INVALIDE) {
            abandon = 1;
            break;
        }
        if (flotte_coulee(ordi.flotte, ordi.nb_navires)) {
            victoire = 1;
            break;
        }

        c = tir_ordinateur(&joueur);
        resultat = tirer(&joueur, c);
        annoncer_tir_ordinateur(&joueur, c, resultat);
        if (flotte_coulee(joueur.flotte, joueur.nb_navires)) {
            break;
        }
        tours++;
    }

    printf("\n========== FIN DE LA PARTIE ==========\n");
    printf("--- VOTRE FLOTTE ---\n");
    afficher_grille(&joueur, 1);
    printf("--- FLOTTE ENNEMIE ---\n");
    afficher_grille(&ordi, 1);

    if (abandon) {
        printf("\nPartie interrompue.\n");
    } else if (victoire) {
        mettre_en_majuscules(nom);
        printf("\nVICTOIRE, %s ! Il vous restait %d navire(s) a flot.\n",
               nom, joueur.nb_navires - compter_coules(joueur.flotte, joueur.nb_navires));
    } else {
        printf("\nDefaite... L'ordinateur a coule toute votre flotte.\n");
    }
}


/* ===================================================================== */

int main(int argc, char *argv[])
{
    char nom[TAILLE_NOM];
    int mode;

    if (argc > 1) {
        srand((unsigned int)atoi(argv[1]));
    } else {
        srand((unsigned int)time(NULL));
    }

    printf("==============================================\n");
    printf("               TOUCHE - COULE\n");
    printf("==============================================\n\n");

    printf("Votre nom, Amiral : ");
    saisir_nom(nom, TAILLE_NOM);
    printf("\nBienvenue a bord, %s !\n\n", nom);

    printf("1 = Solo : coulez la flotte ennemie en %d tirs maximum\n", MAX_TIRS);
    printf("2 = Duel contre l'ordinateur\n");
    mode = lire_choix(1, 2);

    if (mode == 1) {
        partie_solo(nom);
    } else {
        partie_duel(nom);
    }
    return 0;
}
