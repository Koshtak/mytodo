#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mytodo.h"


int main(){

    task_list list = {NULL,0,0};
    load_list("mytasklist.txt", &list);
    while (1){
    int menu;
    printf("ne yapacaksın?(1:view tasks,2:quit)");
    scanf("%d",&menu);
    if (menu==1){
        task_page(&list);
    }
    else break;

    }

    save_list("mytasklist.txt", &list);
    free(list.items);
    return 0;
}
