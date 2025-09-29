#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

// Функция для показа помощи
void show_help() {
    printf("=== ТРИГОНОМЕТРИЧЕСКИЙ КАЛЬКУЛЯТОР (Вариант 11) ===\n\n");
    printf("Как использовать:\n");
    printf("  calculator -o OPERATION ЧИСЛО [-m MODE]\n\n");
    printf("Доступные операции:\n");
    printf("  arcsin - арксинус (1 число от -1 до 1)\n");
    printf("  arccos - арккосинус (1 число от -1 до 1)\n\n");
    printf("Режимы (опционально):\n");
    printf("  -m degrees  - результат в градусах (по умолчанию)\n");
    printf("  -m radians  - результат в радианах\n\n");
    printf("Примеры:\n");
    printf("  calculator -o arcsin 0.5\n");
    printf("  calculator -o arccos 0.5 -m radians\n");
    printf("  calculator -o arcsin -0.5 -m degrees\n");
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
        printf("arcsin(%g) = %g радиан\n", number, result);
    } else {
        printf("arcsin(%g) = %g градусов\n", number, to_degrees(result));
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
        printf("arccos(%g) = %g радиан\n", number, result);
    } else {
        printf("arccos(%g) = %g градусов\n", number, to_degrees(result));
    }
}

int main(int argc, char *argv[]) {
    // Если запустили без параметров - показываем помощь
    if (argc == 1) {
        show_help();
        return 0;
    }
    
    char *operation = NULL;
    char *mode = "degrees";  // По умолчанию градусы
    double number = 0;
    int number_provided = 0;
    
    // Обрабатываем параметры командной строки
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            operation = argv[i + 1];
            i++;  // Пропускаем следующий аргумент
        } else if (strcmp(argv[i], "--operation") == 0 && i + 1 < argc) {
            operation = argv[i + 1];
            i++;  // Пропускаем следующий аргумент
        } else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            mode = argv[i + 1];
            i++;  // Пропускаем следующий аргумент
        } else if (strcmp(argv[i], "--mode") == 0 && i + 1 < argc) {
            mode = argv[i + 1];
            i++;  // Пропускаем следующий аргумент
        } else {
            // Это число
            if (!number_provided) {
                number = atof(argv[i]);
                number_provided = 1;
            } else {
                printf("Ошибка: можно указать только одно число\n");
                return 1;
            }
        }
    }
    
    // Проверяем что операция указана
    if (operation == NULL) {
        printf("Ошибка: не указана операция. Используйте -o OPERATION\n");
        return 1;
    }
    
    // Проверяем что число указано
    if (!number_provided) {
        printf("Ошибка: не указано число\n");
        return 1;
    }
    
    // Проверяем режим
    if (strcmp(mode, "degrees") != 0 && strcmp(mode, "radians") != 0) {
        printf("Ошибка: неизвестный режим '%s'\n", mode);
        printf("Доступные режимы: degrees, radians\n");
        return 1;
    }
    
    // Выполняем операцию
    if (strcmp(operation, "arcsin") == 0) {
        do_arcsin(number, mode);
    } else if (strcmp(operation, "arccos") == 0) {
        do_arccos(number, mode);
    } else {
        printf("Ошибка: неизвестная операция '%s'\n", operation);
        printf("Доступные операции: arcsin, arccos\n");
        return 1;
    }
    
    return 0;
}
