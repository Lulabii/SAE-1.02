
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define TAILLE_MAX_TEXTE 2000000
#define TAILLE_MAX_MOTIF 10
#define DEBUT_ALPHABET 32
#define FIN_ALPHABET 125
#define TAILLE_ALPHABET FIN_ALPHABET - DEBUT_ALPHABET + 1

typedef char motif[TAILLE_MAX_MOTIF];
typedef int table[TAILLE_MAX_MOTIF][TAILLE_ALPHABET];
typedef char t_texte[TAILLE_MAX_TEXTE];

void construire_table(motif m, int tailleMotif, table t, int * nbIter);
int boyerMoore(motif m, int tailleMotif, t_texte t, int tailleTexte, int * nbIter);
int chargerTexte(char nomFichier[], t_texte texte);

int main(){
    char nomFichier[50] = "Le rouge et le noir.txt";
    t_texte texte;
    motif m = "Julien";
    int longueur;
    int nbIterations = 0;
    int nbOccurrences = 0;

    longueur = chargerTexte(nomFichier, texte);
    time_t debut = time(NULL);
    clock_t begin = clock();
    nbOccurrences = boyerMoore(m, 6, texte, longueur, &nbIterations);
    time_t fin = time(NULL);
    clock_t end = clock();
    double tmpsCPU = ((end-begin)*1.0) / CLOCKS_PER_SEC;

    // affichage des résultats
    printf("------------------------------------------------\n");
    printf("Recherche de '%s'\n",m);
    printf("Nombres d'occurrences trouvées = %d\n", nbOccurrences);
    printf("Nombre d'itérations trouvée : %d\n", nbIterations);
    printf("duree = %.0f sec.\n", difftime(fin,debut)); 
    printf("Temps CPU = %.3f millième de secondes\n", tmpsCPU*1000);
    printf("------------------------------------------------\n");

    return EXIT_SUCCESS;
}

void construire_table(motif m, int tailleMotif, table t, int * nbIter){
    for (int j = 0 ; j < tailleMotif ; j++){
        for (int k = DEBUT_ALPHABET ; k <= FIN_ALPHABET ; k++){
            t[j][k] = -1;
            (*nbIter)++;

        }
        for (int k = 0 ; k < j ; k++){
            t[j][(int)m[k]] = k;
            (*nbIter)++;
        }
    }
}

int boyerMoore(motif m, int tailleMotif, t_texte t, int tailleTexte, int * nbIter){
    table T;
    construire_table(m, tailleMotif, T, nbIter);

    int cpt = 0;
    int i = 0;
    int k;
    while (i<=tailleTexte-tailleMotif) {   
        k = 0;
        for (int j=tailleMotif-1 ; j>=0 ; j--){
            (*nbIter)++;
            if (t[i+j] != m[j]){
                k = j - T[j][(int)t[i+j]];
                break;
            }
        }
        if (k==0){
            cpt++;
            k=1;
        }
        i = i + k;
    }
    return cpt;
}

int chargerTexte(char nomFichier[], t_texte texte){
    FILE * f;
    char zone;
    int taille = 0;

    f = fopen(nomFichier, "r");
    fread(&zone, sizeof(char), 1, f);
    while (! feof(f)){
        fread(&zone, sizeof(char), 1, f);
        texte[taille] = zone;
        taille++;
    }
    fclose(f);
    return taille;
}