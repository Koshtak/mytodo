#include<stdio.h>
#include <stdlib.h>
#include<string.h>
#include "mytodo.h"


int save_list(const char *filename, task_list *list){
    FILE *fp= fopen(filename, "w");
    if(!fp)return -1;
    for(int i=0;i<list->size;i++){
        fprintf(fp,"%s|%s|%s\n",list->items[i].status,list->items[i].name,list->items[i].desc);
    }
    fclose(fp);
    return 0;
}

int load_list(const char *filename, task_list *list){
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    char line[512];
    while(fgets(line, sizeof(line), fp)){

        if(list->size>=list->capacity){
            int new_cap=(list->capacity==0) ? 4 : list->capacity*2;
            task *temp = realloc(list->items,new_cap*sizeof(task));
            if(!temp){fclose(fp); return -1;}
            list->items=temp;
            list->capacity=new_cap;
            }
        if(sscanf(line,"%15[^|]|%63[^|]|%255[^\r\n]", list->items[list->size].status,list->items[list->size].name ,list->items[list->size].desc)==3)
            list->size++;

    }
    fclose(fp);
    return 0;
}

int view_list(task_list *list){
    if(list->items==NULL)printf("liste boş");
for(int i=0;i<list->size;i++){
    printf("%d,%s,%s,%s\n",i ,list->items[i].status, list->items[i].name, list->items[i].desc);
}
    return 0;
}

int deletetask(task_list *list){
    int todel;
    printf("\nsilinecek numara:");
    scanf("%d",&todel);
    if(todel<0 || todel>=list->size)return -1;
    for(int i=todel;i<list->size-1;i++){
        list->items[i]=list->items[i+1];
    }
    list->size--;
    return 0;
}
int changestatus(task_list *list){
    int tochange;
    printf("\nhangi sıranın durumu:");
    scanf("%d",&tochange);
    if(tochange<0 || tochange>=list->size)return -1;
    printf("\ndönüşeceği durum:");
    scanf("%15s",list->items[tochange].status);

    return 0;
}
int addtask(task_list *list){
    if(list->size >= list->capacity){
        int new_cap=(list->capacity==0)?4:list->capacity*2;
        task *temp = realloc(list->items, new_cap*sizeof(task));
        if(!temp) return -1;
        list->items =temp;
        list->capacity=new_cap;

    }

    printf("isim:");
    scanf("%63s",list->items[list->size].name);
    printf("durum:");
    scanf("%15s",list->items[list->size].status);
    printf("açıklama:");
    scanf("%255s",list->items[list->size].desc);
    list->size++;
    return 0;
}



int manage_task(int liste_menu, task_list *list){

switch(liste_menu)
{
    case 1:addtask(list); break;
    case 2:changestatus(list); break;
    case 3:deletetask(list); break;
    case 4: view_list(list); break;
}
    return 0;
}

int task_page(task_list *list){
    int liste_menu;
    view_list(list);
    while(1){
        printf("ne yapacaksın?(1:ekle,2:durum değiştir,3:sil,4:görüntüle,0:çık)");
        scanf("%d",&liste_menu);
        if (liste_menu==0) break;
        else manage_task(liste_menu, list);
    }
    return 0;
}
