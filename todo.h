#ifndef TODO_H
#define TODO_H
#include <stdio.h>
#include <string.h>
#define MAX_TASKS 100
#define MAX_TITLE_LENGHT 100

// таски - это задачи
// структура для хранения задачи (описание и статус)

typedef struct {
  int id;
  char title[MAX_TITLE_LENGHT];
  int completed;
} Task;

typedef struct {

  Task task[MAX_TASKS];
  int count;
} TodoList;
// массив задач + текущее их количество

/*
ВНИМАНИЕ ОГРАНИЧЕНИЯ:
Максимальное количество задач - 100
Максимальное титл ленгхт - 100
объснение для себя по коду
ДВЕ ПЕРЕМЕННЫХ типа СТРУКТУРА
ТАСК - это задачи

ТудуЛист - массив задач и их количество, в котором уже хранятся переменные типа
ТАСК
*/
void initTodoList(TodoList *list);
void addTask(TodoList *list, const char *title);
void printTasks(const TodoList *list);
void deleteTask(TodoList *list, int id);
void ReadFile(TodoList *tlist, char *name);
void WriteFile(const TodoList *tlist, const char *name);
void TaskCompleted_mark(TodoList *list, int Task_id);
int Save_Text(const char *filename, TodoList *list);
int Load_Text(const char *filename, TodoList *list);

#endif
