#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 8    // Размер шахматной доски
#define SIZE 6 // Количество решений в буфере

int buffer[SIZE][N][N];
int uniqueCount = 0;
// Очистка шахматного поля
// P - двумерный массив для хранения информации о состоянии клеток поля
void Clear(int P[8][8]) {
  int i, j;
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++)
      P[i][j] = 0; // во все ясчейки записываем 0
}
// Функция для поворота доски на 90 градусов
void rotate90(int board[N][N], int rotated[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      rotated[j][N - i - 1] = board[i][j];
    }
  }
}

// Сравнение двух досок
int areBoardsEqual(int board1[N][N], int board2[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board1[i][j] != board2[i][j]) {
        return 0;
      }
    }
  }
  return 1;
}
int isBoardUnique(int board[N][N]) {
  int temp[N][N], rotated[N][N];
  memcpy(rotated, board, sizeof(int) * N * N);

  for (int r = 0; r < 4; r++) {
    // Проверяем текущий поворот с уже сохраненными уникальными досками
    for (int i = 0; i < uniqueCount; i++) {
      if (areBoardsEqual(rotated, buffer[i])) {
        return 0; // Нашли дубликат
      }
    }

    // Готовим следующий поворот
    if (r < 3) {
      rotate90(rotated, temp);
      memcpy(rotated, temp, sizeof(int) * N * N);
    }
  }

  return 1; // Уникальная доска
}
void printBoard(int P[8][8]) {
  printf("Шахматное поле:\n");
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (P[i][j] == 1) {
        printf("B ");
      } else if (P[i][j] == 3) {
        printf("W ");
      } else {
        printf("0 ");
      }
    }
    printf("\n");
  }
  printf("\n");
}
// Основная функция для нахождения уникальных решений
// void findUniqueSolutions() {
/*  int unique[SIZE][N][N]; // Массив для уникальных решений
  int uniqueCount = 0;    // Счётчик уникальных решений

  for (int i = 0; i < SIZE; i++) {
    int isDuplicate = 0;

    // Проверяем текущую доску с уже найденными уникальными
    for (int j = 0; j < uniqueCount; j++) {
      int rotated[N][N], temp[N][N];
      memcpy(rotated, buffer[i], sizeof(int) * N * N);

      // Проверяем все 4 поворота
      for (int r = 0; r < 4; r++) {
        if (r > 0) {
          rotate90(rotated, temp);
          memcpy(rotated, temp, sizeof(int) * N * N);
        }

        if (areBoardsEqual(rotated, unique[j])) {
          isDuplicate = 0;
          break;
        }
      }

      if (isDuplicate) {
        break;
      }
    }

    // Если дубли не найдены, добавляем доску в массив уникальных решений
    if (!isDuplicate) {
      memcpy(unique[uniqueCount], buffer[i], sizeof(int) * N * N);
      uniqueCount++;
    }
  }

  // Вывод всех уникальных решений
  printf("Найдено уникальных решений: %d\n", uniqueCount);
  for (int i = 0; i < uniqueCount; i++) {
    printf("Уникальное решение #%d:\n", i + 1);
    for (int x = 0; x < N; x++) {
      for (int y = 0; y < N; y++) {
        if (unique[i][x][y] == 1) {
          printf("B "); // Единичка заменяется на "B"
        } else if (unique[i][x][y] == 2) {
          printf("W "); // Двойка заменяется на "W"
        } else {
          printf("0 "); // Остальные клетки оставляем пустыми
        }
      }
      printf("\n");
    }
    printf("\n");
  }*/
//}
// Вывод шахматного поля на экран
// P - двумерный массив для хранения информации о состоянии клеток поля
void Print(int P[8][8], int R) {
  if (isBoardUnique(P) && uniqueCount < SIZE) {
    // Сохраняем в буфер
    memcpy(buffer[uniqueCount], P, sizeof(int) * N * N);

    // Выводим информацию
    printf("\nНайдено уникальное решение № %d\n", uniqueCount + 1);
    printBoard(P);

    uniqueCount++;
  }
}
// Отмечаем на поле значениями "2" те ячейки, в которые бьет ферзь,
// установленный на клетку [X][Y] P - двумерный массив для хранения информации
// о состоянии клеток поля X - индекс клетки по строкам Y - индекс клетки по
// столбцам
void SetBlackRange(int P[8][8], int X, int Y) {
  int i, j;

  // куда "бьет" этот установленный ферзь

  // Горизонтали и вертикали
  for (i = 0; i < 8; i++) {
    if (P[i][Y] == 0)
      P[i][Y] = 2;
    if (P[X][i] == 0)
      P[X][i] = 2;
  }

  // Диагонали
  for (i = 1; i < 8; i++) {
    // Главная диагональ
    if (X + i < 8 && Y + i < 8 && P[X + i][Y + i] == 0)
      P[X + i][Y + i] = 2;
    if (X - i >= 0 && Y - i >= 0 && P[X - i][Y - i] == 0)
      P[X - i][Y - i] = 2;
    // Побочная диагональ
    if (X + i < 8 && Y - i >= 0 && P[X + i][Y - i] == 0)
      P[X + i][Y - i] = 2;
    if (X - i >= 0 && Y + i < 8 && P[X - i][Y + i] == 0)
      P[X - i][Y + i] = 2;
  }
}

// Выполняем расстановку SetBlackRange для ВСЕХ черных ферзей
void SetBlackRangeAll(int P[8][8]) {
  int i, j;
  // проходим по полю
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++)
      if (P[i][j] == 1)         // если в клетке стоит черный ферзь
        SetBlackRange(P, i, j); // отмечаем "2" все клетки, куда он бьет
}

// Со всего поля убираем значения "2" (это ячейки, куда бьют черные ферзи) и
// "3" (это установленные белые ферзи) P - двумерный массив для хранения
// информации о состоянии клеток поля
void ClearBlackRange(int P[8][8]) {
  int i, j;
  // Снимаем все установленные "2"
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++)
      if (P[i][j] == 2) // если нашли 2
        P[i][j] = 0;    // устанавливаем обратно 0
}

// Со всего поля убираем значения "3" (это установленные белые ферзи)
// P - двумерный массив для хранения информации о состоянии клеток поля
void ClearWhite(int P[8][8]) {
  int i, j;
  // Снимаем все установленные "3"
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++)
      if (P[i][j] == 3) // если нашли 3
        P[i][j] = 0;    // устанавливаем обратно 0
}

// Вычисление количества пустых клеток, куда можно поставить белого ферзя
// P - двумерный массив для хранения информации о состоянии клеток поля
int CalkFree(int P[8][8]) {
  static int temp[8][8];
  int k = 0;

  // Вместо модификации оригинального массива - используем временный
  memcpy(temp, P, sizeof(temp));
  SetBlackRangeAll(temp);

  // Быстрый подсчет через развернутый цикл
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      k += (temp[i][j] == 0);
    }
  }
  return k; // возвращаем кол-во свободных клеток, куда можно установить белых
            // ферзей
}

// Расстановки белых ферзей на свободные клетки (вызывается строго после
// расстановки черных)
void FillWhite(int P[8][8], int W, int R) {
  int i, j;

  // Устанавливаем значения "2" во все клетки, куда бьют черные ферзи
  SetBlackRangeAll(P);

  // Проходим по полю
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++)
      if ((W > 0) &&
          (P[i][j] == 0)) // еще нужно ставить белых ферзей И клетка свободна
      {
        P[i][j] = 3; // ставаи белого ферзя
        W--;         // уменьшаем на 1 кол-во оставшихся
      }

  // Со всего поля убираем значения "2" (это ячейки, куда бьют черные ферзи)
  ClearBlackRange(P);

  // Выводим результат
  Print(P, R);

  // убираем белых ферзей
  ClearWhite(P);
}

// Заполнение шахматного поля черными ферзями (рекурсивная фунция)
// P - двумерный массив для хранения информации о состоянии клеток поля
// B - сколько черных ферзей осталось расставить
// s - номер клетки от 0 до 63
// R - количество найденных комбинаций
// Функция возвращает значение R
int FillPole(int P[8][8], int B, int s, int R) {
  int i = s >> 3;
  int j = s & 7;

  // если осталось меньше 10 свободных клеток для расстановки белых ферзей
  if (CalkFree(P) < 10)
    return R; // выходим из функции

  // если все черные ферзи расставлены + условием выше мы знаем, что свободных
  // клеток не меньше 10
  if (B == 0) {
    //  printf("\nНайдено решение № %d\n", R + 1);
    FillWhite(P, 10, R); // выводим результат
    return R + 1;        // выходим из функции
  }

  // если перебрали все варианты - больше ничего не делаем
  if (s > 63)
    return R; // выходим из функции

  // по номеру клетки вычисляем позицию на шахматном поле

  // Для ячейки [i][j] возможны 2 варинта:
  // 1) там стоит черный ферзь
  // 2) там НЕ стоит черный ферзь.
  // С помощью рекурсии - проверяем оба

  // ставим черного ферзя в ячейку [i][j]
  P[i][j] = 1;
  // рекурсивно вызываем функцию, со значением B-1 (осталось поставить на 1
  // ферзя меньше) и с номером следующей ячейки для расстановки s+1
  R = FillPole(P, B - 1, s + 1, R);

  // убираем ферзя из ячейки [i][j]
  P[i][j] = 0;
  // рекурсивно вызываем функцию, со значением B (кол-во ферзей осталось
  // неизменно) и с номером следующей ячейки для расстановки s+1
  if (uniqueCount < SIZE) {
    R = FillPole(P, B, s + 1, R);
  }

  return R;
}

int main() {
  struct timespec start, end;
  double elapsed;

  clock_gettime(CLOCK_MONOTONIC, &start);
  int pole[8][8]; // шахматное поле
  int R;          // количество найденных решений

  setlocale(LC_ALL, "RUS"); // для вывода кириллицы

  Clear(pole);                 // очистка шахматного поля
  R = FillPole(pole, 9, 0, 0); // рекурсивная фунция для расстановки ферзей
                               // printf("\n\nВсего найдено решений: %d \n", R);
  //  findUniqueSolutions();
  clock_gettime(CLOCK_MONOTONIC, &end);

  elapsed = (end.tv_sec - start.tv_sec);
  elapsed += (end.tv_nsec - start.tv_nsec) / 1e9;

  printf("Время выполнения: %.9f секунд\n", elapsed);
  system("pause"); // Делаем задержку перед выходом из программы
  return 0;
}
