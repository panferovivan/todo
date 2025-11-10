#include "todo.h"

// инициализация списка, начало типа
void initTodoList(TodoList *list) { list->count = 0; }

// добавление задачи
void addTask(TodoList *list, const char *title) {
  if (list->count >= MAX_TASKS) {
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
сначала проверяем на максимальные задачи массив типа ТуДу, чтобы он не был
заполнен потом делаем переменную для новой задачи типа Таск счетчику задач
прибавляем 1 копируем из строки формальных параметров в строку фактиских
параметров новой перменной типа Таск Ограничиваем конечно же количество
копируемых символов маркер комплитед зануляем - почему? потом в массив типа
ТУДУЛист добавляем эту новую переменную типа Таск и счетчик в ТудуЛист
увеличиваем на 1 выводим сообщение что добавлено
*/
// вывод всех задач
void printTasks(const TodoList *list) {
  if (list->count == 0) { // проверка пустого листа и если лист пуст - вывод сообщения
    printf("task lists is empty\n");
    return;
  }
  printf("task lists:\n");
  for (int i = 0; i < list->count; i++) {
    printf("%d. [%c] %s\n", list->task[i].id,
           list->task[i].completed ? 'x' : ' ', list->task[i].title);
  }
}

// удаление задач по ID
void deleteTask(TodoList *list, int id) {
  int found = 0;
  for (int i = 0; i < list->count; i++) {
    if (list->task[i].id == id) {
      for (int j = i; j < list->count - 1; j++) {
        list->task[j] = list->task[j + 1];
      }
      list->count--;
      found = 1;
      printf("task deleted \n %d", id);
      break;
    }
  }
  if (!found) {
    printf("task ID not found \n %d", id);
  }
}

/*
функиция открытия и записи файла
*/

void ReadFile(TodoList *tlist, char *name) {
  FILE *file = fopen(name, "rb");
  if (file == NULL) {
    printf("ошибка открытия файла \n");
    return;
  }
  size_t result = fread(tlist, sizeof(TodoList), 1, file);

  if (result == 1) {
    printf("Файл успешно загружен. Задач: %d \n", tlist->count);
  } else {
    printf("Ошибка чтения файла\n");
  }

  fclose(file);
}

// АРГУМЕНТЫ - (ЧТО, РАЗМЕР_ОДНОГО, СКОЛЬКО, КУДА)
void WriteFile(const TodoList *tlist, const char *name) {
  FILE *file = fopen(name, "wb");
  if (file == NULL) {
    printf("Ошибка открытия файла \n");
    return;
  }
  size_t result = fwrite(tlist, sizeof(TodoList), 1, file);
  fclose(file);

  if (result == 1) {
    printf("Список сохранился. Задач %d %s", tlist->count, "штук");
  } else {
    printf("не получается \n");
  }
}

void TaskCompleted_mark(TodoList *list, int Task_id) {
  if (list->count == 0) {
    printf("пустой список однако... \n");
    return;
  }
  int found = 0;
  for (int temp_id = 0; temp_id <= list->count - 1; temp_id++) {
    if (Task_id == temp_id) {
      found = 1;
      if (list->task[temp_id].completed == 0) {
        list->task[temp_id].completed = 1;
        printf("Задача отмечена ВЫПОЛНЕНО \n");
      } else if (list->task[temp_id].completed == 1) {
        list->task[temp_id].completed = 0;
        printf("Задача отмечено как НЕВЫПОЛНЕНО \n");
      }
      break;
    }
  }
  if (found == 0)
    printf("Задача не найдена, однако... \n");
}

int Save_Text(const char *filename, TodoList *list) {
  FILE *file = fopen(filename, "w");

  if (file == NULL) {
    printf("Ошибка открытия файла %s\n", filename);
    return -1;
  }

  if (list->count <= 0) {
    printf("В списке нет задач \n");
    return -1;
  }

  for (int i = 0; i < list->count; i++) {
    Task *task = &list->task[i];
    fprintf(file, "%d|%s|%d \n", task->id, task->title, task->completed);
    if (i < list->count - 1) {
      fprintf(file, "%s", "--------------------------------\n");
    }
  }
  fclose(file);
  return 0;
}
int Load_Text(const char *filename, TodoList *list)
{
  FILE *file = fopen(filename, "r");
  
  if (file == NULL) {
    printf("Ошибка открытия файла %s\n", filename);
    return -1;
  }
  list->count = 0;

  char line[256];

  

}

int main() {
  TodoList list;
  initTodoList(&list);

  int choice;
  char title[MAX_TITLE_LENGHT];
  int id;
  char filename[100];

  do {
    printf("\n MENU: \n");
    printf("1. Add task \n");
    printf("2. Show task \n");
    printf("3. Delete task \n");
    printf("4. Open file \n");
    printf("5. Save file \n");
    printf("6. Edit Task mark \n");
    printf("7. Save file text \n");
    printf("0. Exit \n");
    printf("Select action: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      printf("Enter a task: ");
      getchar(); // чтение '\n' после scanf
      fgets(title, MAX_TITLE_LENGHT, stdin);
      title[strcspn(title, "\n")] = '\0'; // удаляем '\n'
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
      printf("Enter a filename: \n");
      getchar();
      fgets(filename, sizeof(filename), stdin);
      filename[strcspn(filename, "\n")] = 0;
      ReadFile(&list, filename);
      break;
    case 5:
      printf("Enter a filename: \n");
      getchar();
      fgets(filename, sizeof(filename), stdin);
      filename[strcspn(filename, "\n")] = 0; // убираем символ перевода строки
      WriteFile(&list, filename);
      break;
    case 6:
      printf("Task is OK or NO: \n");
      scanf("%d", &id);
      TaskCompleted_mark(&list, id);
      break;
    case 7:
      printf("Enter a filename: \n");
      getchar();
      fgets(filename, sizeof(filename), stdin);
      filename[strcspn(filename, "\n")] = '\0';
      Save_Text(filename, &list);
      break;
    case 0:
      printf("Exit...\n");
      break;#define COLOR_CYAN "\033[36m"
    default:
      printf("Incorrect input");
    }
  } while (choice != 0);

  return 0;
}