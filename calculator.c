#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define PI 3.14159265358979323846

// Функция для очистки входного буфера
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Функция для показа помощи
void show_help() {
    printf("\n=== ТРИГОНОМЕТРИЧЕСКИЙ КАЛЬКУЛЯТОР (Вариант 11) ===\n\n");
    printf("Доступные операции:\n");
    printf("  arcsin - арксинус (число от -1 до 1)\n");
    printf("  arccos - арккосинус (число от -1 до 1)\n\n");
    printf("Режимы вывода:\n");
    printf("  degrees - результат в градусах\n");
    printf("  radians - результат в радианах\n\n");
}

// Функция перевода радиан в градусы
double to_degrees(double radians) {
    return radians * 180.0 / PI;
}

// Функция арксинуса
void do_arcsin(double number, char* mode) {
    if (number < -1.0 || number > 1.0) {
        printf("Ошибка: число должно быть от -1 до 1\n");
        return;
    }
    
    double result = asin(number);
    
    if (strcmp(mode, "radians") == 0) {
        printf("arcsin(%.2f) = %.4f радиан\n", number, result);
    } else {
        printf("arcsin(%.2f) = %.2f градусов\n", number, to_degrees(result));
    }
}

// Функция арккосинуса
void do_arccos(double number, char* mode) {
    if (number < -1.0 || number > 1.0) {
        printf("Ошибка: число должно быть от -1 до 1\n");
        return;
    }
    
    double result = acos(number);
    
    if (strcmp(mode, "radians") == 0) {
        printf("arccos(%.2f) = %.4f радиан\n", number, result);
    } else {
        printf("arccos(%.2f) = %.2f градусов\n", number, to_degrees(result));
    }
}

// Функция для получения числа от пользователя
double get_number() {
    double number;
    int valid_input = 0;
    
    while (!valid_input) {
        printf("Введите число: ");
        if (scanf("%lf", &number) == 1) {
            valid_input = 1;
        } else {
            printf("Ошибка: введите корректное число!\n");
            clear_input_buffer();
        }
    }
    clear_input_buffer();
    return number;
}

// Функция для выбора режима (градусы/радианы)
char* select_mode() {
    static char mode[10];
    int choice;
    
    printf("\nВыберите режим вывода:\n");
    printf("1. Градусы\n");
    printf("2. Радианы\n");
    printf("Ваш выбор (1-2): ");
    
    while (1) {
        if (scanf("%d", &choice) == 1) {
            if (choice == 1) {
                strcpy(mode, "degrees");
                break;
            } else if (choice == 2) {
                strcpy(mode, "radians");
                break;
            } else {
                printf("Ошибка: выберите 1 или 2: ");
            }
        } else {
            printf("Ошибка: введите число 1 или 2: ");
            clear_input_buffer();
        }
    }
    clear_input_buffer();
    return mode;
}

// Функция главного меню
void show_main_menu() {
    int choice;
    double number;
    char* mode;
    
    while (1) {
        printf("\n=== ГЛАВНОЕ МЕНЮ ===\n");
        printf("1. Вычислить арксинус (arcsin)\n");
        printf("2. Вычислить арккосинус (arccos)\n");
        printf("3. Показать справку\n");
        printf("4. Выйти из программы\n");
        printf("Ваш выбор (1-4): ");
        
        if (scanf("%d", &choice) == 1) {
            clear_input_buffer();
            
            switch (choice) {
                case 1:
                    printf("\n--- Вычисление арксинуса ---\n");
                    number = get_number();
                    mode = select_mode();
                    do_arcsin(number, mode);
                    break;
                    
                case 2:
                    printf("\n--- Вычисление арккосинуса ---\n");
                    number = get_number();
                    mode = select_mode();
                    do_arccos(number, mode);
                    break;
                    
                case 3:
                    show_help();
                    break;
                    
                case 4:
                    printf("Выход из программы. До свидания!\n");
                    return;
                    
                default:
                    printf("Ошибка: выберите число от 1 до 4!\n");
            }
        } else {
            printf("Ошибка: введите корректное число!\n");
            clear_input_buffer();
        }
        
        // Пауза перед показом меню снова
        printf("\nНажмите Enter для продолжения...");
        clear_input_buffer();
    }
}

// Функция для обработки командной строки (сохранена для обратной совместимости)
void process_command_line(int argc, char *argv[]) {
    char *operation = NULL;
    char *mode = "degrees";
    double number = 0;
    int number_provided = 0;
    
    // Обрабатываем параметры командной строки
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            operation = argv[i + 1];
            i++;
        } else if (strcmp(argv[i], "--operation") == 0 && i + 1 < argc) {
            operation = argv[i + 1];
            i++;
        } else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            mode = argv[i + 1];
            i++;
        } else if (strcmp(argv[i], "--mode") == 0 && i + 1 < argc) {
            mode = argv[i + 1];
            i++;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            show_help();
            return;
        } else {
            if (!number_provided) {
                number = atof(argv[i]);
                number_provided = 1;
            } else {
                printf("Ошибка: можно указать только одно число\n");
                return;
            }
        }
    }
    
    if (operation == NULL) {
        printf("Ошибка: не указана операция. Используйте -o OPERATION\n");
        return;
    }
    
    if (!number_provided) {
        printf("Ошибка: не указано число\n");
        return;
    }
    
    if (strcmp(mode, "degrees") != 0 && strcmp(mode, "radians") != 0) {
        printf("Ошибка: неизвестный режим '%s'\n", mode);
        printf("Доступные режимы: degrees, radians\n");
        return;
    }
    
    if (strcmp(operation, "arcsin") == 0) {
        do_arcsin(number, mode);
    } else if (strcmp(operation, "arccos") == 0) {
        do_arccos(number, mode);
    } else {
        printf("Ошибка: неизвестная операция '%s'\n", operation);
        printf("Доступные операции: arcsin, arccos\n");
    }
}

int main(int argc, char *argv[]) {
    // Если есть аргументы командной строки - используем старый интерфейс
    if (argc > 1) {
        process_command_line(argc, argv);
    } else {
        // Иначе показываем интерактивное меню
        printf("=== ДОБРО ПОЖАЛОВАТЬ В ТРИГОНОМЕТРИЧЕСКИЙ КАЛЬКУЛЯТОР ===\n");
        show_main_menu();
    }
    
    return 0;
}
