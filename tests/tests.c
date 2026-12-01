/*
 * tests.c  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Tests automatiques des fonctions de fonctions.c.
 * Lancez ce programme après chaque fonction codée : [OK] = validée.
 *
 * Non testées ici (à vérifier en jouant) : afficher_grille, saisir_coord,
 * tour_joueur, saisir_nom.
 *
 * Les parties 5 et 6 resteront [KO] tant que vous ne les aurez pas faites :
 * c'est normal !
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/bataille.h"

static int total_ok = 0, total_tests = 0;
static int fonctions_ok = 0, fonctions_total = 0;
static int erreurs_fonction = 0;

static void debut(const char *nom)
{
    erreurs_fonction = 0;
    fonctions_total++;
    printf("%-27s ", nom);
}

static void fin(void)
{
    if (erreurs_fonction == 0) {
        fonctions_ok++;
        printf("[OK]\n");
    } else {
        printf("       --> %d erreur(s)\n", erreurs_fonction);
    }
}

#define VERIFIE(cond, ...)                                  \
    do {                                                    \
        total_tests++;                                      \
        if (cond) {                                         \
            total_ok++;                                     \
        } else {                                            \
            if (erreurs_fonction == 0) printf("[KO]\n");    \
            erreurs_fonction++;                             \
            printf("   - ");                                \
            printf(__VA_ARGS__);                            \
            printf("\n");                                   \
        }                                                   \
    } while (0)

/* --- petits outils pour les tests (n'utilisent pas vos fonctions) --- */

static Coord C(int l, int c) { Coord x; x.ligne = l; x.colonne = c; return x; }

static Navire N(int type, int taille, int l, int c, int horizontal, int touches)
{
    Navire n;
    n.type = type; n.taille = taille; n.debut = C(l, c);
    n.horizontal = horizontal; n.touches = touches;
    return n;
}

static void plateau_vide(Plateau *p)
{
    int l, c;
    for (l = 0; l < TAILLE; l++)
        for (c = 0; c < TAILLE; c++) { p->navires[l][c] = EAU; p->tirs[l][c] = 0; }
    p->nb_navires = 0;
}

static int compter_cases_navire(Plateau *p)
{
    int l, c, n = 0;
    for (l = 0; l < TAILLE; l++)
        for (c = 0; c < TAILLE; c++)
            if (p->navires[l][c] != EAU) n++;
    return n;
}

/* Vérifie que chaque case de chaque navire porte bien son indice, et qu'il n'y a rien d'autre */
static int plateau_coherent(Plateau *p)
{
    int i, k, l, c, total = 0;
    for (i = 0; i < p->nb_navires; i++) {
        Navire n = p->flotte[i];
        for (k = 0; k < n.taille; k++) {
            l = n.debut.ligne + (n.horizontal ? 0 : k);
            c = n.debut.colonne + (n.horizontal ? k : 0);
            if (l < 0 || l >= TAILLE || c < 0 || c >= TAILLE) return 0;
            if (p->navires[l][c] != i) return 0;
        }
        total += n.taille;
    }
    return total == compter_cases_navire(p);
}


/* =================================================================== */

static void test_partie1(void)
{
    Coord c;
    Navire n;

    printf("\n--- PARTIE 1 : structures ---\n");

    debut("creer_coord");
    c = creer_coord(3, 7);
    VERIFIE(c.ligne == 3 && c.colonne == 7, "creer_coord(3, 7) donne {%d, %d}", c.ligne, c.colonne);
    c = creer_coord(0, 9);
    VERIFIE(c.ligne == 0 && c.colonne == 9, "creer_coord(0, 9) donne {%d, %d}", c.ligne, c.colonne);
    fin();

    debut("coord_valide");
    VERIFIE(coord_valide(C(0, 0)) == 1, "{0, 0} devrait etre valide");
    VERIFIE(coord_valide(C(9, 9)) == 1, "{9, 9} devrait etre valide");
    VERIFIE(coord_valide(C(4, 6)) == 1, "{4, 6} devrait etre valide");
    VERIFIE(coord_valide(C(10, 3)) == 0, "{10, 3} ne devrait pas etre valide");
    VERIFIE(coord_valide(C(3, 10)) == 0, "{3, 10} ne devrait pas etre valide");
    VERIFIE(coord_valide(C(-1, 5)) == 0, "{-1, 5} ne devrait pas etre valide");
    VERIFIE(coord_valide(C(5, -1)) == 0, "{5, -1} ne devrait pas etre valide");
    fin();

    debut("taille_navire");
    VERIFIE(taille_navire(PORTE_AVIONS) == 5,      "PORTE_AVIONS : %d au lieu de 5", taille_navire(PORTE_AVIONS));
    VERIFIE(taille_navire(CROISEUR) == 4,          "CROISEUR : %d au lieu de 4", taille_navire(CROISEUR));
    VERIFIE(taille_navire(CONTRE_TORPILLEUR) == 3, "CONTRE_TORPILLEUR : %d au lieu de 3", taille_navire(CONTRE_TORPILLEUR));
    VERIFIE(taille_navire(SOUS_MARIN) == 3,        "SOUS_MARIN : %d au lieu de 3", taille_navire(SOUS_MARIN));
    VERIFIE(taille_navire(TORPILLEUR) == 2,        "TORPILLEUR : %d au lieu de 2", taille_navire(TORPILLEUR));
    VERIFIE(taille_navire(42) == 0,                "type 42 : %d au lieu de 0", taille_navire(42));
    fin();

    debut("creer_navire");
    n = creer_navire(CROISEUR, C(2, 3), 1);
    VERIFIE(n.type == CROISEUR, "type = %d au lieu de CROISEUR (%d)", n.type, CROISEUR);
    VERIFIE(n.taille == 4, "taille = %d au lieu de 4 (utilisez taille_navire)", n.taille);
    VERIFIE(n.debut.ligne == 2 && n.debut.colonne == 3, "debut = {%d, %d} au lieu de {2, 3}", n.debut.ligne, n.debut.colonne);
    VERIFIE(n.horizontal == 1, "horizontal = %d au lieu de 1", n.horizontal);
    VERIFIE(n.touches == 0, "touches = %d au lieu de 0", n.touches);
    n = creer_navire(TORPILLEUR, C(7, 0), 0);
    VERIFIE(n.taille == 2 && n.horizontal == 0 && n.debut.ligne == 7,
            "torpilleur vertical en {7, 0} : taille=%d horizontal=%d", n.taille, n.horizontal);
    fin();

    debut("case_du_navire");
    n = N(CROISEUR, 4, 2, 3, 1, 0);
    c = case_du_navire(n, 0);
    VERIFIE(c.ligne == 2 && c.colonne == 3, "horizontal, case 0 : {%d, %d} au lieu de {2, 3}", c.ligne, c.colonne);
    c = case_du_navire(n, 3);
    VERIFIE(c.ligne == 2 && c.colonne == 6, "horizontal, case 3 : {%d, %d} au lieu de {2, 6}", c.ligne, c.colonne);
    n = N(CROISEUR, 4, 2, 3, 0, 0);
    c = case_du_navire(n, 2);
    VERIFIE(c.ligne == 4 && c.colonne == 3, "vertical, case 2 : {%d, %d} au lieu de {4, 3}", c.ligne, c.colonne);
    fin();

    debut("navire_coule");
    VERIFIE(navire_coule(N(TORPILLEUR, 2, 0, 0, 1, 0)) == 0, "0 touche sur 2 : pas coule");
    VERIFIE(navire_coule(N(TORPILLEUR, 2, 0, 0, 1, 1)) == 0, "1 touche sur 2 : pas coule");
    VERIFIE(navire_coule(N(TORPILLEUR, 2, 0, 0, 1, 2)) == 1, "2 touches sur 2 : coule");
    fin();

    debut("toucher_navire");
    n = N(SOUS_MARIN, 3, 0, 0, 1, 0);
    toucher_navire(&n);
    VERIFIE(n.touches == 1, "apres 1 appel : touches = %d au lieu de 1", n.touches);
    toucher_navire(&n);
    toucher_navire(&n);
    VERIFIE(n.touches == 3, "apres 3 appels : touches = %d au lieu de 3", n.touches);
    toucher_navire(&n);
    VERIFIE(n.touches == 3, "un navire coule ne peut pas etre touche plus : touches = %d au lieu de 3", n.touches);
    fin();
}

/* =================================================================== */

static void test_partie2(void)
{
    Navire f[NB_NAVIRES];

    printf("\n--- PARTIE 2 : tableaux 1D (la flotte) ---\n");

    f[0] = N(PORTE_AVIONS, 5, 0, 0, 1, 5);       /* coule        */
    f[1] = N(CROISEUR, 4, 1, 0, 1, 1);           /* 3 restantes  */
    f[2] = N(CONTRE_TORPILLEUR, 3, 2, 0, 1, 3);  /* coule        */
    f[3] = N(SOUS_MARIN, 3, 3, 0, 1, 0);         /* 3 restantes  */
    f[4] = N(TORPILLEUR, 2, 4, 0, 1, 2);         /* coule        */

    debut("compter_coules");
    VERIFIE(compter_coules(f, 5) == 3, "flotte de test : %d au lieu de 3", compter_coules(f, 5));
    VERIFIE(compter_coules(f, 2) == 1, "2 premiers navires : %d au lieu de 1", compter_coules(f, 2));
    VERIFIE(compter_coules(f, 0) == 0, "flotte vide : %d au lieu de 0", compter_coules(f, 0));
    fin();

    debut("flotte_coulee");
    VERIFIE(flotte_coulee(f, 5) == 0, "2 navires a flot : la flotte n'est pas coulee");
    VERIFIE(flotte_coulee(f, 1) == 1, "seul le porte-avions (coule) : la flotte est coulee");
    f[1].touches = 4; f[3].touches = 3;
    VERIFIE(flotte_coulee(f, 5) == 1, "tous coules : la flotte est coulee");
    f[1].touches = 1; f[3].touches = 0;
    fin();

    debut("cases_restantes");
    VERIFIE(cases_restantes(f, 5) == 6, "flotte de test : %d au lieu de 6", cases_restantes(f, 5));
    VERIFIE(cases_restantes(f, 2) == 3, "2 premiers navires : %d au lieu de 3", cases_restantes(f, 2));
    fin();

    debut("plus_grand_navire_restant");
    VERIFIE(plus_grand_navire_restant(f, 5) == 4, "flotte de test : %d au lieu de 4", plus_grand_navire_restant(f, 5));
    f[1].touches = 4;
    VERIFIE(plus_grand_navire_restant(f, 5) == 3, "croiseur coule : %d au lieu de 3", plus_grand_navire_restant(f, 5));
    f[3].touches = 3;
    VERIFIE(plus_grand_navire_restant(f, 5) == 0, "tous coules : %d au lieu de 0", plus_grand_navire_restant(f, 5));
    fin();
}

/* =================================================================== */

static void test_partie3(void)
{
    Plateau p;
    int l, c, ok, r;

    printf("\n--- PARTIE 3 : tableaux 2D (la grille) ---\n");

    debut("initialiser_plateau");
    for (l = 0; l < TAILLE; l++)
        for (c = 0; c < TAILLE; c++) { p.navires[l][c] = 7; p.tirs[l][c] = 7; }
    p.nb_navires = 7;
    initialiser_plateau(&p);
    ok = 1;
    for (l = 0; l < TAILLE; l++)
        for (c = 0; c < TAILLE; c++)
            if (p.navires[l][c] != EAU || p.tirs[l][c] != 0) ok = 0;
    VERIFIE(ok, "toutes les cases de navires doivent valoir EAU et toutes celles de tirs 0");
    VERIFIE(p.nb_navires == 0, "nb_navires = %d au lieu de 0", p.nb_navires);
    fin();

    debut("placement_possible");
    plateau_vide(&p);
    VERIFIE(placement_possible(&p, N(PORTE_AVIONS, 5, 0, 0, 1, 0)) == 1, "porte-avions en A1 horizontal : possible");
    VERIFIE(placement_possible(&p, N(PORTE_AVIONS, 5, 0, 5, 1, 0)) == 1, "porte-avions en A6 horizontal : possible (A6..A10)");
    VERIFIE(placement_possible(&p, N(PORTE_AVIONS, 5, 0, 6, 1, 0)) == 0, "porte-avions en A7 horizontal : depasse a droite");
    VERIFIE(placement_possible(&p, N(CROISEUR, 4, 7, 0, 0, 0)) == 0, "croiseur en H1 vertical : depasse en bas");
    VERIFIE(placement_possible(&p, N(CROISEUR, 4, 6, 0, 0, 0)) == 1, "croiseur en G1 vertical : possible (G..J)");
    VERIFIE(placement_possible(&p, N(TORPILLEUR, 2, -1, 0, 0, 0)) == 0, "debut hors grille : impossible");
    p.navires[3][4] = 0;   /* un navire occupe D5 */
    VERIFIE(placement_possible(&p, N(SOUS_MARIN, 3, 3, 2, 1, 0)) == 0, "sous-marin D3..D5 : chevauche D5");
    VERIFIE(placement_possible(&p, N(SOUS_MARIN, 3, 1, 4, 0, 0)) == 0, "sous-marin B5..D5 : chevauche D5");
    VERIFIE(placement_possible(&p, N(SOUS_MARIN, 3, 4, 4, 0, 0)) == 1, "sous-marin E5..G5 : possible (juste a cote)");
    fin();

    debut("ajouter_navire");
    plateau_vide(&p);
    r = ajouter_navire(&p, N(CROISEUR, 4, 1, 2, 1, 0));
    VERIFIE(r == 1, "ajout d'un croiseur en B3 sur plateau vide : renvoie %d au lieu de 1", r);
    VERIFIE(p.nb_navires == 1, "nb_navires = %d au lieu de 1", p.nb_navires);
    VERIFIE(p.flotte[0].type == CROISEUR && p.flotte[0].debut.colonne == 2, "flotte[0] ne contient pas le croiseur");
    VERIFIE(p.navires[1][2] == 0 && p.navires[1][5] == 0 && p.navires[1][6] == EAU && p.navires[1][1] == EAU,
            "les cases B3 a B6 doivent valoir 0 (indice du navire), et seulement elles");
    r = ajouter_navire(&p, N(TORPILLEUR, 2, 0, 4, 0, 0));
    VERIFIE(r == 0 && p.nb_navires == 1 && p.navires[0][4] == EAU,
            "torpilleur A5..B5 chevauche le croiseur : doit renvoyer 0 sans rien modifier");
    r = ajouter_navire(&p, N(TORPILLEUR, 2, 5, 5, 0, 0));
    VERIFIE(r == 1 && p.nb_navires == 2 && p.navires[5][5] == 1 && p.navires[6][5] == 1,
            "2e navire : ses cases doivent valoir 1 (son indice dans flotte)");
    p.nb_navires = NB_NAVIRES;
    r = ajouter_navire(&p, N(TORPILLEUR, 2, 9, 0, 1, 0));
    VERIFIE(r == 0, "flotte deja pleine (%d navires) : doit renvoyer 0", NB_NAVIRES);
    fin();

    debut("tirer");
    plateau_vide(&p);
    p.flotte[0] = N(TORPILLEUR, 2, 0, 0, 1, 0);   /* A1, A2 */
    p.navires[0][0] = 0; p.navires[0][1] = 0;
    p.nb_navires = 1;
    r = tirer(&p, C(5, 5));
    VERIFIE(r == RATE, "tir dans l'eau : %d au lieu de RATE (%d)", r, RATE);
    VERIFIE(p.tirs[5][5] == 1, "la case visee doit etre marquee dans tirs");
    r = tirer(&p, C(5, 5));
    VERIFIE(r == DEJA_VISE, "2e tir sur la meme case : %d au lieu de DEJA_VISE (%d)", r, DEJA_VISE);
    r = tirer(&p, C(0, 0));
    VERIFIE(r == TOUCHE, "tir sur A1 : %d au lieu de TOUCHE (%d)", r, TOUCHE);
    VERIFIE(p.flotte[0].touches == 1, "le navire touche doit avoir touches = 1 (il vaut %d)", p.flotte[0].touches);
    r = tirer(&p, C(0, 0));
    VERIFIE(r == DEJA_VISE && p.flotte[0].touches == 1, "retirer sur A1 : DEJA_VISE et le navire ne doit pas etre retouche");
    r = tirer(&p, C(0, 1));
    VERIFIE(r == COULE, "tir sur A2 : %d au lieu de COULE (%d)", r, COULE);
    r = tirer(&p, C(10, 0));
    VERIFIE(r == TIR_INVALIDE, "tir hors grille : %d au lieu de TIR_INVALIDE (%d)", r, TIR_INVALIDE);
    fin();
}

/* =================================================================== */

static void test_partie4(void)
{
    Plateau p;
    int r;

    printf("\n--- PARTIE 4 : assemblage ---\n");

    debut("placer_flotte_fixe");
    plateau_vide(&p);
    r = placer_flotte_fixe(&p);
    VERIFIE(r == 5 && p.nb_navires == 5, "renvoie %d, nb_navires = %d (attendu 5 et 5)", r, p.nb_navires);
    VERIFIE(compter_cases_navire(&p) == 17, "%d cases occupees au lieu de 17", compter_cases_navire(&p));
    VERIFIE(p.navires[0][1] == 0 && p.navires[0][5] == 0, "porte-avions : A2 a A6");
    VERIFIE(p.navires[2][8] == 1 && p.navires[5][8] == 1, "croiseur : C9 a F9");
    VERIFIE(p.navires[4][0] == 2 && p.navires[6][0] == 2, "contre-torpilleur : E1 a G1");
    VERIFIE(p.navires[7][3] == 3 && p.navires[7][5] == 3, "sous-marin : H4 a H6");
    VERIFIE(p.navires[9][8] == 4 && p.navires[9][9] == 4, "torpilleur : J9 a J10");
    VERIFIE(plateau_coherent(&p), "la grille et le tableau flotte ne correspondent pas");
    fin();
}

/* =================================================================== */

static void test_partie5(void)
{
    char s[50];
    Coord c;
    int r;

    printf("\n--- PARTIE 5 : chaines de caracteres ---\n");

    debut("longueur_chaine");
    VERIFIE(longueur_chaine("Bonjour") == 7, "\"Bonjour\" : %d au lieu de 7", longueur_chaine("Bonjour"));
    VERIFIE(longueur_chaine("") == 0, "\"\" : %d au lieu de 0", longueur_chaine(""));
    VERIFIE(longueur_chaine("A b\n") == 4, "\"A b\\n\" : %d au lieu de 4", longueur_chaine("A b\n"));
    fin();

    debut("mettre_en_majuscules");
    strcpy(s, "Amiral Nelson 1805 !");
    mettre_en_majuscules(s);
    VERIFIE(strcmp(s, "AMIRAL NELSON 1805 !") == 0, "obtenu \"%s\" au lieu de \"AMIRAL NELSON 1805 !\"", s);
    strcpy(s, "");
    mettre_en_majuscules(s);
    VERIFIE(strcmp(s, "") == 0, "une chaine vide doit rester vide");
    fin();

    debut("retirer_retour_ligne");
    strcpy(s, "Nelson\n");
    retirer_retour_ligne(s);
    VERIFIE(strcmp(s, "Nelson") == 0, "\"Nelson\\n\" donne \"%s\" au lieu de \"Nelson\"", s);
    strcpy(s, "Surcouf");
    retirer_retour_ligne(s);
    VERIFIE(strcmp(s, "Surcouf") == 0, "\"Surcouf\" (sans \\n) donne \"%s\" : il ne faut rien changer", s);
    strcpy(s, "\n");
    retirer_retour_ligne(s);
    VERIFIE(strcmp(s, "") == 0, "\"\\n\" doit devenir \"\"");
    strcpy(s, "Jean Bart\r\n");
    retirer_retour_ligne(s);
    VERIFIE(strcmp(s, "Jean Bart") == 0, "\"Jean Bart\\r\\n\" donne \"%s\" au lieu de \"Jean Bart\"", s);
    fin();

    debut("nom_navire");
    nom_navire(PORTE_AVIONS, s);
    VERIFIE(strcmp(s, "porte-avions") == 0, "PORTE_AVIONS : \"%s\" au lieu de \"porte-avions\"", s);
    nom_navire(CONTRE_TORPILLEUR, s);
    VERIFIE(strcmp(s, "contre-torpilleur") == 0, "CONTRE_TORPILLEUR : \"%s\" au lieu de \"contre-torpilleur\"", s);
    nom_navire(SOUS_MARIN, s);
    VERIFIE(strcmp(s, "sous-marin") == 0, "SOUS_MARIN : \"%s\" au lieu de \"sous-marin\"", s);
    nom_navire(TORPILLEUR, s);
    VERIFIE(strcmp(s, "torpilleur") == 0, "TORPILLEUR : \"%s\" au lieu de \"torpilleur\"", s);
    nom_navire(CROISEUR, s);
    VERIFIE(strcmp(s, "croiseur") == 0, "CROISEUR : \"%s\" au lieu de \"croiseur\"", s);
    nom_navire(99, s);
    VERIFIE(strcmp(s, "navire inconnu") == 0, "type 99 : \"%s\" au lieu de \"navire inconnu\"", s);
    fin();

    debut("analyser_coord");
    c = C(-5, -5); r = analyser_coord("A1", &c);
    VERIFIE(r == 1 && c.ligne == 0 && c.colonne == 0, "\"A1\" : renvoie %d, {%d, %d} (attendu 1, {0, 0})", r, c.ligne, c.colonne);
    c = C(-5, -5); r = analyser_coord("j10", &c);
    VERIFIE(r == 1 && c.ligne == 9 && c.colonne == 9, "\"j10\" : renvoie %d, {%d, %d} (attendu 1, {9, 9})", r, c.ligne, c.colonne);
    c = C(-5, -5); r = analyser_coord("C 5", &c);
    VERIFIE(r == 1 && c.ligne == 2 && c.colonne == 4, "\"C 5\" : renvoie %d, {%d, %d} (attendu 1, {2, 4})", r, c.ligne, c.colonne);
    c = C(-5, -5); r = analyser_coord("  b7\n", &c);
    VERIFIE(r == 1 && c.ligne == 1 && c.colonne == 6, "\"  b7\\n\" : renvoie %d, {%d, %d} (attendu 1, {1, 6})", r, c.ligne, c.colonne);
    c = C(-5, -5);
    VERIFIE(analyser_coord("K3", &c) == 0,  "\"K3\" : la ligne K n'existe pas");
    VERIFIE(analyser_coord("A0", &c) == 0,  "\"A0\" : la colonne 0 n'existe pas");
    VERIFIE(analyser_coord("A11", &c) == 0, "\"A11\" : la colonne 11 n'existe pas");
    VERIFIE(analyser_coord("7B", &c) == 0,  "\"7B\" : la lettre doit etre en premier");
    VERIFIE(analyser_coord("B", &c) == 0,   "\"B\" : il manque le numero");
    VERIFIE(analyser_coord("", &c) == 0,    "\"\" : chaine vide");
    VERIFIE(analyser_coord("B7x", &c) == 0, "\"B7x\" : caractere en trop");
    VERIFIE(c.ligne == -5 && c.colonne == -5, "une saisie invalide ne doit pas modifier *c");
    fin();
}

/* =================================================================== */

static void test_partie6(void)
{
    Plateau p, q;
    Navire n;
    Coord c;
    int i, r, l, col, l0 = -1, c0 = -1, hors = 0, vu_min = 0, vu_max = 0, h = 0, v = 0, mauvais = 0, differents = 0;

    printf("\n--- PARTIE 6 : aleatoire ---\n");

    srand(2026);

    debut("entier_aleatoire");
    for (i = 0; i < 3000; i++) {
        r = entier_aleatoire(3, 8);
        if (r < 3 || r > 8) hors++;
        if (r == 3) vu_min = 1;
        if (r == 8) vu_max = 1;
    }
    VERIFIE(hors == 0, "entier_aleatoire(3, 8) : %d valeur(s) hors de [3, 8]", hors);
    VERIFIE(vu_min && vu_max, "entier_aleatoire(3, 8) ne renvoie jamais 3 ou jamais 8");
    VERIFIE(entier_aleatoire(4, 4) == 4, "entier_aleatoire(4, 4) doit renvoyer 4");
    fin();

    debut("navire_aleatoire");
    plateau_vide(&p);
    for (i = 0; i < 2000; i++) {
        n = navire_aleatoire(PORTE_AVIONS);
        if (n.horizontal) h++; else v++;
        if (n.type != PORTE_AVIONS || n.taille != 5 || n.touches != 0) mauvais++;
        else if (!placement_possible(&p, n)) mauvais++;
    }
    VERIFIE(mauvais == 0, "%d navire(s) sur 2000 mal construits ou sortant de la grille", mauvais);
    VERIFIE(h > 0 && v > 0, "on n'obtient jamais de navire %s", h == 0 ? "horizontal" : "vertical");
    fin();

    debut("placer_flotte_aleatoire");
    srand(1);
    plateau_vide(&p);
    placer_flotte_aleatoire(&p);
    VERIFIE(p.nb_navires == 5, "nb_navires = %d au lieu de 5", p.nb_navires);
    VERIFIE(compter_cases_navire(&p) == 17, "%d cases occupees au lieu de 17", compter_cases_navire(&p));
    VERIFIE(plateau_coherent(&p), "la grille et le tableau flotte ne correspondent pas");
    for (i = 2; i < 6; i++) {
        srand(i);
        plateau_vide(&q);
        placer_flotte_aleatoire(&q);
        for (l = 0; l < TAILLE; l++)
            for (col = 0; col < TAILLE; col++)
                if (p.navires[l][col] != q.navires[l][col]) differents = 1;
    }
    VERIFIE(differents, "la flotte est toujours placee au meme endroit");
    fin();

    debut("tir_ordinateur");
    plateau_vide(&p);
    for (l = 0; l < TAILLE; l++)
        for (col = 0; col < TAILLE; col++)
            p.tirs[l][col] = (l + col) % 2;      /* une case sur deux deja visee */
    mauvais = 0;
    differents = 0;
    for (i = 0; i < 500; i++) {
        c = tir_ordinateur(&p);
        if (!(c.ligne >= 0 && c.ligne < TAILLE && c.colonne >= 0 && c.colonne < TAILLE)
            || p.tirs[c.ligne][c.colonne]) mauvais++;
        if (i == 0) { l0 = c.ligne; c0 = c.colonne; }
        else if (c.ligne != l0 || c.colonne != c0) differents = 1;
    }
    VERIFIE(mauvais == 0, "%d tir(s) sur 500 hors grille ou sur une case deja visee", mauvais);
    VERIFIE(differents, "l'ordinateur vise toujours la meme case : le tir doit etre aleatoire");
    for (l = 0; l < TAILLE; l++)
        for (col = 0; col < TAILLE; col++)
            p.tirs[l][col] = 1;
    p.tirs[6][3] = 0;
    c = tir_ordinateur(&p);
    VERIFIE(c.ligne == 6 && c.colonne == 3, "une seule case libre (G4) : obtenu {%d, %d}", c.ligne, c.colonne);
    fin();
}

/* =================================================================== */

int main(void)
{
    printf("==================================================\n");
    printf("      TESTS AUTOMATIQUES - Touche-Coule\n");
    printf("==================================================\n");

    test_partie1();
    test_partie2();
    test_partie3();
    test_partie4();
    test_partie5();
    test_partie6();

    printf("\n==================================================\n");
    printf("  Fonctions validees : %d / %d\n", fonctions_ok, fonctions_total);
    printf("  Verifications      : %d / %d\n", total_ok, total_tests);
    if (fonctions_ok == fonctions_total) {
        printf("  Bravo, tout est valide ! A l'abordage !\n");
    }
    printf("==================================================\n");

    return (fonctions_ok == fonctions_total) ? 0 : 1;
}
