/*
 * fonctions.c  --  C'EST CE FICHIER QUE VOUS DEVEZ COMPLÉTER
 *
 * Projet "Touché-Coulé" - ING1 Soutien Langage C
 *
 * Chaque fonction contient pour l'instant une "fausse" implémentation
 * (un bouchon) qui permet au projet de compiler et au jeu de tourner.
 * Remplacez chaque bloc TODO par votre code, puis lancez les tests.
 *
 * Règles :
 *   - ne modifiez ni bataille.h, ni main.c, ni tests.c ;
 *   - réutilisez vos propres fonctions dès que c'est possible ;
 *   - les parties 5 (chaînes) et 6 (aléatoire) se font à la fin, quand
 *     vous aurez vu ces notions en cours. Les bouchons de ces parties
 *     utilisent des choses que vous ne connaissez pas encore : ne vous
 *     en souciez pas, vous les remplacerez.
 *
 * Le sujet détaillé (avec exemples et indices) est dans README.md.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bataille.h"


/* =====================================================================
 * PARTIE 1 - Structures
 * ===================================================================== */

/*
 * Crée et renvoie une Coord à partir d'une ligne et d'une colonne.
 */
Coord creer_coord(int ligne, int colonne)
{
    /* TODO */
    Coord c = {0, 0};
    return c;
}

/*
 * Renvoie 1 si la case c est dans la grille (ligne et colonne entre 0 et
 * TAILLE - 1), 0 sinon.
 */
int coord_valide(Coord c)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie le nombre de cases d'un navire selon son type (switch) :
 * porte-avions 5, croiseur 4, contre-torpilleur 3, sous-marin 3,
 * torpilleur 2, type inconnu 0.
 */
int taille_navire(int type)
{
    /* TODO */
    return 0;
}

/*
 * Crée et renvoie un Navire : type, taille (avec taille_navire), case de
 * début, orientation, et 0 touche.
 */
Navire creer_navire(int type, Coord debut, int horizontal)
{
    /* TODO */
    Navire n = {0};
    return n;
}

/*
 * Renvoie la coordonnée de la i-ème case du navire (i = 0 : la case de début).
 * Horizontal : on avance vers la droite (colonne + i).
 * Vertical   : on avance vers le bas   (ligne + i).
 */
Coord case_du_navire(Navire n, int i)
{
    /* TODO */
    return n.debut;
}

/*
 * Renvoie 1 si le navire est coulé (toutes ses cases touchées), 0 sinon.
 */
int navire_coule(Navire n)
{
    /* TODO */
    return 0;
}

/*
 * Ajoute une touche au navire pointé par n (sans dépasser sa taille).
 * Attention : n est un POINTEUR sur une structure -> utilisez  n->touches
 */
void toucher_navire(Navire *n)
{
    /* TODO */
}


/* =====================================================================
 * PARTIE 2 - Tableaux à une dimension : la flotte
 * ===================================================================== */

/*
 * Renvoie le nombre de navires coulés parmi les nb premiers du tableau.
 */
int compter_coules(Navire flotte[], int nb)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie 1 si les nb navires sont tous coulés, 0 sinon.
 */
int flotte_coulee(Navire flotte[], int nb)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie le nombre total de cases de navires pas encore touchées.
 */
int cases_restantes(Navire flotte[], int nb)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie la taille du plus grand navire NON coulé (0 s'ils sont tous coulés).
 */
int plus_grand_navire_restant(Navire flotte[], int nb)
{
    /* TODO */
    return 0;
}


/* =====================================================================
 * PARTIE 3 - Tableaux à deux dimensions : la grille
 * ===================================================================== */

/*
 * Vide le plateau : toutes les cases de navires valent EAU, toutes les
 * cases de tirs valent 0, et il n'y a aucun navire (nb_navires = 0).
 */
void initialiser_plateau(Plateau *p)
{
    /* TODO */
    p->nb_navires = 0;
}

/*
 * Renvoie 1 si le navire n peut être posé sur le plateau : toutes ses cases
 * sont dans la grille ET ne contiennent pas déjà un navire. 0 sinon.
 */
int placement_possible(Plateau *p, Navire n)
{
    /* TODO */
    return 0;
}

/*
 * Pose le navire n sur le plateau, si c'est possible et si la flotte n'est
 * pas pleine :
 *   - n est rangé dans p->flotte à l'indice p->nb_navires ;
 *   - chaque case du navire, dans p->navires, reçoit cet indice ;
 *   - p->nb_navires augmente de 1.
 * Renvoie 1 si le navire a été posé, 0 sinon (et rien n'est modifié).
 */
int ajouter_navire(Plateau *p, Navire n)
{
    /* TODO */
    return 0;
}

/*
 * Tire sur la case c du plateau. Renvoie :
 *   TIR_INVALIDE si c est hors de la grille,
 *   DEJA_VISE    si la case avait déjà été visée,
 *   RATE         si c'est de l'eau,
 *   TOUCHE       si un navire est touché,
 *   COULE        si un navire est touché ET coulé.
 * La case est marquée comme visée, et le navire touché reçoit une touche.
 */
int tirer(Plateau *p, Coord c)
{
    /* TODO */
    return TIR_INVALIDE;
}

/*
 * Affiche la grille (voir le format dans le README) :
 *   'o' case visée sans navire, 'X' case visée avec navire,
 *   '#' navire non touché (seulement si montrer_navires vaut 1),
 *   '.' sinon.
 */
void afficher_grille(Plateau *p, int montrer_navires)
{
    /* TODO */
    printf("  (afficher_grille n'est pas encore codee)\n");
}

/*
 * PARTIE 3 : demande une case au joueur avec scanf, sous la forme  B 7
 * (une lettre de A à J, puis un numéro de 1 à 10), jusqu'à ce qu'elle soit
 * valide. Remplit *c et renvoie 1.  Renvoie 0 si plus rien n'est lisible.
 *
 * PARTIE 5 : vous réécrirez cette fonction avec fgets et analyser_coord.
 */
int saisir_coord(Coord *c)
{
    /* TODO */
    printf("  (saisir_coord n'est pas encore codee)\n");
    return 0;
}


/* =====================================================================
 * PARTIE 4 - Assemblage
 * ===================================================================== */

/*
 * Pose sur le plateau (supposé vide) les 5 navires aux positions données
 * dans le README, en utilisant des tableaux pour décrire la flotte.
 * Renvoie le nombre de navires posés.
 */
int placer_flotte_fixe(Plateau *p)
{
    /* TODO */
    return 0;
}

/*
 * Fait jouer un tour au joueur contre le plateau adverse :
 * saisie d'une case, tir, message (plouf / touché / coulé).
 * Recommence la saisie si la case a déjà été visée.
 * Renvoie le résultat du tir (RATE, TOUCHE ou COULE),
 * ou TIR_INVALIDE si saisir_coord renvoie 0.
 */
int tour_joueur(Plateau *adversaire)
{
    /* TODO */
    printf("  (tour_joueur n'est pas encore codee : fin de la partie)\n");
    return TIR_INVALIDE;
}


/* =====================================================================
 * PARTIE 5 - Chaînes de caractères   (à faire quand vous les aurez vues)
 * ===================================================================== */

/*
 * Renvoie la longueur de la chaîne s, SANS utiliser strlen.
 */
int longueur_chaine(char s[])
{
    /* TODO */
    return 0;
}

/*
 * Transforme toutes les lettres minuscules de s en majuscules
 * (les autres caractères ne changent pas), SANS utiliser toupper.
 */
void mettre_en_majuscules(char s[])
{
    /* TODO */
}

/*
 * Supprime le(s) '\n' (et '\r') à la fin de la chaîne s, s'il y en a.
 */
void retirer_retour_ligne(char s[])
{
    /* TODO */
}

/*
 * Copie dans nom le nom du navire (en minuscules) :
 * "porte-avions", "croiseur", "contre-torpilleur", "sous-marin",
 * "torpilleur", ou "navire inconnu".
 */
void nom_navire(int type, char nom[])
{
    /* TODO (bouchon provisoire) */
    strcpy(nom, "navire");
}

/*
 * Analyse un texte comme "B7", "j10", " C 5\n" et remplit *c.
 * Renvoie 1 si le texte est une coordonnée valide, 0 sinon
 * (et dans ce cas *c n'est pas modifié). Règles précises dans le README.
 */
int analyser_coord(char texte[], Coord *c)
{
    /* TODO */
    return 0;
}

/*
 * Lit le nom du joueur au clavier avec fgets (au plus taille_max - 1
 * caractères), retire le retour à la ligne.
 * Si le nom est vide (ou si la lecture échoue), le nom devient "Amiral".
 */
void saisir_nom(char nom[], int taille_max)
{
    /* TODO (bouchon provisoire) */
    printf("(saisir_nom n'est pas encore codee : vous vous appelez Amiral)\n");
    strcpy(nom, "Amiral");
}


/* =====================================================================
 * PARTIE 6 - Aléatoire   (à faire quand vous l'aurez vu)
 * ===================================================================== */

/*
 * Renvoie un entier aléatoire entre min et max inclus.
 * Si min > max, renvoie min.
 */
int entier_aleatoire(int min, int max)
{
    /* TODO */
    return min;
}

/*
 * Crée un navire du type donné, d'orientation aléatoire, placé au hasard
 * de façon à TENIR ENTIÈREMENT dans la grille (il peut en chevaucher un autre :
 * c'est ajouter_navire qui vérifiera).
 */
Navire navire_aleatoire(int type)
{
    /* TODO */
    return creer_navire(type, creer_coord(0, 0), 1);
}

/*
 * Pose les 5 navires (un de chaque type) au hasard sur le plateau (supposé
 * vide) : pour chaque navire, on recommence tant qu'il ne peut pas être posé.
 */
void placer_flotte_aleatoire(Plateau *p)
{
    /* TODO (bouchon provisoire : on utilise la flotte fixe de la partie 4) */
    placer_flotte_fixe(p);
}

/*
 * Choisit au hasard une case que l'ordinateur n'a pas encore visée sur le
 * plateau p (on suppose qu'il en reste au moins une).
 */
Coord tir_ordinateur(Plateau *p)
{
    /* TODO (bouchon provisoire : première case libre, ligne par ligne) */
    int l, c;
    for (l = 0; l < TAILLE; l++) {
        for (c = 0; c < TAILLE; c++) {
            if (p->tirs[l][c] == 0) {
                return creer_coord(l, c);
            }
        }
    }
    return creer_coord(0, 0);
}
