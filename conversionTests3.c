#include <stdio.h>
#include <ctype.h>


int valeur_Chiffre(char c){
    char b24[25]= "0123456789ABCDEFGHIJKLMN";
    for(int i=0; i < 24; i++){
        if(b24[i]==c){                                       // b24[i] c'est la position du caractere dans la base 24 (sa valeur quoi)
            return i;
        }
    }
    
    return -1;                                              // -1 c'est pour dire imtrouvé nan???
}
long long valeur_Texte(const char *texte){                                               // const char *texte pour le texte qu'on va rentree. const parce que le texte restera inchange
    long long resultat= 0;
    for(int i= 0; texte[i]!= '\0'; i++){
    resultat= resultat * 24 + valeur_Chiffre(texte[i]);                            
    }
    return resultat;                             // renvoie au resultat du calcul
}





int main(void){
   
    char texte[256];
    printf("Votre entree : ");
    scanf("%255s", texte);
    long long r = valeur_Texte(texte);
    printf("il vaut: %lld\n", r);
    
    return 0;
}