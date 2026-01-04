#include <stdio.h>
#include <string.h>
#include <malloc.h>

int* reversal(int* niz,int duzina){
    int* niz2 = (int*)malloc(sizeof(int)*(niz));
    int flag = duzina-1;
    for(int i = 0; i < duzina; i++){
        niz2[i] = niz[flag];
        flag--;
    }
    return niz2;
}





int main(){
    int niz1() = [1,2,3,4,5,6,7,8];
    int duzina = sizeof(niz1)/sizeof(niz1[0]);
    int* nniz = reversal(niz1, duzina);
    for (int i = 0; i < duzina; i++){
        printf(" %d", nniz[0]);
    }
    free(nniz);
    return 0;
}