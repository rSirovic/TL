#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <time.h>

int mmax(int* niz, int vel){
    int flag = niz[0];
    for (int i=1; i < vel; i++){
        if (flag < niz[i]){
            flag = niz[i];
        }
    }
    return flag;
}

int* generiraj(int vel) {
    srand(time(0));
    int* rezultant = (int*)malloc(vel * sizeof(int));
    for (int i = 0;i < vel;i++) {
        rezultant[i] = rand();
    }
    return rezultant;
} 

void shuffle(int* niz1, int vel) {
    for (int i = 0;i < vel;i++) {
        int j = (rand() * rand()) % vel;
        int tmp = niz1[i];
        niz1[i] = niz1[j];
        niz1[j] = tmp;
    }
}

void presjek_po_indexima(int* skupA, int* skupB, int vel){
    int brojac = 0;
    int skupA_max = mmax(skupA, vel);
    int skupB_max = mmax(skupB, vel);

    int* indexA = (int*)malloc(sizeof(int) * (skupA_max + 1));
    int* indexB = (int*)malloc(sizeof(int) * (skupB_max + 1));

    for (int i = 0; i < skupA_max+1; i++){
        indexA[i] = 0;
    }
    for (int i = 0; i < skupB_max+1; i++) {
        indexB[i] = 0;
    }

    for (int i = 0; i < vel; i++){
        indexA[skupA[i]] = 1;
        indexB[skupB[i]] = 1;
    }

    int min = skupA_max <= skupB_max ? skupA_max : skupB_max;


    for (int i = 0; i < min+1;i++){
        if(indexA[i] == 1 && indexB[i] == 1)
            brojac++;
    }

    free(indexA);
    free(indexB);

    printf("Presjek: %d\n ", brojac);
    }


void main() {
     
    for (long int i = 100000; i <= 3000000; i+=300000){
        int* niz1 = generiraj(i);
        int* niz2 = generiraj(i);
        int start = clock();
        presjek_po_indexima(niz1, niz2, i);
        int stop = clock();
        printf("Vrijeme Presjek po indexu :\t\t\t%.4lf\n", (double)(stop - start) / CLOCKS_PER_SEC);
    }
}