/*
 * bataille.h  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Constantes, structures et prototypes du projet "Touché-Coulé".
 */

#ifndef BATAILLE_H
#define BATAILLE_H

/* ---------- Dimensions ---------- */

#define TAILLE      10    /* la grille fait TAILLE x TAILLE cases (A..J / 1..10) */
#define NB_NAVIRES   5    /* nombre de navires dans une flotte                    */
#define MAX_TIRS    70    /* nombre de tirs autorisés en mode solo                */
#define TAILLE_NOM  30    /* taille du tableau qui contient le nom du joueur      */

/* ---------- Types de navires ---------- */

#define PORTE_AVIONS        0   /* 5 cases */
#define CROISEUR            1   /* 4 cases */
#define CONTRE_TORPILLEUR   2   /* 3 cases */
#define SOUS_MARIN          3   /* 3 cases */
#define TORPILLEUR          4   /* 2 cases */

/* ---------- Contenu d'une case de la grille "navires" ---------- */

#define EAU  -1   /* pas de navire ; sinon la case contient l'indice du navire dans flotte[] */

/* ---------- Résultats d'un tir ---------- */

#define TIR_INVALIDE  -1   /* hors de la grille (ou saisie impossible) */
#define DEJA_VISE      0   /* case déjà visée                           */
#define RATE           1   /* dans l'eau : plouf !                      */
#define TOUCHE         2   /* un navire est touché                      */
#define COULE          3   /* le navire touché est coulé                */


/* ---------- Structures ---------- */

/* Une case de la grille : ligne 0..9 (A..J), colonne 0..9 (1..10) */
typedef struct {
    int ligne;
    int colonne;
} Coord;

/* Un navire */
typedef struct {
    int   type;        /* PORTE_AVIONS, CROISEUR, ...                      */
    int   taille;      /* nombre de cases                                   */
    Coord debut;       /* case la plus en haut / la plus à gauche           */
    int   horizontal;  /* 1 = vers la droite, 0 = vers le bas              */
    int   touches;     /* nombre de cases déjà touchées                     */
} Navire;

/* Le plateau d'un joueur : sa grille et sa flotte */
typedef struct {
    int    navires[TAILLE][TAILLE];  /* EAU, ou indice du navire dans flotte[]   */
    int    tirs[TAILLE][TAILLE];     /* 0 = case jamais visée, 1 = case visée    */
    Navire flotte[NB_NAVIRES];       /* les navires posés sur la grille          */
    int    nb_navires;               /* nombre de navires réellement posés       */
} Plateau;


/* =====================================================================
 * PARTIE 1 - Structures
 * ===================================================================== */
Coord  creer_coord(int ligne, int colonne);
int    coord_valide(Coord c);
int    taille_navire(int type);
Navire creer_navire(int type, Coord debut, int horizontal);
Coord  case_du_navire(Navire n, int i);
int    navire_coule(Navire n);
void   toucher_navire(Navire *n);

/* =====================================================================
 * PARTIE 2 - Tableaux à une dimension : la flotte
 * ===================================================================== */
int compter_coules(Navire flotte[], int nb);
int flotte_coulee(Navire flotte[], int nb);
int cases_restantes(Navire flotte[], int nb);
int plus_grand_navire_restant(Navire flotte[], int nb);

/* =====================================================================
 * PARTIE 3 - Tableaux à deux dimensions : la grille
 * ===================================================================== */
void initialiser_plateau(Plateau *p);
int  placement_possible(Plateau *p, Navire n);
int  ajouter_navire(Plateau *p, Navire n);
int  tirer(Plateau *p, Coord c);
void afficher_grille(Plateau *p, int montrer_navires);
int  saisir_coord(Coord *c);

/* =====================================================================
 * PARTIE 4 - Assemblage
 * ===================================================================== */
int placer_flotte_fixe(Plateau *p);
int tour_joueur(Plateau *adversaire);

/* =====================================================================
 * PARTIE 5 - Chaînes de caractères
 * ===================================================================== */
int  longueur_chaine(char s[]);
void mettre_en_majuscules(char s[]);
void retirer_retour_ligne(char s[]);
void nom_navire(int type, char nom[]);
int  analyser_coord(char texte[], Coord *c);
void saisir_nom(char nom[], int taille_max);

/* =====================================================================
 * PARTIE 6 - Aléatoire
 * ===================================================================== */
int    entier_aleatoire(int min, int max);
Navire navire_aleatoire(int type);
void   placer_flotte_aleatoire(Plateau *p);
Coord  tir_ordinateur(Plateau *p);

#endif
