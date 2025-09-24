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
    strncpy(newTask.title, title, MAX_TITLE_LENGHT - 1);
    newTask.completed = 0;
    list->task[list->count] = newTask;
    list->count++;
    printf("Task added: %s\n", title);
}
/*
итого как происходит добавление задач
формальные параметры - указатель ТуДу на массив задач и некий титл
сначала проверяем на максимальные задачи массив типа ТуДу, чтобы он не был заполнен
потом делаем переменную для новой задачи типа Таск
счетчику задач прибавляем 1
копируем из строки формальных параметров в строку фактиских параметров новой перменной типа Таск
Ограничиваем конечно же количество копируемых символов
маркер комплитед зануляем - почему?
потом в массив типа ТУДУЛист добавляем эту новую переменную типа Таск
и счетчик в ТудуЛист увеличиваем на 1
выводим сообщение что добавлено
*/
//вывод всех задач
void printTasks(const TodoList *list){
    if (list->count == 0){ //проверка пустого листа и если лист пуст - вывод сообщения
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
        if (list->task[i].id == id){
        for (int j =i; j<list->count-1; j++){
            list->task[j] = list->task[j+1];
        }
        list->count--;
        found = 1;
        printf("task deleted \n %d", id);
        break;
    }
}
    if (!found){
    printf("task ID not found \n %d", id);
    }
}
void ReadFile(char *name)
{
    FILE *file = (name, "r");
    if (file ==NULL)
    {
        printf("ошибка открытия файла \n");
        return;
    }
    fclose(file);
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
        printf("4. Open file \n");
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
                printTasks(&list);
                break;
            case 3:
                printf("Enter a task for delete: ");
                scanf("%d", &id);
                deleteTask(&list, id);
                break;
            case 4:
            
            case 0:
                printf("Exit...\n");
                break;
            default:
                printf("Incorrect input");
        }
    } while (choice !=0);

    return 0;
}