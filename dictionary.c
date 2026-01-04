#include "dictionary.h"
#include <malloc.h>
#include <string.h>
Dictionary create(){
    Dictionary dict = (Word *)malloc(sizeof(Word));
    dict->count = 0;
    dict->next = NULL;
    return dict;
}
void add(Dictionary dict, char *str){
    Dictionary novi = (Dictionary *)malloc(sizeof(Word));
    Dictionary temp = dict;
    novi->word = strdup(str);
    novi->count = 1;
    novi->next = NULL;
    while (dict){
        if (temp->next == NULL){
            temp->next = novi;
            return;
        }
        else if (strcmp(temp->next->word, str) == 0){
            temp->next->count++;
            return;
        }
        else if (strcmp(temp->next->word, str) > 0){
            novi->next = temp->next;
            temp->next = novi;
            return;
        }
        else
            temp = temp->next;
    }
}
void print(Dictionary dict){
    dict = dict->next;
    while (dict){
        printf("%s\t\t|\t%d\n", dict->word, dict->count);
        dict = dict->next;
    }
}
void destroy(Dictionary dict){
    Dictionary sljedeci;
    while (dict){
        sljedeci = dict->next;
        free(dict);
        dict = sljedeci;
    }
}
int filter(Word *w){
    return (strlen(w->word) > 3 && (w->count > 5 && w->count < 11)) ? 1 : 0;
}
Dictionary filterDictionary(Dictionary indict, int (*filter)(Word* w)) {
    Dictionary tmp = indict;

    while (tmp->next != NULL) {
        if (filter(tmp->next)) {
            tmp = tmp->next;
        }
        else {
            Dictionary tmp1 = tmp->next;
            tmp->next = tmp1->next;
            free(tmp1);
        }
    }

    return indict;
}

char* najdulja_rijec(Dictionary rjecnik){
    rjecnik = rjecnik->next;
    char* temp = rjecnik->word;
    while(rjecnik->next != NULL){
        if (strlen(rjecnik->word) > strlen(temp)){
            temp = rjecnik->word;
        }
        rjecnik = rjecnik->next;
    }
    return temp;
}

int broj_rijeci(Dictionary rjecnik){
    rjecnik = rjecnik->next;
    int brojac = 0;
    while(rjecnik->next != NULL){
        brojac+= rjecnik->count;
        rjecnik = rjecnik->next;
    }
    return brojac;
}

void dodavanje_na_pocetak(Dictionary rjecnik, char* nova_ric){
    Dictionary novi_ele = (Dictionary*)malloc(sizeof(Word));
    novi_ele->word = nova_ric;
    novi_ele->count = 1;
    Dictionary temp = rjecnik->next;
    rjecnik->next = novi_ele;
    novi_ele->next = temp;
}

void dodavanje_na_kraj(Dictionary rjecnik, char* nova_ric){
    while (rjecnik->next != NULL){
        rjecnik = rjecnik->next;
    }
    Dictionary novi_ele = (Dictionary*)malloc(sizeof(Word));
    novi_ele->word = nova_ric;
    novi_ele->count = 1;
    rjecnik->next = novi_ele;
    novi_ele->next = NULL;
}

void dodaj_odredeni_element(Dictionary rjecnik, char* nova_ric, char* odredeni_element){
    Dictionary novi_ele = (Dictionary*)malloc(sizeof(Word));
    novi_ele->word = nova_ric;
    novi_ele->count = 1;
    while(rjecnik->next != NULL){
        if (strcmp((rjecnik->next->word), odredeni_element) == 0){
            novi_ele->next = rjecnik->next;
            rjecnik->next = novi_ele;
            break;
        }
        rjecnik = rjecnik->next;
    }
}

void dodaj_na_odredeni_index(Dictionary rjecnik, char* nova_ric, int index){
    Dictionary novi_ele = (Dictionary*)malloc(sizeof(Word));
    novi_ele->word = nova_ric;
    novi_ele->count = 1;
    for (int i = 0; i < index; i++){
        rjecnik = rjecnik->next;
    }
    novi_ele->next = rjecnik->next;
    rjecnik->next = novi_ele;
}

void zamjena_prvog_zadnjeg_elementa(Dictionary rjecnik){
    Dictionary dummy = rjecnik;
    Dictionary prvi_ele = rjecnik->next;
    rjecnik = rjecnik->next;
    Dictionary drugi_ele = rjecnik->next;
    while(rjecnik->next->next != NULL){
        rjecnik = rjecnik->next;
    }
    Dictionary predzadnji_ele = rjecnik;
    Dictionary zadnji_ele = rjecnik->next;
    dummy->next = zadnji_ele;
    zadnji_ele->next = drugi_ele;
    predzadnji_ele->next = prvi_ele;
    prvi_ele->next = NULL;
}

void brisanje_prve_rici(Dictionary rjecnik){
    Dictionary prvi_ele = rjecnik->next;
    rjecnik->next = rjecnik->next->next;
    free(prvi_ele);
}

void brisanje_zadnje_rici(Dictionary rjecnik){
    while(rjecnik->next->next != NULL){
        rjecnik = rjecnik->next;
    }
    Dictionary zadnji_ele = rjecnik->next;
    rjecnik->next = NULL;
    free(zadnji_ele);
}

void brisanje_odredene_rici(Dictionary rjecnik, char* ric){
    while (rjecnik->next != NULL){
        if (strcmp((rjecnik->next->word), ric) == 0){
            Dictionary ta_ric = rjecnik->next;
            rjecnik->next = rjecnik->next->next;
            free(ta_ric);
            break;
        }
        rjecnik = rjecnik->next;
    }
    

    void reverse_list(Dictionary dict){
    Dictionary p = dict->next;
    Dictionary n = dict->next->next;
    Dictionary tmp = n;
    p->next = NULL;
    while (tmp != NULL){
        tmp = tmp->next;
        n->next = p;
        p = n;
        n = tmp;
    }
    dict->next = p;
}
void delete_last_10(Dictionary dict){
    Dictionary n = dict->next;
    Dictionary p = dict;
    int brojac = 0;
    while (dict != NULL){
        dict = dict->next;
        brojac++;
    }
    int br2 = 0;
    while (n != NULL){
        if (br2 == (brojac - 11)){
            n->next = NULL;
            free(n->word);
            free(n->next);
            p->next = p->next->next;
        }
        br2++;
        n = n->next;
        p = p->next;
    }
}



