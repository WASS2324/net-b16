#include "game.h"
#include "game_aux.h"

#include <stdio.h>
#include <stdlib.h>



int main (void){
    game g=game_default();
    game_print(g);
    while (game_won(g)==false){
    char v = '\0';
    printf("Entrez un caractère : h (aide), r (recommencer), q (quitter), c (horaire), a (anti-horaire) : ");
    scanf(" %c", &v);
            
        
        if(v =='h'){
            printf("Vous avez selectionné l'option 'help', Veuillez vous dirigez vers ce site \n https://pt2.gitlabpages.inria.fr/support/doc/v1/html/\n ");
        }
        else if (v =='r'){
            game_shuffle_orientation(g);
        }
        else if(v =='c' || v=='a'){
            int v2;
            int v3;
            printf("Veuillez renseignez vos deux points I et J s'il vous plait :\n ");
            printf("Veuillez entrer les coordonnées (i j) : ");
            scanf("%d %d", &v2, &v3);

            if (v=='c'){
            
                game_play_move(g,v2,v3,1);
                game_print(g);
            }
                else if (v=='a'){
            
                game_play_move(g,v2,v3,-1);
                game_print(g);
            }
            

        }

               
        else if (v=='q'){
            printf("shame\n");
            game_delete(g);
            return EXIT_SUCCESS;
        }
         else {
            printf("Caractère invalide !\n");
        }


    }
        printf("congratulation \n");
        game_delete(g);


    
return EXIT_SUCCESS;
}