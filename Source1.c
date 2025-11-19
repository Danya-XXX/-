// #define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include<Windows.h>
#include <time.h>

enum color_of_station { red, green, orange, violet, blue };
typedef struct station station;
typedef struct adjacency_list adjacency_list;
typedef struct for_deikstra for_deikstra;
typedef enum color_of_station color_of_station;
struct station {
  color_of_station color;
  char *name;
  unsigned short time_wait;
  bool is_visited;
  short x;
  short y;
};
struct for_deikstra {
  short transfers;
  short min_time;
  for_deikstra *pred;
  short index;
};
struct adjacency_list {
  short index;
  short time;
};
void print_way(station **Stations, for_deikstra **way, adjacency_list ***list) {
  printf("\n\n");
  short i;
  short firstonline;
  char paintred[] = "\033[31m|";
  char paintblue[] = "\033[36m|";
  char paintgreen[] = "\033[32m|";
  char paintviolet[] = "\033[35m|";
  char paintorange[] = "\033[33m|";
  char paintwhite[] = "\033[37m";
  if ((Stations[way[0]->index]->color) != (Stations[way[1]->index]->color)) {
    printf("%d мин     ",
           (way[0]->min_time) - (Stations[way[0]->index]->time_wait));
  } else
    printf("%d мин     ", way[0]->min_time);
  if (way[0]->transfers == 0)
    printf("Без пересадок\n");
  else if (way[0]->transfers == 1)
    printf("1 пересадка\n");
  else if (((way[0]->transfers) > 1) && ((way[0]->transfers) < 5))
    printf("%d пересадки\n", way[0]->transfers);
  for (i = 0; way[i + 1] != 0; i++)
    ;
  color_of_station current_color = Stations[way[i]->index]->color;
  firstonline = i;
  printf("* %s (Интервал %d минуты)\n", Stations[way[i]->index]->name,
         Stations[way[i]->index]->time_wait);
  for (i; i >= 0; i--) {
    if ((i == 0) || ((Stations[way[i]->index]->color) !=
                     (Stations[way[i - 1]->index]->color))) {
      if (current_color == red)
        printf("%s\n%s\n%s %s%d мин\n%s\n%s\n%s* %s\n", paintred, paintred,
               paintred, paintwhite,
               (way[i]->min_time) - (way[firstonline]->min_time), paintred,
               paintred, paintwhite, Stations[way[i]->index]->name);
      else if (current_color == blue)
        printf("%s\n%s\n%s %s%d мин\n%s\n%s\n%s* %s\n", paintblue, paintblue,
               paintblue, paintwhite,
               (way[i]->min_time) - (way[firstonline]->min_time), paintblue,
               paintblue, paintwhite, Stations[way[i]->index]->name);
      else if (current_color == green)
        printf("%s\n%s\n%s %s%d мин\n%s\n%s\n%s* %s\n", paintgreen, paintgreen,
               paintgreen, paintwhite,
               (way[i]->min_time) - (way[firstonline]->min_time), paintgreen,
               paintgreen, paintwhite, Stations[way[i]->index]->name);
      else if (current_color == violet)
        printf("%s\n%s\n%s %s%d мин\n%s\n%s\n%s* %s\n", paintviolet,
               paintviolet, paintviolet, paintwhite,
               (way[i]->min_time) - (way[firstonline]->min_time), paintviolet,
               paintviolet, paintwhite, Stations[way[i]->index]->name);
      else
        printf("%s\n%s\n%s %s%d мин\n%s\n%s\n%s* %s\n", paintorange,
               paintorange, paintorange, paintwhite,
               (way[i]->min_time) - (way[firstonline]->min_time), paintorange,
               paintorange, paintwhite, Stations[way[i]->index]->name);
      firstonline = i - 1;
      if (i != 0) {
        printf("|\n| Пересадка на другую линию %d мин\n|\n* %s",
               (way[i - 1]->min_time) -
                   (Stations[way[i - 1]->index]->time_wait) -
                   (way[i]->min_time),
               Stations[way[i - 1]->index]->name);
        if ((i - 1 != 0) && ((Stations[way[i]->index]->color) !=
                             (Stations[way[i - 1]->index]->color)))
          printf(" (Интервал %d мин)", Stations[way[i - 1]->index]->time_wait);
        printf("\n");
        current_color = Stations[way[i - 1]->index]->color;
        i--;
      }
    }
  }
  for (i = 0; way[i] != 0; i++) {
    free(way[i]);
  }
}
char *vvod() {
  char *ptr = malloc(1);
  short i = 0;
  while ((ptr[i] = getchar()) != '\n') {
    i++;
    ptr = realloc(ptr, i + 1);
  }
  ptr[i] = 0;
  return ptr;
}
int hash(char *Name) {
  unsigned char *str = malloc(strlen(Name) + 1);
  strcpy(str, Name);
  short i = 1;
  unsigned int index = 0;
  for (i = 1; str[i] != 0; i++) {
    index = index + (i * str[i - 1]);
  }
  index = index % 73;
  free(str);
  return index;
}
void addstation(color_of_station Color, char *Name, unsigned short Time_wait,
                short X, short Y, station **Stations) {
  station *ptr = (station *)malloc(sizeof(station));
  ptr->color = Color;
  ptr->name = (char *)malloc(strlen(Name) + 1);
  strcpy(ptr->name, Name);
  ptr->time_wait = Time_wait;
  ptr->x = X;
  ptr->y = Y;
  short index = hash(Name);
  while (Stations[index] != 0) {
    index = (index + 1) % 73;
  }
  Stations[index] = ptr;
}
short findstation(char *name, station **Stations) {
  short index = hash(name);
  short i = 0;
  while (strcmp(Stations[index]->name, name) != 0 && (i < 73)) {
    index = (index + 1) % 73;
    i++;
  }
  if (i == 73)
    return -1;
  return index;
}
void add_way(short index1, short index2, short Time, adjacency_list ***list) {
  short size1 = 0;
  short size2 = 0;
  for (short i = 0; list[index1][i] != NULL; i++) {
    size1++;
  }
  for (short i = 0; list[index2][i] != NULL; i++) {
    size2++;
  }
  adjacency_list *ptr1 = malloc(sizeof(adjacency_list));
  adjacency_list *ptr2 = malloc(sizeof(adjacency_list));
  ptr1->index = index1;
  ptr2->index = index2;
  ptr1->time = Time;
  ptr2->time = Time;
  list[index1][size1] = ptr2;
  list[index2][size2] = ptr1;
  size1 += 2;
  size2 += 2;
  list[index1] = realloc(list[index1], size1 * sizeof(adjacency_list *));
  list[index2] = realloc(list[index2], size2 * sizeof(adjacency_list *));
  list[index1][size1 - 1] = NULL;
  list[index2][size2 - 1] = NULL;
}
void deikstra(short indexA, short indexB, for_deikstra **arr,
              adjacency_list ***list, station **Stations) {
  for (short i = 0; i < 73; i++) {
    Stations[i]->is_visited = false;
  }
  short size = 1;
  short next_index = 1;
  short count_of_all = 1;
  for_deikstra *ptr = malloc(sizeof(for_deikstra));
  ptr->min_time = Stations[indexA]->time_wait;
  ptr->pred = 0;
  ptr->transfers = 0;
  ptr->index = indexA;
  for_deikstra **order = malloc(sizeof(for_deikstra *));
  for_deikstra **arr_of_all = malloc(sizeof(for_deikstra *));
  order[0] = ptr;
  arr_of_all[0] = ptr;

  while ((order[0]->index) != indexB) {
    short i = 0;
    for (short j = 0; list[order[0]->index][j] != NULL; j++) {
      if (Stations[(list[order[0]->index][j])->index]->is_visited == false)
        i++;
    }
    size = size + i;
    i--;
    order = realloc(order, size * sizeof(for_deikstra *));
    for (short j = 0; list[order[0]->index][j] != NULL; j++) {
      if (Stations[(list[order[0]->index][j])->index]->is_visited == true) {
        continue;
      }
      for_deikstra *ptr1 = malloc(sizeof(for_deikstra));
      ptr1->index = list[order[0]->index][j]->index;
      ptr1->pred = order[0];
      ptr1->min_time = (order[0]->min_time) + (list[order[0]->index][j]->time);
      ptr1->transfers = order[0]->transfers;
      if ((Stations[order[0]->index]->color) !=
          (Stations[ptr1->index]->color)) {
        (ptr1->transfers)++;
        (ptr1->min_time) += (Stations[ptr1->index]->time_wait);
      }
      order[next_index] = ptr1;
      for (short z = next_index;; z = (z - 1) / 2) {
        if (z == 0)
          break;
        if (order[(z - 1) / 2]->transfers < order[z]->transfers)
          break;
        if ((order[(z - 1) / 2]->transfers == order[z]->transfers) &&
            (order[(z - 1) / 2]->min_time < order[z]->min_time))
          break;
        for_deikstra *tptr = order[z];
        order[z] = order[(z - 1) / 2];
        order[(z - 1) / 2] = tptr;
      }
      next_index++;
    }
    Stations[order[0]->index]->is_visited = true;
    order[0] = order[next_index - 1];
    size--;
    next_index--;
    order = realloc(order, size * sizeof(for_deikstra *));
    short z;
    for (z = 0; (2 * z) + 2 < next_index;) {
      if ((order[(2 * z) + 1]->transfers > order[z]->transfers) &&
          (order[(2 * z) + 2]->transfers > order[z]->transfers))
        break;
      else if ((order[(2 * z) + 1]->transfers < order[z]->transfers) ||
               (order[(2 * z) + 2]->transfers < order[z]->transfers)) {
        for_deikstra *tptr = order[z];
        if (order[(2 * z) + 1]->transfers < order[(2 * z) + 2]->transfers) {
          order[z] = order[(2 * z) + 1];
          order[(2 * z) + 1] = tptr;
          z = (2 * z) + 1;
        } else {
          order[z] = order[(2 * z) + 2];
          order[(2 * z) + 2] = tptr;
          z = (2 * z) + 2;
        }
      } else if ((order[(2 * z) + 1]->transfers > order[z]->transfers) &&
                 (order[(2 * z) + 2]->transfers == order[z]->transfers)) {
        if (order[(2 * z) + 2]->min_time >= order[z]->min_time)
          break;
        else {
          for_deikstra *tptr = order[z];
          order[z] = order[(2 * z) + 2];
          order[(2 * z) + 2] = tptr;
          z = (2 * z) + 2;
        }
      } else if ((order[(2 * z) + 1]->transfers == order[z]->transfers) &&
                 (order[(2 * z) + 2]->transfers > order[z]->transfers)) {
        if (order[(2 * z) + 1]->min_time >= order[z]->min_time)
          break;
        else {
          for_deikstra *tptr = order[z];
          order[z] = order[(2 * z) + 1];
          order[(2 * z) + 1] = tptr;
          z = (2 * z) + 1;
        }
      } else {
        if ((order[(2 * z) + 1]->min_time > order[z]->min_time) &&
            (order[(2 * z) + 2]->min_time > order[z]->min_time))
          break;
        else if ((order[(2 * z) + 1]->min_time < order[z]->min_time) ||
                 (order[(2 * z) + 2]->min_time < order[z]->min_time)) {
          for_deikstra *tptr = order[z];
          if (order[(2 * z) + 1]->min_time < order[(2 * z) + 2]->min_time) {
            order[z] = order[(2 * z) + 1];
            order[(2 * z) + 1] = tptr;
            z = (2 * z) + 1;
          } else {
            order[z] = order[(2 * z) + 2];
            order[(2 * z) + 2] = tptr;
            z = (2 * z) + 2;
          }
        } else
          break;
      }
    }
    if (((2 * z) + 1) < next_index) {
      if (order[(2 * z) + 1]->transfers == order[z]->transfers) {
        if (order[(2 * z) + 1]->min_time < order[z]->min_time) {
          for_deikstra *tptr = order[z];
          order[z] = order[(2 * z) + 1];
          order[(2 * z) + 1] = tptr;
          z = (2 * z) + 1;
        }
      } else if (order[(2 * z) + 1]->transfers < order[z]->transfers) {
        for_deikstra *tptr = order[z];
        order[z] = order[(2 * z) + 1];
        order[(2 * z) + 1] = tptr;
        z = (2 * z) + 1;
      }
    }
    count_of_all++;
    arr_of_all = realloc(arr_of_all, count_of_all * sizeof(for_deikstra *));
    arr_of_all[count_of_all - 1] = order[0];
  }
  for_deikstra *tptr = order[0];
  for (short i = 0;; i++) {
    for_deikstra *ptr = malloc(sizeof(for_deikstra));
    memcpy(ptr, tptr, sizeof(for_deikstra));
    arr[i] = ptr;
    tptr = tptr->pred;
    if (tptr == 0) {
      arr[i + 1] = 0;
      break;
    }
  }
  for (short i = 0; i < count_of_all; i++) {
    free(arr_of_all[i]);
  }
  free(arr_of_all);
  for (short i = 1; i < next_index; i++) {
    free(order[i]);
  }
  free(order);
}
void deikstra2(short indexA, short indexB, for_deikstra **arr,
               adjacency_list ***list, station **Stations) {
  for (short i = 0; i < 73; i++) {
    Stations[i]->is_visited = false;
  }
  short size = 1;
  short next_index = 1;
  short count_of_all = 1;
  for_deikstra *ptr = malloc(sizeof(for_deikstra));
  ptr->min_time = Stations[indexA]->time_wait;
  ptr->pred = 0;
  ptr->transfers = 0;
  ptr->index = indexA;
  for_deikstra **order = malloc(sizeof(for_deikstra *));
  for_deikstra **arr_of_all = malloc(sizeof(for_deikstra *));
  order[0] = ptr;
  arr_of_all[0] = ptr;
  while ((order[0]->index) != indexB) {
    short i = 0;
    for (short j = 0; list[order[0]->index][j] != NULL; j++) {
      if (Stations[(list[order[0]->index][j])->index]->is_visited == false)
        i++;
    }
    size = size + i;
    i--;
    order = realloc(order, size * sizeof(for_deikstra *));
    for (short j = 0; list[order[0]->index][j] != NULL; j++) {
      if (Stations[(list[order[0]->index][j])->index]->is_visited == true) {
        continue;
      }
      for_deikstra *ptr1 = malloc(sizeof(for_deikstra));
      ptr1->index = list[order[0]->index][j]->index;
      ptr1->pred = order[0];
      ptr1->min_time = (order[0]->min_time) + (list[order[0]->index][j]->time);
      ptr1->transfers = order[0]->transfers;
      if ((Stations[order[0]->index]->color) !=
          (Stations[ptr1->index]->color)) {
        (ptr1->transfers)++;
        (ptr1->min_time) += (Stations[ptr1->index]->time_wait);
      }
      order[next_index] = ptr1;
      for (short z = next_index;; z = (z - 1) / 2) {
        if (z == 0)
          break;
        if (order[(z - 1) / 2]->min_time < order[z]->min_time)
          break;
        for_deikstra *tptr = order[z];
        order[z] = order[(z - 1) / 2];
        order[(z - 1) / 2] = tptr;
      }
      next_index++;
    }
    Stations[order[0]->index]->is_visited = true;
    order[0] = order[next_index - 1];
    size--;
    next_index--;
    order = realloc(order, size * sizeof(for_deikstra *));
    short z;
    for (z = 0; (2 * z) + 2 < next_index;) {
      if ((order[(2 * z) + 1]->min_time > order[z]->min_time) &&
          (order[(2 * z) + 2]->min_time > order[z]->min_time))
        break;
      else if ((order[(2 * z) + 1]->min_time < order[z]->min_time) ||
               (order[(2 * z) + 2]->min_time < order[z]->min_time)) {
        for_deikstra *tptr = order[z];
        if (order[(2 * z) + 1]->min_time < order[(2 * z) + 2]->min_time) {
          order[z] = order[(2 * z) + 1];
          order[(2 * z) + 1] = tptr;
          z = (2 * z) + 1;
        } else {
          order[z] = order[(2 * z) + 2];
          order[(2 * z) + 2] = tptr;
          z = (2 * z) + 2;
        }
      } else
        break;
    }
    if (((2 * z) + 1) < next_index) {
      if (order[(2 * z) + 1]->min_time < order[z]->min_time) {
        for_deikstra *tptr = order[z];
        order[z] = order[(2 * z) + 1];
        order[(2 * z) + 1] = tptr;
        z = (2 * z) + 1;
      }
    }
    count_of_all++;
    arr_of_all = realloc(arr_of_all, count_of_all * sizeof(for_deikstra *));
    arr_of_all[count_of_all - 1] = order[0];
  }
  for_deikstra *tptr = order[0];
  for (short i = 0;; i++) {
    for_deikstra *ptr = malloc(sizeof(for_deikstra));
    memcpy(ptr, tptr, sizeof(for_deikstra));
    arr[i] = ptr;
    tptr = tptr->pred;
    if (tptr == 0) {
      arr[i + 1] = 0;
      break;
    }
  }
  for (short i = 0; i < count_of_all; i++) {
    free(arr_of_all[i]);
  }
  free(arr_of_all);
  for (short i = 1; i < next_index; i++) {
    free(order[i]);
  }
  free(order);
}
void free_all(adjacency_list ***list, station **Stations) {
  for (short i = 0; i < 73; i++) {
    for (short j = 0; list[i][j] != NULL; j++) {
      free(list[i][j]);
    }
    free(list[i]);
  }
  for (short i = 0; i < 73; i++) {
    free((Stations[i])->name);
    free(Stations[i]);
  }
}
int main() {
  // j=SetConsoleOutputCP(1251 /*CP_UTF8*/);
  // SetConsoleCP(1251 /*CP_UTF8*/);
  setlocale(LC_ALL, "Russian");
  printf("Найти маршрут:\n1.С наименьшим количеством пересадок\n2.Быстрый по "
         "времени\nВаш выбор:");
  short deikstra1or2;
  scanf("%hd", &deikstra1or2);
  getchar();
  time_t sec;
  time(&sec);
  struct tm *ptr = localtime(&sec);
  int current_hour = ptr->tm_hour;
  short countNULL = 0;
  station *Stations[73];
  for (short i = 0; i < 73; i++) {
    Stations[i] = 0;
  }
  adjacency_list **list[73];
  for_deikstra *way[73];
  for (short i = 0; i < 73; i++) {
    list[i] = malloc(sizeof(adjacency_list *));
    list[i][0] = NULL;
  }
  addstation(green, "Рыбацкое", 3, 8, 3, Stations);
  addstation(green, "Обухово", 3, 8, 4, Stations);
  add_way(findstation("Рыбацкое", Stations), findstation("Обухово", Stations),
          4, list);
  addstation(green, "Пролетарская", 3, 8, 5, Stations);
  add_way(findstation("Обухово", Stations),
          findstation("Пролетарская", Stations), 3, list);
  addstation(green, "Ломоносовская", 3, 8, 6, Stations);
  add_way(findstation("Пролетарская", Stations),
          findstation("Ломоносовская", Stations), 4, list);
  addstation(green, "Елизаровская", 3, 8, 7, Stations);
  add_way(findstation("Ломоносовская", Stations),
          findstation("Елизаровская", Stations), 3, list);
  addstation(green, "Площадь Александра Невского-1", 3, 8, 10, Stations);
  add_way(findstation("Елизаровская", Stations),
          findstation("Площадь Александра Невского-1", Stations), 4, list);
  addstation(green, "Маяковская", 3, 6, 12, Stations);
  add_way(findstation("Площадь Александра Невского-1", Stations),
          findstation("Маяковская", Stations), 3, list);
  addstation(green, "Гостиный двор", 3, 4, 12, Stations);
  add_way(findstation("Маяковская", Stations),
          findstation("Гостиный двор", Stations), 3, list);
  addstation(green, "Василеоостровская", 3, 1, 12, Stations);
  add_way(findstation("Гостиный двор", Stations),
          findstation("Василеоостровская", Stations), 4, list);
  addstation(green, "Приморская", 3, 0, 14, Stations);
  add_way(findstation("Василеоостровская", Stations),
          findstation("Приморская", Stations), 4, list);
  addstation(green, "Зенит", 3, 0, 15, Stations);
  add_way(findstation("Приморская", Stations), findstation("Зенит", Stations),
          4, list);
  addstation(green, "Беговая", 3, 0, 16, Stations);
  add_way(findstation("Зенит", Stations), findstation("Беговая", Stations), 4,
          list);

  addstation(red, "Проспект Ветеранов", 3, 2, 0, Stations);
  addstation(red, "Ленинский проспект", 3, 2, 1, Stations);
  add_way(findstation("Проспект Ветеранов", Stations),
          findstation("Ленинский проспект", Stations), 2, list);
  addstation(red, "Автово", 3, 2, 2, Stations);
  add_way(findstation("Ленинский проспект", Stations),
          findstation("Автово", Stations), 3, list);
  addstation(red, "Кировский завод", 3, 2, 3, Stations);
  add_way(findstation("Автово", Stations),
          findstation("Кировский завод", Stations), 2, list);
  addstation(red, "Нарвская", 3, 2, 4, Stations);
  add_way(findstation("Кировский завод", Stations),
          findstation("Нарвская", Stations), 4, list);
  addstation(red, "Балтийская", 3, 3, 5, Stations);
  add_way(findstation("Нарвская", Stations),
          findstation("Балтийская", Stations), 3, list);
  addstation(red, "Технологический институт-1", 3, 4, 7, Stations);
  add_way(findstation("Балтийская", Stations),
          findstation("Технологический институт-1", Stations), 2, list);
  addstation(red, "Пушкинская", 3, 5, 8, Stations);
  add_way(findstation("Технологический институт-1", Stations),
          findstation("Пушкинская", Stations), 2, list);
  addstation(red, "Владимирская", 3, 6, 10, Stations);
  add_way(findstation("Пушкинская", Stations),
          findstation("Владимирская", Stations), 2, list);
  addstation(red, "Площадь Восстания", 3, 6, 12, Stations);
  add_way(findstation("Владимирская", Stations),
          findstation("Площадь Восстания", Stations), 2, list);
  add_way(findstation("Маяковская", Stations),
          findstation("Площадь Восстания", Stations), 3, list);
  addstation(red, "Чернышевская", 3, 6, 13, Stations);
  add_way(findstation("Площадь Восстания", Stations),
          findstation("Чернышевская", Stations), 3, list);
  addstation(red, "Площадь Ленина", 3, 6, 14, Stations);
  add_way(findstation("Чернышевская", Stations),
          findstation("Площадь Ленина", Stations), 3, list);
  addstation(red, "Выборгская", 3, 6, 15, Stations);
  add_way(findstation("Площадь Ленина", Stations),
          findstation("Выборгская", Stations), 3, list);
  addstation(red, "Лесная", 3, 6, 16, Stations);
  add_way(findstation("Выборгская", Stations), findstation("Лесная", Stations),
          3, list);
  addstation(red, "Площадь Мужества", 3, 6, 17, Stations);
  add_way(findstation("Лесная", Stations),
          findstation("Площадь Мужества", Stations), 3, list);
  addstation(red, "Политехническая", 3, 6, 18, Stations);
  add_way(findstation("Площадь Мужества", Stations),
          findstation("Политехническая", Stations), 2, list);
  addstation(red, "Академическая", 3, 6, 19, Stations);
  add_way(findstation("Политехническая", Stations),
          findstation("Академическая", Stations), 2, list);
  addstation(red, "Гражданский проспект", 3, 6, 20, Stations);
  add_way(findstation("Академическая", Stations),
          findstation("Гражданский проспект", Stations), 4, list);
  addstation(red, "Девяткино", 3, 6, 21, Stations);
  add_way(findstation("Гражданский проспект", Stations),
          findstation("Девяткино", Stations), 4, list);

  addstation(blue, "Купчино", 3, 4, 0, Stations);
  addstation(blue, "Звездная", 3, 4, 1, Stations);
  add_way(findstation("Купчино", Stations), findstation("Звездная", Stations),
          3, list);
  addstation(blue, "Московская", 3, 4, 2, Stations);
  add_way(findstation("Звездная", Stations),
          findstation("Московская", Stations), 5, list);
  addstation(blue, "Парк Победы", 3, 4, 3, Stations);
  add_way(findstation("Московская", Stations),
          findstation("Парк Победы", Stations), 2, list);
  addstation(blue, "Электросила", 3, 4, 4, Stations);
  add_way(findstation("Парк Победы", Stations),
          findstation("Электросила", Stations), 3, list);
  addstation(blue, "Московские ворота", 3, 4, 5, Stations);
  add_way(findstation("Электросила", Stations),
          findstation("Московские ворота", Stations), 2, list);
  addstation(blue, "Фрунзенская", 3, 4, 6, Stations);
  add_way(findstation("Московские ворота", Stations),
          findstation("Фрунзенская", Stations), 2, list);
  addstation(blue, "Технологический институт-2", 3, 4, 7, Stations);
  add_way(findstation("Фрунзенская", Stations),
          findstation("Технологический институт-2", Stations), 3, list);
  add_way(findstation("Технологический институт-1", Stations),
          findstation("Технологический институт-2", Stations), 2, list);
  addstation(blue, "Сенная площадь", 3, 4, 10, Stations);
  add_way(findstation("Технологический институт-2", Stations),
          findstation("Сенная площадь", Stations), 2, list);
  addstation(blue, "Невский проспект", 3, 4, 12, Stations);
  add_way(findstation("Сенная площадь", Stations),
          findstation("Невский проспект", Stations), 2, list);
  add_way(findstation("Гостиный двор", Stations),
          findstation("Невский проспект", Stations), 4, list);
  addstation(blue, "Горьковская", 3, 4, 14, Stations);
  add_way(findstation("Невский проспект", Stations),
          findstation("Горьковская", Stations), 4, list);
  addstation(blue, "Петроградская", 3, 4, 15, Stations);
  add_way(findstation("Горьковская", Stations),
          findstation("Петроградская", Stations), 2, list);
  addstation(blue, "Чёрная речка", 3, 4, 16, Stations);
  add_way(findstation("Петроградская", Stations),
          findstation("Чёрная речка", Stations), 4, list);
  addstation(blue, "Пионерская", 3, 4, 17, Stations);
  add_way(findstation("Чёрная речка", Stations),
          findstation("Пионерская", Stations), 3, list);
  addstation(blue, "Удельная", 3, 4, 18, Stations);
  add_way(findstation("Пионерская", Stations),
          findstation("Удельная", Stations), 3, list);
  addstation(blue, "Озерки", 3, 4, 19, Stations);
  add_way(findstation("Удельная", Stations), findstation("Озерки", Stations), 3,
          list);
  addstation(blue, "Проспект Просвещения", 3, 4, 20, Stations);
  add_way(findstation("Озерки", Stations),
          findstation("Проспект Просвещения", Stations), 2, list);
  addstation(blue, "Парнас", 3, 4, 21, Stations);
  add_way(findstation("Проспект Просвещения", Stations),
          findstation("Парнас", Stations), 3, list);

  addstation(orange, "Улица Дыбенко", 3, 9, 6, Stations);
  addstation(orange, "Проспект Большевиков", 3, 9, 7, Stations);
  add_way(findstation("Улица Дыбенко", Stations),
          findstation("Проспект Большевиков", Stations), 2, list);
  addstation(orange, "Ладожская", 3, 9, 8, Stations);
  add_way(findstation("Проспект Большевиков", Stations),
          findstation("Ладожская", Stations), 3, list);
  addstation(orange, "Новочеркасская", 3, 9, 9, Stations);
  add_way(findstation("Ладожская", Stations),
          findstation("Новочеркасская", Stations), 3, list);
  addstation(orange, "Площадь Александра Невского-2", 3, 8, 10, Stations);
  add_way(findstation("Новочеркасская", Stations),
          findstation("Площадь Александра Невского-2", Stations), 3, list);
  add_way(findstation("Площадь Александра Невского-1", Stations),
          findstation("Площадь Александра Невского-2", Stations), 3, list);
  addstation(orange, "Лиговский проспект", 3, 7, 10, Stations);
  add_way(findstation("Площадь Александра Невского-2", Stations),
          findstation("Лиговский проспект", Stations), 2, list);
  addstation(orange, "Достоевская", 3, 6, 10, Stations);
  add_way(findstation("Лиговский проспект", Stations),
          findstation("Достоевская", Stations), 2, list);
  add_way(findstation("Владимирская", Stations),
          findstation("Достоевская", Stations), 2, list);
  addstation(orange, "Спасская", 3, 4, 10, Stations);
  add_way(findstation("Достоевская", Stations),
          findstation("Спасская", Stations), 4, list);
  add_way(findstation("Сенная площадь", Stations),
          findstation("Спасская", Stations), 4, list);
  addstation(orange, "Горный Институт", 3, 1, 10, Stations);
  add_way(findstation("Спасская", Stations),
          findstation("Горный Институт", Stations), 6, list);

  addstation(violet, "Шушары", 3, 6, 0, Stations);
  addstation(violet, "Дунайская", 3, 6, 1, Stations);
  add_way(findstation("Шушары", Stations), findstation("Дунайская", Stations),
          3, list);
  addstation(violet, "Проспект Славы", 3, 6, 2, Stations);
  add_way(findstation("Дунайская", Stations),
          findstation("Проспект Славы", Stations), 3, list);
  addstation(violet, "Международная", 3, 6, 3, Stations);
  add_way(findstation("Проспект Славы", Stations),
          findstation("Международная", Stations), 3, list);
  addstation(violet, "Бухарестская", 3, 6, 4, Stations);
  add_way(findstation("Международная", Stations),
          findstation("Бухарестская", Stations), 3, list);
  addstation(violet, "Волковская", 3, 6, 5, Stations);
  add_way(findstation("Бухарестская", Stations),
          findstation("Волковская", Stations), 3, list);
  addstation(violet, "Обводный канал", 3, 6, 7, Stations);
  add_way(findstation("Волковская", Stations),
          findstation("Обводный канал", Stations), 3, list);
  addstation(violet, "Звенигородская", 3, 5, 8, Stations);
  add_way(findstation("Обводный канал", Stations),
          findstation("Звенигородская", Stations), 3, list);
  add_way(findstation("Пушкинская", Stations),
          findstation("Звенигородская", Stations), 3, list);
  addstation(violet, "Садовая", 3, 4, 10, Stations);
  add_way(findstation("Звенигородская", Stations),
          findstation("Садовая", Stations), 3, list);
  add_way(findstation("Сенная площадь", Stations),
          findstation("Садовая", Stations), 4, list);
  add_way(findstation("Спасская", Stations), findstation("Садовая", Stations),
          3, list);
  addstation(violet, "Адмиралтейская", 3, 3, 11, Stations);
  add_way(findstation("Садовая", Stations),
          findstation("Адмиралтейская", Stations), 2, list);
  addstation(violet, "Спортивная", 3, 2, 13, Stations);
  add_way(findstation("Адмиралтейская", Stations),
          findstation("Спортивная", Stations), 3, list);
  addstation(violet, "Чкаловская", 3, 2, 14, Stations);
  add_way(findstation("Спортивная", Stations),
          findstation("Чкаловская", Stations), 2, list);
  addstation(violet, "Крестовский остров", 3, 2, 15, Stations);
  add_way(findstation("Чкаловская", Stations),
          findstation("Крестовский остров", Stations), 3, list);
  addstation(violet, "Старая Деревня", 3, 2, 16, Stations);
  add_way(findstation("Крестовский остров", Stations),
          findstation("Старая Деревня", Stations), 3, list);
  addstation(violet, "Комендантский проспект", 3, 2, 17, Stations);
  add_way(findstation("Старая Деревня", Stations),
          findstation("Комендантский проспект", Stations), 4, list);
  if ((current_hour == 8) || ((current_hour >= 17) && (current_hour < 19))) {
    for (short i = 0; i < 73; i++) {
      Stations[i]->time_wait = (Stations[i]->time_wait) / 2;
    }
  }
  char *str1;
  char *str2;
  short a;
  short b;
  printf("Введите текущую станцию:");
  while (1) {
    str1 = vvod();
    if ((a = findstation(str1, Stations)) != -1)
      break;
    printf("Такой станции нет.\nВведите текущую станцию:");
  }
  printf("Введите конечную станцию:");
  while (1) {
    str2 = vvod();
    if ((b = findstation(str2, Stations)) != -1)
      break;
    printf("Такой станции нет.\nВведите конечную станцию:");
  }
  struct timespec start, end;
  double elapsed;
  clock_gettime(CLOCK_MONOTONIC, &start);
  if (deikstra1or2 == 1)
    deikstra(a, b, way, list, Stations);
  else
    deikstra2(a, b, way, list, Stations);
  print_way(Stations, way, list);
  free(str1);
  free(str2);
  free_all(list, Stations);
  clock_gettime(CLOCK_MONOTONIC, &end);

  elapsed = (end.tv_sec - start.tv_sec);
  elapsed += (end.tv_nsec - start.tv_nsec) / 1e9;

  printf("Время выполнения: %.9f секунд\n", elapsed);
  printf("Цикл выполнен за %.9f секунд\n", elapsed);
  return 0;
}
