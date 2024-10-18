#include <stdbool.h>
#include <stdio.h>
#include<stdlib.h>
#include<string.h>

#include"game.h"
#include"game_aux.h"

  bool test_dummy(){
    return EXIT_SUCCESS;
}



void usage(int argc , char *argv[]){
    fprintf(stderr," Usage : %s <testname> [<...>]\n",argv[0]);
    exit(EXIT_FAILURE);
}
 int main (int argc , char *argv[]){
    if(argc == 1)
        usage(argc , argv);

    fprintf(stderr,"=> Start test \"%s\"\n" , argv[1]);

    if(strcmp("dummy" , argv[1]) == 0){
    fprintf(stderr, "Test \"%s\" finished : SUCCES\n", argv[1]);
    return EXIT_SUCCESS;
    }
    else{
        fprintf(stderr, "Error :test \"%s\" not found!\n",argv[1]);
        return EXIT_FAILURE;
    }



 }
