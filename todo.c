#include <stdio.h>
#include <string.h>
#include "todo.h"

//инициализация списка
void initTodoList(TodoList *list){
    list->count = 0;
}

//добавление задачи
void addTask(TodoList *list, const char *title){
    if (list->count >= MAX_TASKS){
        printf("Error: Task list is full!\n");
        return;
    }
    Task newTask;
    newTask.id = list->count + 1;
    strncpy(new.Task.title, title, MAX_TITLE_LENGHT - 1);
    newTask.completed = 0;
    list->tasks[list->count] = newTask;
    list->count++;
    printf("Task added: %s\n", title);
}
//вывод всех задач
void printTasks(const TodoList *list){
    if (list->count == 0){
        printf("task lists is empty\n");
        return;
    }
    printf("task lists:\n");
        for (int i=0;i < list->count; i++){
            printf("%d. [%c] %s\n",
            list->task[i].id,
            list->task[i].completed ? 'x' : ' ',
            list->task[i].title
            );
        }
}

//удаление задач по ID
void deleteTask(TodoList *list, int id){
    int found = 0 ;
    for (int i = 0; i<list->count; i++){
        if (list->tasks[i].id == id){
        for (int j =i; j<list->count-1; j++){
            list->tasks[j] = list->tasks[j+1];
        }
        list->count--;
        found = 1;
        printf("task deleted \n", id);
        break;
    }
}
    if (!found){
    printf("task ID not found \n", id);
    }
}

int main(){
    TodoList list;
    initTodoList(&list);

    int choice;
    char title[MAX_TITLE_LENGHT];
    int id;

    do{
        printf("\n MENU: \n");
        printf("1. Add task \n");
        printf("2. Show task \n");
        printf("3. Delete task \n");
        printf("0. Exit \n");
        printf("Select action: ");
        scanf("%d", &choice);

        switch (choice){
            case 1:
                printf("Enter a task: ");
                getchar();//чтение '\n' после scanf
                fgets(title, MAX_TITLE_LENGHT, stdin);
                title[strcspn(title, "\n")] = '\0'; //удаляем '\n'
                addTask(&list, title);
                break;
            case 2:
                PrintTasks(&list);
                break;
            case 3:
                printf("Enter a task for delete: ");
                scanf("%d", &id);
                deleteTask(&lust, id);
                break;
            case 0:
                printf("Exit...\n");
                break;
            default:
                printf("Incorrect input");
        }
    } while (choice !=0);

    return 0;
}