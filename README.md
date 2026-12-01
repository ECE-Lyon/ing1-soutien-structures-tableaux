# ⚓ Touché-Coulé

**ING1 — Soutien Langage C — Projet de révision n°2 : structures, tableaux, chaînes, aléatoire**

Vous allez coder, fonction par fonction, une **bataille navale** en mode console :
- un mode **solo** : couler une flotte cachée en 70 tirs maximum ;
- un mode **duel** : vous contre l'ordinateur, chacun tire à tour de rôle.

Comme dans le projet 1 ([*Le Donjon des Pointeurs*](https://github.com/ECE-Lyon/ing1-soutien-fonctions)), le programme principal `main.c` est **fourni**, et c'est à vous d'écrire les fonctions qu'il utilise, dans `fonctions.c`.

> **Notions révisées :**
> - Parties 1 à 4 : **structures**, **tableaux automatiques** (1D et 2D), et tout ce qui a été vu avant (boucles, `switch`, pointeurs…).
> - Partie 5 : **chaînes de caractères** — *à faire quand vous les aurez vues en cours.*
> - Partie 6 : **aléatoire** (`rand`, `srand`) — *à faire quand vous l'aurez vu en cours.*
>
> Le jeu est **jouable dès la fin de la partie 4**. Les parties 5 et 6 l'améliorent : vrai nom du joueur, saisie robuste, flotte placée au hasard, ordinateur qui tire au hasard.

---

## Sommaire

1. [Organisation du projet](#1-organisation-du-projet)
2. [Compiler et lancer](#2-compiler-et-lancer)
3. [Les structures du jeu](#3-les-structures-du-jeu)
4. [Partie 1 — Structures](#partie-1--structures)
5. [Partie 2 — Tableaux 1D : la flotte](#partie-2--tableaux-à-une-dimension--la-flotte)
6. [Partie 3 — Tableaux 2D : la grille](#partie-3--tableaux-à-deux-dimensions--la-grille)
7. [Partie 4 — Assemblage : premier jeu jouable](#partie-4--assemblage--premier-jeu-jouable)
8. [Partie 5 — Chaînes de caractères](#partie-5--chaînes-de-caractères)
9. [Partie 6 — Aléatoire](#partie-6--aléatoire)
10. [Questions de compréhension](#questions-de-compréhension)
11. [Bonus](#bonus)

---

## 1. Organisation du projet

```
ing1-soutien-structures-tableaux/
├── README.md          ← ce sujet
├── CMakeLists.txt     ← configuration pour CLion
├── src/
│   ├── bataille.h     ← constantes, structures, prototypes   (NE PAS MODIFIER)
│   ├── main.c         ← menus, mode solo, mode duel          (NE PAS MODIFIER)
│   └── fonctions.c    ← VOS FONCTIONS                        (À COMPLÉTER)
└── tests/
    └── tests.c        ← tests automatiques                   (NE PAS MODIFIER)
```

Deux programmes : **`bataille`** (le jeu) et **`tests`** (vérifie vos fonctions).

## 2. Compiler et lancer

**CLion :** `File > Open…` → choisissez le dossier du projet, puis choisissez la configuration `tests` ou `bataille` et cliquez sur ▶.

**Ligne de commande :** depuis le dossier du projet :

```bash
gcc -Wall -std=c99 tests/tests.c src/fonctions.c -o tests
./tests

gcc -Wall -std=c99 src/main.c src/fonctions.c -o bataille
./bataille
```

**Méthode :** pour chaque fonction, lisez la consigne ci-dessous, remplacez le bloc `/* TODO */` (et le `return` provisoire), relancez `tests`. Objectif : passer de `0 / 25` à `16 / 25` à la fin de la partie 4, puis `25 / 25` après les parties 5 et 6.

> Au début, beaucoup de `[KO]` : c'est normal. Les tests des parties 5 et 6 restent `[KO]` tant que vous ne les avez pas commencées.

---

## 3. Les structures du jeu

Elles sont déclarées dans `bataille.h`. Prenez le temps de les comprendre **avant** de commencer.

```c
typedef struct {
    int ligne;        /* 0..9  (affichée A..J)   */
    int colonne;      /* 0..9  (affichée 1..10)  */
} Coord;

typedef struct {
    int   type;       /* PORTE_AVIONS, CROISEUR, ...            */
    int   taille;     /* nombre de cases                        */
    Coord debut;      /* case la plus en haut / la plus à gauche */
    int   horizontal; /* 1 = vers la droite, 0 = vers le bas    */
    int   touches;    /* nombre de cases déjà touchées          */
} Navire;

typedef struct {
    int    navires[TAILLE][TAILLE];  /* EAU (-1), ou indice du navire dans flotte[] */
    int    tirs[TAILLE][TAILLE];     /* 0 = jamais visée, 1 = déjà visée            */
    Navire flotte[NB_NAVIRES];       /* les navires posés                           */
    int    nb_navires;               /* combien sont réellement posés               */
} Plateau;
```

Remarquez qu'une structure peut **contenir** une autre structure (`Coord debut` dans `Navire`) et des **tableaux** (y compris un tableau de structures : `flotte`).

### Comment la grille connaît-elle les navires ?

La grille `navires` ne contient pas juste « navire / pas navire » : chaque case contient **l'indice du navire** dans le tableau `flotte`. Exemple avec un croiseur rangé dans `flotte[1]`, posé horizontalement en B3 :

```
            colonne:  0   1   2   3   4   5   6  ...
navires[0][...]  A    -1  -1  -1  -1  -1  -1  -1
navires[1][...]  B    -1  -1   1   1   1   1  -1     ← le croiseur (indice 1) occupe B3..B6
navires[2][...]  C    -1  -1  -1  -1  -1  -1  -1
```

Ainsi, quand on tire en B4, on lit `navires[1][3]` → `1` → on sait que c'est `flotte[1]` qui est touché.

### Les deux accès à connaître

| On a… | Pour lire un champ | Exemple |
|---|---|---|
| une structure `n` | `n.champ` | `n.taille`, `n.debut.ligne` |
| un pointeur `p` sur une structure | `p->champ` (= `(*p).champ`) | `p->nb_navires`, `p->navires[l][c]` |

---

## Partie 1 — Structures

### 1.1 `Coord creer_coord(int ligne, int colonne)`

Crée une `Coord`, remplit ses deux champs et la **renvoie**. Une fonction peut renvoyer une structure entière !

### 1.2 `int coord_valide(Coord c)`

Renvoie `1` si `c` est dans la grille (ligne **et** colonne entre `0` et `TAILLE - 1`), `0` sinon.

### 1.3 `int taille_navire(int type)`

Avec un `switch` : porte-avions **5**, croiseur **4**, contre-torpilleur **3**, sous-marin **3**, torpilleur **2**, autre **0**.

### 1.4 `Navire creer_navire(int type, Coord debut, int horizontal)`

Crée un navire : le type, la taille (en appelant `taille_navire`), la case de début, l'orientation, et **0** touche.

### 1.5 `Coord case_du_navire(Navire n, int i)`

Renvoie la `i`-ème case du navire (`i = 0` : la case de début).
- horizontal : `(ligne, colonne + i)` ;
- vertical : `(ligne + i, colonne)`.

Exemple : croiseur horizontal en `{2, 3}` → case 3 = `{2, 6}`. Vertical → case 2 = `{4, 3}`.

Cette fonction vous servira **partout** : pour parcourir les cases d'un navire, on écrit simplement
```c
for (i = 0; i < n.taille; i++) {
    Coord c = case_du_navire(n, i);
    ...
}
```

### 1.6 `int navire_coule(Navire n)`

Renvoie `1` si `touches` a atteint `taille`.

### 1.7 `void toucher_navire(Navire *n)`

Ajoute une touche au navire (sans dépasser sa taille).

⚠️ **Rappel du projet 1 :** une structure passée **par valeur** est **copiée**. Si la fonction était `void toucher_navire(Navire n)`, elle modifierait une copie, et le vrai navire ne serait jamais touché ! D'où le pointeur, et la notation `n->touches`.

---

## Partie 2 — Tableaux à une dimension : la flotte

Toutes ces fonctions reçoivent un **tableau de structures** `Navire flotte[]` et le nombre `nb` de navires à examiner.

> 💡 **Un tableau n'est jamais copié** quand on le passe à une fonction : la fonction reçoit l'adresse de son premier élément. C'est pour ça qu'on doit aussi lui donner sa taille (`nb`) : elle ne peut pas la deviner.

### 2.1 `int compter_coules(Navire flotte[], int nb)`

Nombre de navires coulés. (Utilisez `navire_coule(flotte[i])`.)

### 2.2 `int flotte_coulee(Navire flotte[], int nb)`

`1` si tous les navires sont coulés. *Astuce : une ligne suffit, en réutilisant 2.1.*

### 2.3 `int cases_restantes(Navire flotte[], int nb)`

Nombre total de cases de navire pas encore touchées : somme des `taille - touches`.

### 2.4 `int plus_grand_navire_restant(Navire flotte[], int nb)`

Taille du plus grand navire **non coulé**, ou `0` s'ils sont tous coulés. (Recherche de maximum, avec une condition en plus.)
*Le mode solo l'affiche comme indice au joueur.*

---

## Partie 3 — Tableaux à deux dimensions : la grille

### 3.1 `void initialiser_plateau(Plateau *p)`

Deux boucles imbriquées : toutes les cases de `p->navires` valent `EAU`, toutes celles de `p->tirs` valent `0`. Et `p->nb_navires = 0`.

> Pourquoi faut-il initialiser ? Une variable locale (et donc un `Plateau` déclaré dans `main`) contient **n'importe quoi** tant qu'on n'y a rien écrit.

### 3.2 `int placement_possible(Plateau *p, Navire n)`

Renvoie `1` si **toutes** les cases du navire sont dans la grille (`coord_valide`) **et** contiennent `EAU`. Dès qu'une case pose problème, on peut renvoyer `0`.

### 3.3 `int ajouter_navire(Plateau *p, Navire n)`

Si la flotte n'est pas pleine (`p->nb_navires < NB_NAVIRES`) et si le placement est possible :
1. chaque case du navire, dans `p->navires`, reçoit l'indice `p->nb_navires` ;
2. le navire est rangé dans `p->flotte[p->nb_navires]` (on peut affecter une structure entière avec `=`) ;
3. `p->nb_navires` augmente de 1 ;
4. on renvoie `1`.

Sinon, on ne modifie **rien** et on renvoie `0`.

### 3.4 `int tirer(Plateau *p, Coord c)`

| Situation | On renvoie |
|---|---|
| `c` hors de la grille | `TIR_INVALIDE` |
| case déjà visée | `DEJA_VISE` |
| eau | `RATE` |
| navire touché, pas encore coulé | `TOUCHE` |
| navire touché **et** coulé | `COULE` |

Dans les trois derniers cas, la case doit être marquée dans `p->tirs`. Si un navire est touché, on lui ajoute une touche avec `toucher_navire`.

⚠️ `toucher_navire` attend l'**adresse** d'un navire. Le navire touché est **dans le tableau** `p->flotte`, à l'indice lu dans la grille : il faut donc écrire `toucher_navire(&p->flotte[indice])`. Un `Navire copie = p->flotte[indice]; toucher_navire(&copie);` ne toucherait qu'une copie !

### 3.5 `void afficher_grille(Plateau *p, int montrer_navires)`

Format attendu (chaque case sur 3 caractères) :

```
     1  2  3  4  5  6  7  8  9 10
  A  .  .  o  .  .  .  .  .  .  .
  B  .  X  X  .  .  .  o  .  .  .
  C  .  .  .  .  .  .  .  .  #  .
```

| Case | Symbole |
|---|---|
| visée, de l'eau | `o` |
| visée, un navire | `X` |
| pas visée, un navire, et `montrer_navires` vaut 1 | `#` |
| sinon | `.` |

💡 La lettre de la ligne `l` s'obtient avec `'A' + l` (un `char` est un nombre !). Pour l'alignement : `printf("%3d", c + 1)` pour l'en-tête, `printf("  %c", symbole)` pour une case.
*Pas de test automatique : vérifiez en jouant (mode duel : votre flotte est affichée avec des `#`).*

### 3.6 `int saisir_coord(Coord *c)` — version 1 (avec `scanf`)

Demande une case au joueur sous la forme **lettre espace numéro** (`B 7`) :

```c
printf("Votre tir (ex : B 7) : ");
lus = scanf(" %c%d", &lettre, &numero);
```

- si `lus` vaut `EOF` (plus rien à lire), renvoyer `0` ;
- accepter les minuscules : `'b' - 'a' + 'A'` donne `'B'` ;
- convertir : ligne = `lettre - 'A'`, colonne = `numero - 1` ;
- recommencer tant que `lus != 2` ou que la case n'est pas valide (pensez à vider le tampon comme dans le projet 1) ;
- remplir `*c` et renvoyer `1`.

*Pas de test automatique.* Vous améliorerez cette fonction en partie 5.

---

## Partie 4 — Assemblage : premier jeu jouable

### 4.1 `int placer_flotte_fixe(Plateau *p)`

Pose la flotte suivante sur le plateau (supposé vide) et renvoie le nombre de navires posés (`5`) :

| Indice | Navire | Début | Orientation | Cases |
|---|---|---|---|---|
| 0 | porte-avions | A2 `{0, 1}` | horizontal | A2 → A6 |
| 1 | croiseur | C9 `{2, 8}` | vertical | C9 → F9 |
| 2 | contre-torpilleur | E1 `{4, 0}` | vertical | E1 → G1 |
| 3 | sous-marin | H4 `{7, 3}` | horizontal | H4 → H6 |
| 4 | torpilleur | J9 `{9, 8}` | horizontal | J9 → J10 |

**Contrainte : pas cinq appels copiés-collés !** Décrivez la flotte avec des **tableaux initialisés** à la déclaration, puis faites **une boucle** :

```c
int types[NB_NAVIRES]  = { PORTE_AVIONS, CROISEUR, CONTRE_TORPILLEUR, SOUS_MARIN, TORPILLEUR };
int lignes[NB_NAVIRES] = { 0, 2, 4, 7, 9 };
/* ... colonnes, horizontaux ... */
```

### 4.2 `int tour_joueur(Plateau *adversaire)`

Un tour du joueur :

```
répéter :
    si saisir_coord(&c) renvoie 0 : renvoyer TIR_INVALIDE   (plus de saisie)
    resultat = tirer(adversaire, c)
    si resultat vaut DEJA_VISE : afficher "Case deja visee, recommencez."
tant que resultat vaut DEJA_VISE ou TIR_INVALIDE

selon resultat (switch) :
    RATE   : afficher ">>> Plouf ! Dans l'eau."
    TOUCHE : afficher ">>> TOUCHE !"
    COULE  : afficher ">>> TOUCHE-COULE ! Vous avez coule le <nom> !"
renvoyer resultat
```

Pour le nom du navire coulé, utilisez `nom_navire` (partie 5) — elle existe déjà sous une forme provisoire qui écrit `"navire"` :

```c
char nom[TAILLE_NOM];
int indice = adversaire->navires[c.ligne][c.colonne];
nom_navire(adversaire->flotte[indice].type, nom);
printf(">>> TOUCHE-COULE ! Vous avez coule le %s !\n", nom);
```

*(C'est votre première rencontre avec une chaîne de caractères : un tableau de `char`. Vous la comprendrez en détail en partie 5.)*

### 🎮 Jouez !

À ce stade, `tests` doit afficher **16 / 25** et le jeu est jouable dans les deux modes. Pour l'instant :
- la flotte ennemie est **toujours la même** (la flotte fixe : vous connaissez déjà les réponses 😉) ;
- en duel, l'ordinateur tire bêtement case après case ;
- vous vous appelez « Amiral ».

Les parties 5 et 6 vont arranger tout ça.

---

## Partie 5 — Chaînes de caractères

> *À faire quand vous aurez vu les chaînes en cours.*

### Rappels

En C, une chaîne est un **tableau de `char`** terminé par le caractère nul `'\0'` :

```c
char nom[TAILLE_NOM] = "Nelson";
/* nom : 'N' 'e' 'l' 's' 'o' 'n' '\0' ? ? ? ... */
```

- On parcourt une chaîne avec une boucle qui s'arrête sur `'\0'` (et pas avec la taille du tableau).
- `fgets(tab, taille, stdin)` lit une ligne entière au clavier (espaces compris) **et garde le `'\n'` final**.
- `strcpy(dest, "texte")` copie une chaîne ; `strcmp(a, b)` compare deux chaînes (`0` si égales). On n'écrit **jamais** `dest = "texte"` ni `a == b` pour des chaînes.

### 5.1 `int longueur_chaine(char s[])`

Renvoie le nombre de caractères avant `'\0'`. **Sans `strlen`.**

### 5.2 `void mettre_en_majuscules(char s[])`

Transforme les minuscules `'a'..'z'` en majuscules, sans toucher aux autres caractères. **Sans `toupper`.** (`'a' - 'A'` vaut 32…)
*Le jeu affiche votre nom en majuscules quand vous gagnez.*

### 5.3 `void retirer_retour_ligne(char s[])`

Si la chaîne se termine par `'\n'` (ou `'\r'`, que Windows ajoute parfois), remplacez-le par `'\0'`. S'il y en a plusieurs à la fin, retirez-les tous. Utilisez `longueur_chaine`.

| Avant | Après |
|---|---|
| `"Nelson\n"` | `"Nelson"` |
| `"Surcouf"` | `"Surcouf"` |
| `"Jean Bart\r\n"` | `"Jean Bart"` |

### 5.4 `void nom_navire(int type, char nom[])`

Avec un `switch` et `strcpy`, copie dans `nom` : `"porte-avions"`, `"croiseur"`, `"contre-torpilleur"`, `"sous-marin"`, `"torpilleur"`, ou `"navire inconnu"`.

> Pourquoi la fonction ne peut-elle pas simplement *renvoyer* un tableau de `char` déclaré à l'intérieur ? (→ question 8)

### 5.5 `int analyser_coord(char texte[], Coord *c)`

Analyse un texte tapé par le joueur et remplit `*c`. Renvoie `1` si le texte est valide, `0` sinon (**sans modifier `*c`**). Règles, dans l'ordre :

1. sauter les espaces du début ;
2. une **lettre** de A à J (majuscule ou minuscule) → la ligne ;
3. sauter les espaces éventuels ;
4. un **nombre** de 1 ou 2 chiffres, entre 1 et 10 → la colonne ;
5. après, seuls des espaces, `'\n'` ou `'\r'` sont tolérés jusqu'au `'\0'`.

| Texte | Résultat |
|---|---|
| `"A1"` | `1`, `{0, 0}` |
| `"j10"` | `1`, `{9, 9}` |
| `"C 5"` | `1`, `{2, 4}` |
| `"  b7\n"` | `1`, `{1, 6}` |
| `"K3"`, `"A0"`, `"A11"`, `"7B"`, `"B"`, `""`, `"B7x"` | `0` |

💡 Utilisez un indice `i` qui avance dans la chaîne. Un chiffre `ch` vaut `ch - '0'`. Pour lire un nombre chiffre par chiffre : `numero = numero * 10 + (texte[i] - '0');`

### 5.6 `void saisir_nom(char nom[], int taille_max)`

Lit le nom avec `fgets`, retire le retour à la ligne. Si `fgets` échoue ou si le nom est vide, le nom devient `"Amiral"`.
*Pas de test automatique : relancez le jeu, il doit maintenant vous demander votre nom.*

### 5.7 Réécrire `saisir_coord` — version 2

La version `scanf` impose le format `B 7` et se comporte mal si on tape n'importe quoi. Réécrivez-la :

```
afficher "Votre tir (ex : B7) : "
tant que fgets lit une ligne :
    si analyser_coord(ligne, c) réussit : renvoyer 1
    afficher "Coordonnee invalide. Votre tir (ex : B7) : "
renvoyer 0          (fgets a échoué : plus rien à lire)
```

Le joueur peut maintenant taper `b7`, `B7`, `B 7`… et toute saisie farfelue est refusée proprement.

---

## Partie 6 — Aléatoire

> *À faire quand vous aurez vu `rand` en cours.*

### Rappels

- `rand()` (de `<stdlib.h>`) renvoie un entier « au hasard » entre `0` et `RAND_MAX` (un grand nombre).
- `rand() % n` donne un entier entre `0` et `n - 1`.
- `srand(graine)` choisit le point de départ de la suite de nombres. Avec la même graine, on obtient **toujours la même suite** : c'est pour ça qu'on utilise en général `srand(time(NULL))` (l'heure actuelle). **`main.c` l'appelle déjà une fois au démarrage** : ne l'appelez pas dans vos fonctions.
- `./bataille 42` force la graine 42 : pratique pour rejouer exactement la même partie.

### 6.1 `int entier_aleatoire(int min, int max)`

Renvoie un entier au hasard entre `min` et `max` **inclus**. Si `min > max`, renvoie `min`.

### 6.2 `Navire navire_aleatoire(int type)`

Tire au hasard l'orientation (`0` ou `1`), puis une case de début **telle que le navire tienne entièrement dans la grille** :

- horizontal : ligne entre `0` et `TAILLE - 1`, colonne entre `0` et `TAILLE - taille` ;
- vertical : l'inverse.

Il peut chevaucher un autre navire : ce n'est pas son rôle de le vérifier.

### 6.3 `void placer_flotte_aleatoire(Plateau *p)`

Pour chaque type de navire (de `PORTE_AVIONS` à `TORPILLEUR`), tirer un navire au hasard **tant que** `ajouter_navire` refuse de le poser.

C'est cette fonction qu'appelle `main.c`. Jusqu'ici, sa version provisoire appelait `placer_flotte_fixe` ; maintenant, chaque partie est différente !

⚠️ Codez 6.1 et 6.2 **avant** : si `navire_aleatoire` renvoie toujours un navire impossible à poser, la boucle ne s'arrête jamais.

### 6.4 `Coord tir_ordinateur(Plateau *p)`

Tire au hasard une case **pas encore visée** de `p` (on suppose qu'il en reste au moins une) : on recommence tant que la case tirée a déjà été visée.

### 🎮 Jouez !

`tests` doit afficher **25 / 25**. La flotte est cachée au hasard, l'ordinateur tire au hasard… Arriverez-vous à gagner le mode solo en moins de 50 tirs ?

---

## Questions de compréhension

1. Pourquoi `toucher_navire` prend-elle un `Navire *` alors que `navire_coule` prend un `Navire` ?
2. Dans `tirer`, pourquoi faut-il écrire `toucher_navire(&p->flotte[indice])` ? Que se passerait-il avec une variable intermédiaire `Navire n = p->flotte[indice];` ?
3. `compter_coules` reçoit un tableau **sans `*`** et pourtant, si elle modifiait `flotte[0].touches`, la modification serait visible dans `main`. Pourquoi ?
4. Pourquoi les fonctions sur la flotte ont-elles besoin du paramètre `nb` ?
5. Pourquoi la grille `navires` stocke-t-elle des **indices** plutôt que simplement `0` / `1` ?
6. Toutes les fonctions de la partie 3 reçoivent un `Plateau *` et pas un `Plateau`. Citez deux raisons (pensez à `ajouter_navire`, et à la taille d'un `Plateau` en mémoire).
7. Quelle est la différence entre `'A'` et `"A"` ? Combien d'octets occupe chacun ?
8. Pourquoi `nom_navire` remplit-elle un tableau fourni par l'appelant au lieu de renvoyer un tableau déclaré dans la fonction ?
9. Pourquoi faut-il retirer le `'\n'` après `fgets` ? Que se passerait-il dans `analyser_coord` si on ne le tolérait pas ?
10. Si on appelait `srand(time(NULL))` au début de `tir_ordinateur`, que remarquerait-on en jouant ? Pourquoi ?
11. Dans `navire_aleatoire`, pourquoi la colonne d'un navire horizontal est-elle tirée entre `0` et `TAILLE - taille`, et pas entre `0` et `TAILLE - 1` ?

---

## Bonus

Pour ceux qui ont fini (gardez une copie de la version qui marche avant de modifier `main.c` ou `bataille.h`) :

- **Ordinateur malin** : quand il touche un navire, il vise ensuite les cases voisines (haut, bas, gauche, droite) au lieu de tirer au hasard.
- **Navires non collés** : interdisez dans `placement_possible` qu'un navire touche un autre navire, même en diagonale.
- **Placement manuel** : en duel, laissez le joueur placer ses navires lui-même (case de début + orientation), avec affichage de la grille après chaque navire.
- **Statistiques** : stockez les résultats de plusieurs parties dans un tableau, puis affichez le meilleur score, la moyenne, la précision…
- **Couleurs** : `printf("\033[34m")` (bleu), `"\033[31m"` (rouge), `"\033[0m"` (normal) pour colorer l'eau et les navires touchés.
- **Deux joueurs** : un mode où deux humains s'affrontent sur le même ordinateur (pensez à « effacer » l'écran entre les tours en affichant 50 lignes vides).

---

### Récapitulatif des fonctions

| # | Fonction | Notions | Test auto |
|---|---|---|---|
| 1.1 | `creer_coord` | renvoyer une structure | ✅ |
| 1.2 | `coord_valide` | structure en paramètre | ✅ |
| 1.3 | `taille_navire` | `switch` | ✅ |
| 1.4 | `creer_navire` | structure imbriquée | ✅ |
| 1.5 | `case_du_navire` | structure, ternaire | ✅ |
| 1.6 | `navire_coule` | structure | ✅ |
| 1.7 | `toucher_navire` | pointeur sur structure, `->` | ✅ |
| 2.1 | `compter_coules` | tableau de structures | ✅ |
| 2.2 | `flotte_coulee` | réutilisation | ✅ |
| 2.3 | `cases_restantes` | somme sur un tableau | ✅ |
| 2.4 | `plus_grand_navire_restant` | maximum conditionnel | ✅ |
| 3.1 | `initialiser_plateau` | tableau 2D, boucles imbriquées | ✅ |
| 3.2 | `placement_possible` | tableau 2D | ✅ |
| 3.3 | `ajouter_navire` | tableau 2D + tableau de structures | ✅ |
| 3.4 | `tirer` | `&tab[i]` | ✅ |
| 3.5 | `afficher_grille` | tableau 2D, `char` | 🎮 |
| 3.6 | `saisir_coord` (v1) | `scanf`, `char` | 🎮 |
| 4.1 | `placer_flotte_fixe` | tableaux initialisés | ✅ |
| 4.2 | `tour_joueur` | tout ! | 🎮 |
| 5.1 | `longueur_chaine` | chaînes, `'\0'` | ✅ |
| 5.2 | `mettre_en_majuscules` | chaînes, `char` | ✅ |
| 5.3 | `retirer_retour_ligne` | chaînes | ✅ |
| 5.4 | `nom_navire` | `strcpy` | ✅ |
| 5.5 | `analyser_coord` | analyse de chaîne | ✅ |
| 5.6 | `saisir_nom` | `fgets` | 🎮 |
| 5.7 | `saisir_coord` (v2) | `fgets` + analyse | 🎮 |
| 6.1 | `entier_aleatoire` | `rand` | ✅ |
| 6.2 | `navire_aleatoire` | `rand`, bornes | ✅ |
| 6.3 | `placer_flotte_aleatoire` | boucle + hasard | ✅ |
| 6.4 | `tir_ordinateur` | boucle + hasard | ✅ |

✅ = vérifié par `tests` 🎮 = à vérifier en jouant

Bon vent, Amiral ! ⚓
