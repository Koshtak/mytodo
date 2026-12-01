#ifndef MYTODO_H
#define MYTODO_H

typedef struct{
    char name[64];
    char desc[256];
    char status[16];
}task;


typedef struct{
    task *items;
    int capacity;
    int size;
}task_list;


int save_list(const char *filename, task_list *list);
int load_list(const char *filename, task_list *list);
int task_page(task_list *list);
int manage_task(int liste_menu,task_list *list);//task işaretle, sil, ekle
#endif
