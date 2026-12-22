# Лабораторная работа №3
**Дисциплина:** Программирование. Язык СИ  
**Тема:** Объединения и перечисления


## Задача 1: указатель на объединение

### Постановка задачи
Написать программу, которая использует указатель на объединение (union). Создать и проинициализировать переменные в объединении через указатель, затем вывести их значения на экран.

### Математическая модель
Объединение `union` — это тип данных, в котором все поля разделяют одну и ту же область памяти. Размер объединения равен размеру наибольшего поля. При записи в одно поле предыдущее значение теряется.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| data | union Data | Переменная объединения |
| ptr | union Data * | Указатель на объединение |
| i, f, c | int, float, char | Поля объединения |

### Код программы
```c
#include <stdio.h>

union Data 
{
    int i;
    float f;
    char c;
};

int main(void) 
{
    union Data data;
    union Data *ptr = &data;

    ptr->i = 42;
    printf("i = %d\n", ptr->i);

    ptr->f = 3.14f;
    printf("f = %f\n", ptr->f);

    ptr->c = 'A';
    printf("c = %c\n", ptr->c);

    printf("sizeof(union Data) = %lu\n", sizeof(union Data));

    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task1](screenshots/task1.png)


## Задача 2: побайтовая распечатка числа

### Постановка задачи
Написать программу, которая использует объединение (union) для побайтовой распечатки значения переменной типа unsigned long. Каждый байт должен быть выведен отдельно через указатель на char.

### Математическая модель
Объединение позволяет интерпретировать одну и ту же область памяти как `unsigned long` и как массив `unsigned char`. Порядок байт зависит от архитектуры: на x86/x64 используется little-endian (младший байт по младшему адресу).

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| b | union Bytes | Переменная объединения |
| value | unsigned long | Число для распечатки |
| bytes | unsigned char[] | Массив байт |
| i | int | Счётчик цикла |

### Код программы
```c
#include <stdio.h>

union Bytes 
{
    unsigned long value;
    unsigned char bytes[sizeof(unsigned long)];
};

int main(void) 
{
    union Bytes b;
    b.value = 0x12345678;

    printf("Value: 0x%lX\n", b.value);
    printf("Bytes:\n");
    for (int i = 0; i < sizeof(unsigned long); i++) 
    {
        printf("Byte %d: 0x%02X\n", i, b.bytes[i]);
    }

    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task2](screenshots/task2.png)

## Задача 3: перечисление дней недели

### Постановка задачи
Создать перечислимый тип данных (enum) для семи дней недели. Реализовать программу, которая выводит на экран значения каждого дня недели как целое число.

### Математическая модель
Перечисление `enum` — это набор именованных целочисленных констант. По умолчанию первый элемент получает значение 0, каждый следующий — на 1 больше.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| Monday...Sunday | enum WeekDay | Дни недели (0–6) |

### Код программы
```c
#include <stdio.h>

enum WeekDay 
{
    Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday
};

int main(void) 
{
    printf("Monday: %d\n", Monday);
    printf("Tuesday: %d\n", Tuesday);
    printf("Wednesday: %d\n", Wednesday);
    printf("Thursday: %d\n", Thursday);
    printf("Friday: %d\n", Friday);
    printf("Saturday: %d\n", Saturday);
    printf("Sunday: %d\n", Sunday);

    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task3](screenshots/task3.png)


## Задача 4: размеченное объединение

### Постановка задачи
Создать размеченное объединение (union), которое заключено в структуру. Структура должна также содержать перечисление (enum), служащее индикатором того, какой тип данных хранится в объединении. Создать динамический массив таких структур и реализовать функцию для распечатки их содержимого.

### Математическая модель
Размеченное объединение (tagged union) — это структура, содержащая поле-индикатор типа (enum) и объединение. Индикатор показывает, какое поле union активно в данный момент. Динамический массив создаётся через `malloc`.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| type | enum DataType | Индикатор типа (INT, FLOAT, CHAR) |
| value | union DataValue | Объединение для хранения значения |
| arr | struct TaggedData | Динамический массив структур |
| n | int | Количество элементов |

### Код программы
```c
#include <stdio.h>
#include <stdlib.h>

enum DataType { INT, FLOAT, CHAR};

union DataValue 
{
    int i;
    float f;
    char c;
};

struct TaggedData 
{
    enum DataType type;
    union DataValue value;
};

void print_data(struct TaggedData *arr, int n) 
{
    for (int i = 0; i < n; i++) 
    {
        printf("Element %d: ", i);
        switch (arr[i].type) 
        {
            case INT:
                printf("int = %d\n", arr[i].value.i);
                break;
            case FLOAT:
                printf("float = %f\n", arr[i].value.f);
                break;
            case CHAR:
                printf("char = %c\n", arr[i].value.c);
                break;
        }
    }
}

int main(void) 
{
    int n;
    printf("How many elements? ");
    scanf("%d", &n);

    struct TaggedData *arr = malloc(n * sizeof(struct TaggedData));

    for (int i = 0; i < n; i++) 
    {
        int type;
        printf("Element %d type (0=int, 1=float, 2=char): ", i);
        scanf("%d", &type);
        arr[i].type = type;

        if (type == INT) 
        {
            printf("Value (int): ");
            scanf("%d", &arr[i].value.i);
        }
         else if (type == FLOAT) 
        {
            printf("Value (float): ");
            scanf("%f", &arr[i].value.f);
        } 
        else if (type == CHAR) 
        {
            printf("Value (char): ");
            scanf(" %c", &arr[i].value.c);
        }
    }

    printf("\nData:\n");
    print_data(arr, n);
    free(arr);
    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task4](screenshots/task4.png)


## Задача 5: ввод и хранение данных о студентах

### Постановка задачи
Создать структуру, в которой используется объединение для хранения различных типов данных: отдельное поле для имени студента и отдельное поле — целое число для его возраста либо строка его возраста словами. Реализовать программу для динамического ввода данных о студентах и вывода их на экран.

### Математическая модель
Структура `Student` содержит имя (`char[]`), флаг типа возраста (`use_words`) и объединение `Age`, которое хранит либо число (`years`), либо строку (`words`). Флаг определяет, какое поле union активно.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| name | char[50] | Имя студента |
| use_words | int | Флаг типа возраста (1=число, 2=слова) |
| age | union Age | Объединение для возраста |
| arr | struct Student | Динамический массив студентов |
| n | int | Количество студентов |

### Код программы
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

union Age 
{
    int years;
    char words[50];
};

struct Student 
{
    char name[50];
    int use_words;
    union Age age;
};

void print_data(struct Student *arr, int n) 
{
    int i;
    for (i = 0; i < n; i++) 
    {
        printf("Name: %s, ", arr[i].name);
        if (arr[i].use_words == 1) 
        {
            printf("Age: %d years\n", arr[i].age.years);
        } 
        else 
        {
            printf("Age: %s\n", arr[i].age.words);
        }
    }
}

int main(void) 
{
    int n, i, type;
    struct Student *arr;

    printf("How many students? ");
    scanf("%d", &n);
    getchar();

    arr = (struct Student *) malloc(n * sizeof(struct Student));

    for (i = 0; i < n; i++) 
    {
        printf("\nStudent %d:\n", i + 1);
        printf("Name: ");
        fgets(arr[i].name, 50, stdin);
        arr[i].name[strcspn(arr[i].name, "\n")] = 0;

        printf("Age type (1=number, 2=words): ");
        scanf("%d", &type);
        getchar();
        arr[i].use_words = type;

        if (type == 1) 
        {
            printf("Age (number): ");
            scanf("%d", &arr[i].age.years);
            getchar();
        } 
        else 
        {
            printf("Age (words): ");
            fgets(arr[i].age.words, 50, stdin);
            arr[i].age.words[strcspn(arr[i].age.words, "\n")] = 0;
        }
    }
    printf("\n--- Students ---\n");
    print_data(arr, n);

    free(arr);
    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task5](screenshots/task5.png)

---

## Задача 6: управление состояниями системы через enum

### Постановка задачи
Использовать перечисление (enum) для управления состояниями некоторой условной системы (старт, стоп, пауза). Написать программу, которая изменяет состояние системы и выводит текущее состояние на экран.

### Математическая модель
Перечисление `State` задаёт три состояния: `STOP = 0`, `START = 1`, `PAUSE = 2`. Переменная `current` хранит текущее состояние. Цикл `while(1)` позволяет менять состояние до выбора выхода.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| current | enum State | Текущее состояние системы |
| choice | int | Выбор пользователя |
| s | enum State | Аргумент функции print_state |

### Код программы
```c
#include <stdio.h>

enum State { STOP, START, PAUSE};

void print_state(enum State s) 
{
    switch (s) 
    {
        case STOP:
            printf("State: STOP\n");
            break;
        case START:
            printf("State: START\n");
            break;
        case PAUSE:
            printf("State: PAUSE\n");
            break;
    }
}

int main(void) 
{
    enum State current = STOP;
    int choice;

    printf("Initial state:\n");
    print_state(current);

    while (1) 
    {
        printf("\nChange state (0=STOP, 1=START, 2=PAUSE, 3=exit): ");
        scanf("%d", &choice);
        getchar();

        if (choice == 3) 
        {
            break;
        }

        if (choice == 0 || choice == 1 || choice == 2) 
        {
            current = (enum State)choice;
            print_state(current);
        } 
        else 
        {
            printf("Invalid choice\n");
        }
    }
    printf("\nFinal state:\n");
    print_state(current);
    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task6](screenshots/task6.png)

---

## Задача 7: оптимизация памяти для хранения данных о температуре и влажности

### Постановка задачи
Создать структуру с битовыми полями для хранения показаний температуры (в градусах Цельсия) и влажности (в процентах). Реализовать ввод данных с клавиатуры и их корректное хранение в структуре с минимальным потреблением памяти.

### Математическая модель
Битовые поля позволяют задать точное количество бит для каждого поля:
- `temperature : 7` — 7 бит со знаком дают диапазон −64…+63, хватает для −50…+50.
- `humidity : 7` — 7 бит без знака дают 0…127, хватает для 0…100.

Без битовых полей два поля `int` заняли бы 8 байт. С битовыми полями оба упакованы в один `int` = 4 байта.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| temperature | int : 7 | Температура (−50…+50) |
| humidity | unsigned int : 7 | Влажность (0…100%) |
| w | struct Weather | Переменная структуры |
| t, h | int, unsigned int | Временные переменные для ввода |

### Код программы
```c
#include <stdio.h>

struct Weather 
{
    int temperature : 7;
    unsigned int humidity : 7;
};

int main(void) 
{
    struct Weather w;
    int t;
    unsigned int h;

    printf("Temperature (-50 to 50): ");
    scanf("%d", &t);
    if (t < -50 || t > 50) 
    {
        printf("Out of range\n");
        return 1;
    }
    w.temperature = t;

    printf("Humidity (0 to 100): ");
    scanf("%u", &h);
    if (h > 100) 
    {
        printf("Out of range\n");
        return 1;
    }
    w.humidity = h;

    printf("Stored temperature: %d\n", w.temperature);
    printf("Stored humidity: %u\n", w.humidity);
    printf("sizeof(struct Weather) = %lu\n", sizeof(struct Weather));

    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task7](screenshots/task7.png)


## Задача 8: ввод и вывод через enum и union

### Постановка задачи
Создать программу, которая позволяет пользователю вводить и выводить информацию с различными типами данных через перечисления и объединения. Пользователь может выбрать ввод данных как числа или строки, и программа корректно сохранит и отобразит эти данные.

### Математическая модель
Структура `Entry` содержит поле-индикатор типа (`enum DataType`) и объединение `Data`, которое может хранить `int`, `float` или строку. Пользователь выбирает тип, программа сохраняет значение в соответствующее поле union и выводит через `switch`.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| type | enum DataType | Индикатор типа (INT, FLOAT, STRING) |
| value | union Data | Объединение для хранения значения |
| e | struct Entry | Переменная структуры |
| i, f, s | int, float, char[] | Поля объединения |

### Код программы
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum DataType { INT, FLOAT, STRING };

union Data 
{
    int i;
    float f;
    char s[50];
};

struct Entry 
{
    enum DataType type;
    union Data value;
};

void print_entry(struct Entry *e) 
{
    switch (e->type) 
    {
        case INT:
            printf("int = %d\n", e->value.i);
            break;
        case FLOAT:
            printf("float = %f\n", e->value.f);
            break;
        case STRING:
            printf("string = %s\n", e->value.s);
            break;
    }
}

int main(void) 
{
    struct Entry e;
    int type;
    printf("Choose type (0=int, 1=float, 2=string): ");
    scanf("%d", &type);
    getchar();

    if (type < 0 || type > 2) 
    {
        printf("Invalid type\n");
        return 1;
    }

    e.type = (enum DataType)type;

    if (type == INT)
    {
        printf("Enter int value: ");
        scanf("%d", &e.value.i);
    } 
    else if (type == FLOAT) 
    {
        printf("Enter float value: ");
        scanf("%f", &e.value.f);
    } 
    else 
    {
        printf("Enter string value: ");
        fgets(e.value.s, 50, stdin);
        e.value.s[strcspn(e.value.s, "\n")] = 0;
    }
    printf("Stored value: ");
    print_entry(&e);
    return 0;
}
```
### Результаты выполненной работы
![Вывод программы task8](screenshots/task8.png)

## Информация о студенте
**Клименко Александра**, 1 курс, группа **ПОО-26**
