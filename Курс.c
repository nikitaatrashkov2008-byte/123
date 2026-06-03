#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <windows.h>

/* ==================== КОНСТАНТЫ ==================== */

#define MAX_FIO_LENGTH          50
#define MAX_CONTRACT_LENGTH     20
#define MAX_STAGE_LENGTH        30
#define MAX_LOGIN_LENGTH        30
#define MAX_PASSWORD_LENGTH     30
#define MAX_ROLE_LENGTH         15
#define MAX_RECORDS             100
#define MAX_USERS               50
#define FILE_USERS              "users.txt"
#define FILE_DEBTS              "debts.txt"
#define MENU_ITEMS_COUNT        6
#define ADMIN_MENU_ITEMS_COUNT  7

/* Сообщения для пользователя */
#define MSG_LOGIN_SUCCESS       "Вход выполнен успешно.\n"
#define MSG_LOGIN_FAIL          "Неверный логин или пароль.\n"
#define MSG_NO_USERS_FILE       "Файл пользователей не найден.\n"
#define MSG_NO_DEBTS_FILE       "Файл задолженностей не найден.\n"
#define MSG_RECORD_ADDED        "Запись успешно добавлена.\n"
#define MSG_RECORD_DELETED      "Запись успешно удалена.\n"
#define MSG_RECORD_UPDATED      "Запись успешно изменена.\n"
#define MSG_USER_ADDED          "Пользователь успешно добавлен.\n"
#define MSG_USER_DELETED        "Пользователь успешно удалён.\n"
#define MSG_USER_UPDATED        "Пользователь успешно изменён.\n"
#define MSG_NO_RECORDS          "Нет записей для отображения.\n"
#define MSG_NO_RESULTS          "Ничего не найдено по результатам поиска.\n"
#define MSG_INVALID_NUMBER      "Введено некорректное число.\n"
#define MSG_INDEX_OUT_OF_RANGE  "Номер записи выходит за пределы массива.\n"
#define MSG_CONFIRM_DELETE      "Вы действительно хотите удалить запись? (1 - да, 0 - нет): "
#define MSG_BACK                "Нажмите Enter для возврата в меню..."
#define MSG_DUPLICATE_FIO       "Найдены клиенты с одинаковыми ФИО:\n"
#define MSG_UNIQUE_CONTRACTS    "Все номера договоров уникальны.\n"
#define MSG_NON_UNIQUE_CONTRACTS "Обнаружены повторяющиеся номера договоров:\n"
#define MSG_ENTER_FIO           "Введите ФИО клиента: "
#define MSG_ENTER_CONTRACT      "Введите номер договора: "
#define MSG_ENTER_DEBT          "Введите сумму задолженности: "
#define MSG_ENTER_STAGE         "Введите этап взыскания: "
#define MSG_ENTER_DEADLINE      "Введите срок оплаты (ДД.ММ.ГГГГ): "
#define MSG_ENTER_LOGIN         "Введите логин: "
#define MSG_ENTER_PASSWORD      "Введите пароль: "
#define MSG_ENTER_ROLE          "Введите роль (admin/user): "
#define MSG_ENTER_RECORD_NUM    "Введите номер записи: "
#define MSG_ENTER_SEARCH_FIO    "Введите ФИО для поиска: "

/* ==================== СТРУКТУРЫ ==================== */

/* Структура учётной записи пользователя */
struct UserAccount {
    char login[MAX_LOGIN_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char role[MAX_ROLE_LENGTH];
};

/* Структура записи о задолженности клиента */
struct DebtRecord {
    char fio[MAX_FIO_LENGTH];
    char contract_number[MAX_CONTRACT_LENGTH];
    double debt_amount;
    char collection_stage[MAX_STAGE_LENGTH];
    char payment_deadline[MAX_STAGE_LENGTH];
};

/* ==================== ПРОТОТИПЫ ФУНКЦИЙ ==================== */

/* Авторизация и работа с пользователями */
bool isLoginUnique(const char *login, struct UserAccount users[], int count);
int  loadUsers(struct UserAccount users[]);
void saveUsers(struct UserAccount users[], int count);
bool authorizeUser(struct UserAccount users[], int userCount,
                   char *currentUser, char *currentRole);
void addUserRecord(struct UserAccount users[], int *userCount);
void deleteUserRecord(struct UserAccount users[], int *userCount);
void editUserRecord(struct UserAccount users[], int userCount);
void viewAllUsers(struct UserAccount users[], int userCount);

/* Работа с файлом задолженностей */
int  loadDebts(struct DebtRecord records[]);
void saveDebts(struct DebtRecord records[], int count);
 /* CRUD операции с записями */
void addDebtRecord(struct DebtRecord records[], int *recordCount);
void deleteDebtRecord(struct DebtRecord records[], int *recordCount);
void editDebtRecord(struct DebtRecord records[], int recordCount);
void viewAllDebts(struct DebtRecord records[], int recordCount);

/* Индивидуальные задания */
void findDuplicateFio(struct DebtRecord records[], int recordCount);
void checkContractUniqueness(struct DebtRecord records[], int recordCount);

/* Поиск и сортировка */
void searchByFio(struct DebtRecord records[], int recordCount);
void sortByDebtAmount(struct DebtRecord records[], int recordCount);

/* Утилиты */
void clearInputBuffer(void);
bool isPositiveNumber(const char *str);
void pressEnterToContinue(void);
void printDebtRecord(struct DebtRecord record, int index);

/* Меню */
void showAdminMenu(struct DebtRecord records[], int *recordCount,
                   struct UserAccount users[], int *userCount);
void showUserMenu(struct DebtRecord records[], int recordCount);

/* ==================== РЕАЛИЗАЦИЯ ФУНКЦИЙ ==================== */

/* Очищает буфер ввода */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* пропускаем символы */
    }
}

/* Проверяет, что строка содержит положительное число */
bool isPositiveNumber(const char *str)
{
    int i = 0;
    bool hasDigit = false;

    if (str[i] == '\0') {
        return false;
    }

    while (str[i] != '\0') {
        if (str[i] < '0'  str[i] > '9') {
            return false;
        }
        hasDigit = true;
        i++;
    }

    return hasDigit;
}

/* Ожидание нажатия Enter */
void pressEnterToContinue(void)
{
    printf("\n%s", MSG_BACK);
    clearInputBuffer();
    getchar();
}

/* Вывод одной записи о задолженности */
void printDebtRecord(struct DebtRecord record, int index)
{
    printf("%-4d | %-30s | %-15s | %-12.2f | %-20s | %-12s\n",
           index + 1,
           record.fio,
           record.contract_number,
           record.debt_amount,
           record.collection_stage,
           record.payment_deadline);
}

/* ==================== РАБОТА С ПОЛЬЗОВАТЕЛЯМИ ==================== */

/* Проверяет уникальность логина */
bool isLoginUnique(const char *login, struct UserAccount users[], int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(users[i].login, login) == 0) {
            return false;
        }
    }
    return true;
}

/* Загружает пользователей из файла */
int loadUsers(struct UserAccount users[])
{
    FILE *file;
    int count = 0;

    file = fopen(FILE_USERS, "r");
    if (file == NULL) {
        printf("%s", MSG_NO_USERS_FILE);
        return 0;
    }

    while (fscanf(file, "%s %s %s",
                  users[count].login,
                  users[count].password,
                  users[count].role) == 3) {
        count++;
        if (count >= MAX_USERS) {
            break;
        }
    }

    fclose(file);
    return count;
}

/* Сохраняет пользователей в файл */
void saveUsers(struct UserAccount users[], int count)
{
    FILE *file;
    int i;

    file = fopen(FILE_USERS, "w");
    if (file == NULL) {
        printf("Ошибка записи файла пользователей.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%s %s %s\n",
                users[i].login,
                users[i].password,
                users[i].role);
    }

    fclose(file);
}

/* Авторизация пользователя */
bool authorizeUser(struct UserAccount users[], int userCount,
                   char *currentUser, char *currentRole)
{
    char login[MAX_LOGIN_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int i;

    printf("\n=== АВТОРИЗАЦИЯ ===\n");
    printf("%s", MSG_ENTER_LOGIN);
    scanf("%s", login);
    printf("%s", MSG_ENTER_PASSWORD);
    scanf("%s", password);

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].login, login) == 0 &&
            strcmp(users[i].password, password) == 0) {
            strcpy(currentUser, users[i].login);
            strcpy(currentRole, users[i].role);
            prin
 tf("%s", MSG_LOGIN_SUCCESS);
            return true;
        }
    }

    printf("%s", MSG_LOGIN_FAIL);
    return false;
}

/* Добавление нового пользователя (администратор) */
void addUserRecord(struct UserAccount users[], int *userCount)
{
    struct UserAccount newUser;

    if (*userCount >= MAX_USERS) {
        printf("Достигнуто максимальное количество пользователей.\n");
        return;
    }

    printf("\n=== ДОБАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯ ===\n");
    printf("%s", MSG_ENTER_LOGIN);
    scanf("%s", newUser.login);

    if (!isLoginUnique(newUser.login, users, *userCount)) {
        printf("Пользователь с таким логином уже существует.\n");
        return;
    }

    printf("%s", MSG_ENTER_PASSWORD);
    scanf("%s", newUser.password);
    printf("%s", MSG_ENTER_ROLE);
    scanf("%s", newUser.role);

    users[*userCount] = newUser;
    (*userCount)++;
    saveUsers(users, *userCount);
    printf("%s", MSG_USER_ADDED);
}

/* Удаление пользователя (администратор) */
void deleteUserRecord(struct UserAccount users[], int *userCount)
{
    char login[MAX_LOGIN_LENGTH];
    int i, foundIndex = -1;
    int confirm;

    printf("\n=== УДАЛЕНИЕ ПОЛЬЗОВАТЕЛЯ ===\n");
    printf("%s", MSG_ENTER_LOGIN);
    scanf("%s", login);

    for (i = 0; i < *userCount; i++) {
        if (strcmp(users[i].login, login) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Пользователь не найден.\n");
        return;
    }

    printf("%s", MSG_CONFIRM_DELETE);
    scanf("%d", &confirm);

    if (confirm == 1) {
        for (i = foundIndex; i < *userCount - 1; i++) {
            users[i] = users[i + 1];
        }
        (*userCount)--;
        saveUsers(users, *userCount);
        printf("%s", MSG_USER_DELETED);
    }
}

/* Редактирование пользователя (администратор) */
void editUserRecord(struct UserAccount users[], int userCount)
{
    char login[MAX_LOGIN_LENGTH];
    int i, foundIndex = -1;

    printf("\n=== РЕДАКТИРОВАНИЕ ПОЛЬЗОВАТЕЛЯ ===\n");
    printf("%s", MSG_ENTER_LOGIN);
    scanf("%s", login);

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].login, login) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Пользователь не найден.\n");
        return;
    }

    printf("Новый пароль: ");
    scanf("%s", users[foundIndex].password);
    printf("Новая роль: ");
    scanf("%s", users[foundIndex].role);

    saveUsers(users, userCount);
    printf("%s", MSG_USER_UPDATED);
}

/* Просмотр всех пользователей (администратор) */
void viewAllUsers(struct UserAccount users[], int userCount)
{
    int i;

    printf("\n=== СПИСОК ПОЛЬЗОВАТЕЛЕЙ ===\n");
    printf("%-4s | %-20s | %-20s | %-10s\n",
           "№", "Логин", "Пароль", "Роль");

    if (userCount == 0) {
        printf("Список пуст.\n");
        return;
    }

    for (i = 0; i < userCount; i++) {
        printf("%-4d | %-20s | %-20s | %-10s\n",
               i + 1,
               users[i].login,
               users[i].password,
               users[i].role);
    }
}

/* ==================== РАБОТА С ЗАДОЛЖЕННОСТЯМИ ==================== */

/* Загружает записи о задолженностях из файла */
int loadDebts(struct DebtRecord records[])
{
    FILE *file;
    int count = 0;

    file = fopen(FILE_DEBTS, "r");
    if (file == NULL) {
        printf("%s", MSG_NO_DEBTS_FILE);
        return 0;
    }

    while (fscanf(file,
                  "%49[^|]|%19[^|]|%lf|%29[^|]|%29[^\n]\n",
                  records[count].fio,
                  records[count].contract_number,
                  &records[count].debt_amount,
                  records[count].collection_stage,
                  records[count].payment_deadline) == 5) {
        /* Убираем пробелы в начале полей */
        char *p = records[count].fio;
        while (*p == ' ') p++;
        memmove(records[count].fio, p, strlen(p) + 1);

        count++;
        if (count >= MAX_RECORDS) {
            break;
        }
    }

    fclose(file);
    return count;
}
 /* Сохраняет записи о задолженностях в файл */
void saveDebts(struct DebtRecord records[], int count)
{
    FILE *file;
    int i;

    file = fopen(FILE_DEBTS, "w");
    if (file == NULL) {
        printf("Ошибка записи файла задолженностей.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%s|%s|%.2f|%s|%s\n",
                records[i].fio,
                records[i].contract_number,
                records[i].debt_amount,
                records[i].collection_stage,
                records[i].payment_deadline);
    }

    fclose(file);
}

/* Добавление новой записи о задолженности */
void addDebtRecord(struct DebtRecord records[], int *recordCount)
{
    char amountStr[20];

    if (*recordCount >= MAX_RECORDS) {
        printf("Достигнуто максимальное количество записей.\n");
        return;
    }

    printf("\n=== ДОБАВЛЕНИЕ ЗАПИСИ ===\n");
    printf("%s", MSG_ENTER_FIO);
    clearInputBuffer();
    fgets(records[*recordCount].fio, MAX_FIO_LENGTH, stdin);
    records[*recordCount].fio[strcspn(
        records[*recordCount].fio, "\n")] = '\0';

    printf("%s", MSG_ENTER_CONTRACT);
    scanf("%s", records[*recordCount].contract_number);

    printf("%s", MSG_ENTER_DEBT);
    scanf("%s", amountStr);

    if (!isPositiveNumber(amountStr)) {
        printf("%s", MSG_INVALID_NUMBER);
        return;
    }

    records[*recordCount].debt_amount = atof(amountStr);
    clearInputBuffer();

    printf("%s", MSG_ENTER_STAGE);
    fgets(records[*recordCount].collection_stage,
          MAX_STAGE_LENGTH, stdin);
    records[*recordCount].collection_stage[strcspn(
        records[*recordCount].collection_stage, "\n")] = '\0';

    printf("%s", MSG_ENTER_DEADLINE);
    fgets(records[*recordCount].payment_deadline,
          MAX_STAGE_LENGTH, stdin);
    records[*recordCount].payment_deadline[strcspn(
        records[*recordCount].payment_deadline, "\n")] = '\0';

    (*recordCount)++;
    saveDebts(records, *recordCount);
    printf("%s", MSG_RECORD_ADDED);
}

/* Удаление записи о задолженности */
void deleteDebtRecord(struct DebtRecord records[], int *recordCount)
{
    int recordNum, confirm, i;

    printf("\n=== УДАЛЕНИЕ ЗАПИСИ ===\n");
    printf("%s", MSG_ENTER_RECORD_NUM);

    if (scanf("%d", &recordNum) != 1) {
        printf("%s", MSG_INVALID_NUMBER);
        clearInputBuffer();
        return;
    }

    if (recordNum < 1  recordNum > *recordCount) {
        printf("%s", MSG_INDEX_OUT_OF_RANGE);
        return;
    }

    printf("%s", MSG_CONFIRM_DELETE);
    scanf("%d", &confirm);

    if (confirm == 1) {
        for (i = recordNum - 1; i < *recordCount - 1; i++) {
            records[i] = records[i + 1];
        }
        (*recordCount)--;
        saveDebts(records, *recordCount);
        printf("%s", MSG_RECORD_DELETED);
    }
}

/* Редактирование записи о задолженности */
void editDebtRecord(struct DebtRecord records[], int recordCount)
{
    int recordNum;
    char amountStr[20];

    printf("\n=== РЕДАКТИРОВАНИЕ ЗАПИСИ ===\n");
    printf("%s", MSG_ENTER_RECORD_NUM);

    if (scanf("%d", &recordNum) != 1) {
        printf("%s", MSG_INVALID_NUMBER);
        clearInputBuffer();
        return;
    }

    if (recordNum < 1 || recordNum > recordCount) {
        printf("%s", MSG_INDEX_OUT_OF_RANGE);
        return;
    }

    recordNum--;

    printf("Новое ФИО: ");
    clearInputBuffer();
    fgets(records[recordNum].fio, MAX_FIO_LENGTH, stdin);
    records[recordNum].fio[strcspn(
        records[recordNum].fio, "\n")] = '\0';

    printf("Новый номер договора: ");
    scanf("%s", records[recordNum].contract_number);

    printf("Новая сумма задолженности: ");
    scanf("%s", amountStr);

    if (!isPositiveNumber(amountStr)) {
        printf("%s", MSG_INVALID_NUMBER);
        clearInputBuffer();
        return;
    }

    records[recordNum].debt_amount = atof(amountStr);
    clearInputBuffer();
 printf("Новый этап взыскания: ");
    fgets(records[recordNum].collection_stage,
          MAX_STAGE_LENGTH, stdin);
    records[recordNum].collection_stage[strcspn(
        records[recordNum].collection_stage, "\n")] = '\0';

    printf("Новый срок оплаты: ");
    fgets(records[recordNum].payment_deadline,
          MAX_STAGE_LENGTH, stdin);
    records[recordNum].payment_deadline[strcspn(
        records[recordNum].payment_deadline, "\n")] = '\0';

    saveDebts(records, recordCount);
    printf("%s", MSG_RECORD_UPDATED);
}

/* Просмотр всех записей о задолженностях */
void viewAllDebts(struct DebtRecord records[], int recordCount)
{
    int i;

    printf("\n=== СПИСОК ЗАДОЛЖЕННОСТЕЙ ===\n");
    printf("%-4s | %-30s | %-15s | %-12s | %-20s | %-12s\n",
           "№", "ФИО клиента", "Номер договора",
           "Сумма долга", "Этап взыскания", "Срок оплаты");

    if (recordCount == 0) {
        printf("%s", MSG_NO_RECORDS);
        return;
    }

    for (i = 0; i < recordCount; i++) {
        printDebtRecord(records[i], i);
    }
}

/* ==================== ИНДИВИДУАЛЬНЫЕ ЗАДАНИЯ ==================== */

/* Задание 1: Найти клиентов с одинаковыми ФИО */
void findDuplicateFio(struct DebtRecord records[], int recordCount)
{
    int i, j;
    bool found = false;
    bool *printed;

    printf("\n=== ЗАДАНИЕ 1: Клиенты с одинаковыми ФИО ===\n");

    if (recordCount == 0) {
        printf("%s", MSG_NO_RECORDS);
        return;
    }

    printed = (bool *)calloc(recordCount, sizeof(bool));
    if (printed == NULL) {
        printf("Ошибка выделения памяти.\n");
        return;
    }

    printf("%s", MSG_DUPLICATE_FIO);

    for (i = 0; i < recordCount; i++) {
        if (printed[i]) {
            continue;
        }
        for (j = i + 1; j < recordCount; j++) {
            if (strcmp(records[i].fio, records[j].fio) == 0) {
                if (!printed[i]) {
                    printDebtRecord(records[i], i);
                    printed[i] = true;
                }
                printDebtRecord(records[j], j);
                printed[j] = true;
                found = true;
            }
        }
    }

    if (!found) {
        printf("Клиентов с одинаковыми ФИО не найдено.\n");
    }

    free(printed);
}

/* Задание 2: Проверить уникальность номеров договоров */
void checkContractUniqueness(struct DebtRecord records[], int recordCount)
{
    int i, j;
    bool foundDuplicate = false;
    bool *printed;

    printf("\n=== ЗАДАНИЕ 2: Проверка уникальности договоров ===\n");

    if (recordCount == 0) {
        printf("%s", MSG_NO_RECORDS);
        return;
    }

    printed = (bool *)calloc(recordCount, sizeof(bool));
    if (printed == NULL) {
        printf("Ошибка выделения памяти.\n");
        return;
    }

    for (i = 0; i < recordCount; i++) {
        if (printed[i]) {
            continue;
        }
        for (j = i + 1; j < recordCount; j++) {
            if (strcmp(records[i].contract_number,
                       records[j].contract_number) == 0) {
                if (!printed[i]) {
                    printf("Договор %s:\n",
                           records[i].contract_number);
                    printDebtRecord(records[i], i);
                    printed[i] = true;
                }
                printDebtRecord(records[j], j);
                printed[j] = true;
                foundDuplicate = true;
            }
        }
    }

    if (foundDuplicate) {
        printf("\n%s", MSG_NON_UNIQUE_CONTRACTS);
    } else {
        printf("%s", MSG_UNIQUE_CONTRACTS);
    }

    free(printed);
}

/* ==================== ПОИСК И СОРТИРОВКА ==================== */

/* Поиск записей по ФИО */
void searchByFio(struct DebtRecord records[], int recordCount)
{
    char searchFio[MAX_FIO_LENGTH];
    int i;
    bool found = false;

    printf("\n=== ПОИСК ПО ФИО ===\n");
    printf("%s", MSG_ENTER_SEARCH_FIO);
    clearInputBuffer();
    fgets(searchFio, MAX_FIO_LENGTH, stdin);
    searchFio[strcspn(searchFio, "\n")] = '\0';
printf("\nРезультаты поиска:\n");
    printf("%-4s | %-30s | %-15s | %-12s | %-20s | %-12s\n",
           "№", "ФИО клиента", "Номер договора",
           "Сумма долга", "Этап взыскания", "Срок оплаты");

    for (i = 0; i < recordCount; i++) {
        if (strstr(records[i].fio, searchFio) != NULL) {
            printDebtRecord(records[i], i);
            found = true;
        }
    }

    if (!found) {
        printf("%s", MSG_NO_RESULTS);
    }
}

/* Сортировка записей по сумме задолженности (по убыванию) */
void sortByDebtAmount(struct DebtRecord records[], int recordCount)
{
    int i, j;
    struct DebtRecord temp;

    printf("\n=== СОРТИРОВКА ПО СУММЕ ЗАДОЛЖЕННОСТИ ===\n");

    if (recordCount == 0) {
        printf("%s", MSG_NO_RECORDS);
        return;
    }

    /* Сортировка пузырьком по убыванию */
    for (i = 0; i < recordCount - 1; i++) {
        for (j = 0; j < recordCount - 1 - i; j++) {
            if (records[j].debt_amount < records[j + 1].debt_amount) {
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }

    printf("Записи отсортированы по убыванию суммы задолженности:\n");
    printf("%-4s | %-30s | %-15s | %-12s | %-20s | %-12s\n",
           "№", "ФИО клиента", "Номер договора",
           "Сумма долга", "Этап взыскания", "Срок оплаты");

    for (i = 0; i < recordCount; i++) {
        printDebtRecord(records[i], i);
    }

    saveDebts(records, recordCount);
    printf("\nРезультат сохранён в файл.\n");
}

/* ==================== МЕНЮ ==================== */

/* Меню администратора */
void showAdminMenu(struct DebtRecord records[], int *recordCount,
                   struct UserAccount users[], int *userCount)
{
    int choice;
    bool exitFlag = false;

    while (!exitFlag) {
        printf("\n========== МЕНЮ АДМИНИСТРАТОРА ==========\n");
        printf("1. Просмотр всех учётных записей\n");
        printf("2. Добавление новой учётной записи\n");
        printf("3. Редактирование учётной записи\n");
        printf("4. Удаление учётной записи\n");
        printf("5. Просмотр всех данных\n");
        printf("6. Добавление новой записи\n");
        printf("7. Редактирование записи\n");
        printf("8. Удаление записи\n");
        printf("9. Выполнение индивидуального задания\n");
        printf("10. Поиск данных\n");
        printf("11. Сортировка данных\n");
        printf("0. Выход\n");
        printf("==========================================\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) {
            printf("%s", MSG_INVALID_NUMBER);
            clearInputBuffer();
            continue;
        }
switch (choice) {
            case 1:
                viewAllUsers(users, *userCount);
                pressEnterToContinue();
                break;
            case 2:
                addUserRecord(users, userCount);
                pressEnterToContinue();
                break;
            case 3:
                editUserRecord(users, *userCount);
                pressEnterToContinue();
                break;
            case 4:
                deleteUserRecord(users, userCount);
                pressEnterToContinue();
                break;
            case 5:
                viewAllDebts(records, *recordCount);
                pressEnterToContinue();
                break;
            case 6:
                addDebtRecord(records, recordCount);
                pressEnterToContinue();
                break;
            case 7:
                editDebtRecord(records, *recordCount);
                pressEnterToContinue();
                break;
            case 8:
                deleteDebtRecord(records, recordCount);
                pressEnterToContinue();
                break;
            case 9:
                findDuplicateFio(records, *recordCount);
                checkContractUniqueness(records, *recordCount);
                pressEnterToContinue();
                break;
            case 10:
                searchByFio(records, *recordCount);
                pressEnterToContinue();
                break;
            case 11:
                sortByDebtAmount(records, *recordCount);
                pressEnterToContinue();
                break;
            case 0:
                exitFlag = true;
                break;
            default:
                printf("Неверный пункт меню.\n");
                break;
        }
    }
}

/* Меню пользователя */
void showUserMenu(struct DebtRecord records[], int recordCount)
{
    int choice;
    bool exitFlag = false;

    while (!exitFlag) {
        printf("\n========== МЕНЮ ПОЛЬЗОВАТЕЛЯ ==========\n");
        printf("1. Просмотр всех данных\n");
        printf("2. Выполнение индивидуального задания\n");
        printf("3. Поиск данных\n");
        printf("4. Сортировка данных\n");
        printf("0. Выход\n");
        printf("========================================\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) {
            printf("%s", MSG_INVALID_NUMBER);
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                viewAllDebts(records, recordCount);
                pressEnterToContinue();
                break;
            case 2:
                findDuplicateFio(records, recordCount);
                checkContractUniqueness(records, recordCount);
                pressEnterToContinue();
                break;
            case 3:
                searchByFio(records, recordCount);
                pressEnterToContinue();
                break;
            case 4:
                /* Пользователь не может сохранять изменения */
                printf("\nСортировка (без сохранения в файл):\n");
                {
                    int i, j;
                    struct DebtRecord temp;
                    struct DebtRecord *sortedRecords;

                    sortedRecords = (struct DebtRecord *)malloc(
                        recordCount * sizeof(struct DebtRecord));
                    if (sortedRecords == NULL) {
                        printf("Ошибка выделения памяти.\n");
                        break;
                    }

                    for (i = 0; i < recordCount; i++) {
                        sortedRecords[i] = records[i];
                    }
for (i = 0; i < recordCount - 1; i++) {
                        for (j = 0; j < recordCount - 1 - i; j++) {
                            if (sortedRecords[j].debt_amount <
                                sortedRecords[j + 1].debt_amount) {
                                temp = sortedRecords[j];
                                sortedRecords[j] = sortedRecords[j + 1];
                                sortedRecords[j + 1] = temp;
                            }
                        }
                    }

                    printf("%-4s | %-30s | %-15s | %-12s | %-20s | %-12s\n",
                           "№", "ФИО клиента", "Номер договора",
                           "Сумма долга", "Этап взыскания", "Срок оплаты");
                    for (i = 0; i < recordCount; i++) {
                        printDebtRecord(sortedRecords[i], i);
                    }

                    free(sortedRecords);
                }
                pressEnterToContinue();
                break;
            case 0:
                exitFlag = true;
                break;
            default:
                printf("Неверный пункт меню.\n");
                break;
        }
    }
}

/* ==================== ГЛАВНАЯ ФУНКЦИЯ ==================== */

int main(void)
{
	SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    struct UserAccount users[MAX_USERS];
    struct DebtRecord records[MAX_RECORDS];
    int userCount;
    int recordCount;
    char currentUser[MAX_LOGIN_LENGTH];
    char currentRole[MAX_ROLE_LENGTH];
    bool authorized = false;

    printf("=== Приложение для базы данных задолженностей клиентов ===\n");

    /* Загрузка данных */
    userCount = loadUsers(users);
    recordCount = loadDebts(records);

    /* Цикл авторизации */
    while (!authorized) {
        authorized = authorizeUser(users, userCount,
                                   currentUser, currentRole);
        if (!authorized) {
            printf("Повторите попытку или завершите работу (Ctrl+C).\n");
        }
    }

    /* Переход к соответствующему меню */
    if (strcmp(currentRole, "admin") == 0) {
        showAdminMenu(records, &recordCount, users, &userCount);
    } else {
        showUserMenu(records, recordCount);
    }

    printf("\nРабота программы завершена. До свидания!\n");

    return 0;
}