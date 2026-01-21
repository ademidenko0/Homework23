#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>


typedef struct {
    char lastName[30];
    char firstName[30];
    char middleName[30];
    char position[30];
    float salary;
    int birthDay;
    int birthMonth;
    int birthYear;
} employee;

typedef struct Node {
    employee data;
    struct Node* next;
} Node;


Node* create_node(employee emp);
void push_back(Node** head, employee emp);
void input_employee(employee* e);
void print_employee(employee e);
void print_list(Node* head);
Node* search_lastname(Node* head, const char* lastname);
void split_list(Node* source, Node** front, Node** back);
Node* merge(Node* a, Node* b);
void merge_sort(Node** head);
void free_list(Node* head);


Node* create_node(employee emp) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) return NULL;
    node->data = emp;
    node->next = NULL;
    return node;
}

void push_back(Node** head, employee emp) {
    Node* node = create_node(emp);
    if (*head == NULL) {
        *head = node;
        return;
    }
    Node* cur = *head;
    while (cur->next)
        cur = cur->next;
    cur->next = node;
}

void input_employee(employee* e) {
    printf("Фамилия: ");
    scanf("%s", e->lastName);
    printf("Имя: ");
    scanf("%s", e->firstName);
    printf("Отчество: ");
    scanf("%s", e->middleName);
    printf("Должность: ");
    scanf("%s", e->position);
    printf("Зарплата: ");
    scanf("%f", &e->salary);
    printf("Дата рождения (д м г): ");
    scanf("%d %d %d", &e->birthDay, &e->birthMonth, &e->birthYear);
}

void print_employee(employee e) {
    printf("| %-10s %-10s %-12s | %-12s | %8.2f | %02d.%02d.%04d |\n",
        e.lastName, e.firstName, e.middleName,
        e.position, e.salary,
        e.birthDay, e.birthMonth, e.birthYear);
}

void print_list(Node* head) {
    while (head) {
        print_employee(head->data);
        head = head->next;
    }
}

Node* search_lastname(Node* head, const char* lastname) {
    while (head) {
        if (strcmp(head->data.lastName, lastname) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

void split_list(Node* source, Node** front, Node** back) {
    Node* slow = source;
    Node* fast = source->next;

    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    Node* result = NULL;

    if (a->data.salary <= b->data.salary) {
        result = a;
        result->next = merge(a->next, b);
    }
    else {
        result = b;
        result->next = merge(a, b->next);
    }
    return result;
}

void merge_sort(Node** head) {
    if (!*head || !(*head)->next)
        return;

    Node* a;
    Node* b;

    split_list(*head, &a, &b);
    merge_sort(&a);
    merge_sort(&b);

    *head = merge(a, b);
}

void free_list(Node* head) {
    while (head) {
        Node* tmp = head;
        head = head->next;
        free(tmp);
    }
}


int main() {
    setlocale(LC_ALL, "RUS");

    Node* list = NULL;
    int n, choice;
    char lastname[30];

    do {
        printf("\n     Меню\n");
        printf("1. Ввод данных\n");
        printf("2. Вывод всех записей\n");
        printf("3. Поиск по фамилии\n");
        printf("4. Сортировка по зарплате (merge sort)\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Сколько сотрудников? ");
            scanf("%d", &n);
            for (int i = 0; i < n; i++) {
                employee e;
                printf("\nСотрудник %d\n", i + 1);
                input_employee(&e);
                push_back(&list, e);
            }
            break;

        case 2:
            print_list(list);
            break;

        case 3: {
            printf("Введите фамилию: ");
            scanf("%s", lastname);
            Node* res = search_lastname(list, lastname);
            if (res)
                print_employee(res->data);
            else
                printf("Не найдено\n");
            break;
        }

        case 4:
            merge_sort(&list);
            printf("Список отсортирован по зарплате.\n");
            break;

        case 0:
            printf("Выход из программы.\n");
            break;

        default:
            printf("Неверный выбор!\n");
        }

    } while (choice != 0);

    free_list(list);
    system("pause");
}
