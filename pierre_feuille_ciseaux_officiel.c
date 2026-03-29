#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Utilisation d'enum pour regrouper les constantes liées */
typedef enum {
    PIERRE = 1,
    FEUILLE = 2,
    CISEAUX = 3
} Coup;

#define NBESSAIS 3
#define POINTSGAGNANTS 3

/* Tableau global pour l'affichage facile (index 0 vide pour aligner 1=Pierre) */
const char *NOMS_COUPS[] = {"", "PIERRE", "FEUILLE", "CISEAUX"};

/**
 * Vide le buffer d'entrée (stdin) pour éviter les boucles infinies
 * si l'utilisateur tape du texte au lieu d'un nombre.
 */
void vide_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Affiche le nom de l'objet correspondant
 */
void affichage_objet(int obj) {
    if (obj >= PIERRE && obj <= CISEAUX) {
        printf("%s", NOMS_COUPS[obj]);
    } else {
        printf("INCONNU");
    }
}

/**
 * L'ordinateur choisit aléatoirement entre 1 et 3
 */
int choix_ordinateur(void) {
    return (rand() % 3) + 1;
}

/**
 * Gère la saisie du joueur avec vérification et tentatives limitées
 */
int choix_joueur(void) {
    int x = 0;
    int essais = 0;
    int retour_scanf;

    while (essais < NBESSAIS) {
        printf("Que choisis-tu ? (1=Pierre, 2=Feuille, 3=Ciseaux) : ");
        retour_scanf = scanf("%d", &x);

        /* Si la saisie est un nombre valide entre 1 et 3 */
        if (retour_scanf == 1 && x >= PIERRE && x <= CISEAUX) {
            vide_buffer(); /* Nettoyage propre après saisie réussie */
            return x;
        }

        /* En cas d'erreur */
        printf(">> T'es pas doué, valeur incorrecte.\n");
        vide_buffer(); /* Important : on vide le buffer pour ne pas boucler */
        essais++;
    }

    /* Si trop d'échecs, on choisit au hasard pour le joueur */
    printf(">> Trop d'erreurs ! Choix aléatoire pour toi.\n");
    return choix_ordinateur();
}

/**
 * Calcule le score et affiche le résultat du tour
 */
void score(int player, int ia, int *sc_player, int *sc_ia) {
    printf("   -> Vous : ");
    affichage_objet(player);
    printf(" vs Ordi : ");
    affichage_objet(ia);
    printf("\n");

    if (player == ia) {
        printf("   => Egalité !\n");
        return;
    }

    /* Logique de victoire : (Pierre bat Ciseaux) ou (Feuille bat Pierre) ou (Ciseaux bat Feuille) */
    if ((player == PIERRE && ia == CISEAUX) ||
        (player == FEUILLE && ia == PIERRE) ||
        (player == CISEAUX && ia == FEUILLE)) {
        
        *sc_player += 1;
        printf("   => Bien joué ! Point pour toi.\n");
    } else {
        *sc_ia += 1;
        printf("   => Raté haha :-) Point pour l'ordi.\n");
    }
}

/**
 * Boucle principale du jeu
 */
void jeu() {
    int sc_player = 0;
    int sc_ia = 0;
    int coup_ia, coup_player;

    printf("=== DEBUT DU JEU ===\n");
    printf("Premier à %d points gagne.\n\n", POINTSGAGNANTS);

    while (sc_player < POINTSGAGNANTS && sc_ia < POINTSGAGNANTS) {
        printf("--------------------------------\n");
        
        /* 1. Le joueur choisit */
        coup_player = choix_joueur();
        
        /* 2. L'ordinateur choisit */
        coup_ia = choix_ordinateur();
        
        /* 3. On calcule et affiche le résultat */
        score(coup_player, coup_ia, &sc_player, &sc_ia);
        
        /* 4. Affichage du score global */
        printf("\nOrdi: %d | Vous: %d\n", sc_ia, sc_player);
    }

    printf("================================\n");
    if (sc_player >= POINTSGAGNANTS)
        printf("LESSSGOOO CHAMPION !!! Victoire !\n");
    else
        printf("Apprends à jouer et reviens... Défaite.\n");
}

int main() {
    /* Initialisation du générateur aléatoire une seule fois au début */
    srand(time(NULL));

    jeu();

    return 0;
}
