#define MAX_TASKS 100
#define MAX_TITLE_LENGHT 100

typedef struct{
    int id;
    char title[MAX_TITLE_LENGHT];
    int completed;
} Task;
//таски - это задачи
//структура для хранения задачи (описание и статус)

typedef struct {

    Task task[MAX_TASKS];
    int count;
}TodoList;
//массив задач + текущее их количество




