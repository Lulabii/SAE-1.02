#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>


#define MAX_TEXTE 2000000
#define MAX_MOTIF 50


typedef char t_texte[MAX_TEXTE];
typedef char t_motif[MAX_MOTIF];


int recherche(t_texte, t_motif, int, int *);
void chargerTexte(char[], t_texte);

int main(){
    t_texte leTexte;
    t_motif leMotif = "Julien";
    char nomFichier[50] = "Le rouge et le noir.txt";
    int res;
    int nbOccurrences = 0;
    int nbIterations = 0;
    int lgMotif = strlen(leMotif);

    chargerTexte(nomFichier, leTexte);

    time_t debut = time(NULL);
    clock_t begin = clock();
    
    res = recherche(leTexte, leMotif, 0, &nbIterations);


    while (res != -1) {
        nbOccurrences = nbOccurrences + 1;
        res = recherche(leTexte, leMotif, res+lgMotif, &nbIterations);
    }

        
    time_t fin = time(NULL);
    clock_t end = clock();
    double tmpsCPU = ((end-begin)*1.0) / CLOCKS_PER_SEC;

    printf("-----------------------\n");
    printf("Recherche de %s\n",leMotif);
    printf("Nombre d'occurence trouvée : %d\n", nbOccurrences);
    printf("Nombre d'itérations trouvée : %d\n", nbIterations);
    printf("duree = %.0f sec.\n", difftime(fin,debut)); 
    printf("Temps CPU = %.3f millième de secondes\n", tmpsCPU*1000);
    printf("-----------------------\n");

    return EXIT_SUCCESS;
}

int recherche(t_texte texte, t_motif motif, int depart, int * nbIterations){
    

    int lgTexte;
    int lgMotif;
    int indiceTexte;
    int indiceMotif;
    int resultat;
    bool trouve;
    bool correspond;

    lgTexte = strlen(texte);
    lgMotif = strlen(motif);
    resultat = -1;
    trouve = false;
    indiceTexte = depart;

    while((trouve == false) && (indiceTexte <= lgTexte-lgMotif)) {
        indiceMotif = 0;
        correspond = true;
        while((correspond == true) && (indiceMotif < lgMotif)) {
            *nbIterations = *nbIterations + 1;
            if (texte[indiceTexte + indiceMotif] != motif[indiceMotif]) {
                correspond = false;
            }
            indiceMotif = indiceMotif + 1;
        }
        if (correspond == true) {
            resultat = indiceTexte;
            trouve = true;
        }
        indiceTexte = indiceTexte + 1;
    }

    return resultat;
}

void chargerTexte(char nomFichier[], t_texte texte){
    FILE * f;
    char zone;
    int i = 0;

    f = fopen(nomFichier, "r");
    fread(&zone, sizeof(char), 1, f);
    while (! feof(f)){
        fread(&zone, sizeof(char), 1, f);
        texte[i] = zone;
        i++;
    }
    fclose(f);
}