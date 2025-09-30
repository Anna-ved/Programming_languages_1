//
// Created by Анна on 30.09.2025.
//
#include "user_interface.h"

void display_menu() {
    printf("\n=== БИБЛИОТЕЧНЫЙ КАТАЛОГ ===\n");
    printf("1. Показать все книги\n");
    printf("2. Добавить книгу в каталог\n");
    printf("3. Найти книгу по ISBN\n");
    printf("4. Поиск книги по ключевым словам\n");
    printf("5. Удалить книгу по ISBN\n");
    printf("6. Выход\n");
    printf("Выберите действие: ");
}

void get_input(const char* prompt, char* buffer, int size) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void add_new_book_menu(Book** root) {
    char title[MAX_STR], author[MAX_STR], annotation[MAX_ANNOTATION], ISBN[20], pub_date[20];

    printf("\nДобавление новой книги:\n");
    get_input("Название: ", title, MAX_STR);
    get_input("Автор: ", author, MAX_STR);
    get_input("Аннотация: ", annotation, MAX_ANNOTATION);
    get_input("ISBN: ", ISBN, 20);
    get_input("Дата публикации: ", pub_date, 20);

    if (find_book_by_ISBN(*root, ISBN) != NULL) {
        printf("Ошибка: книга с ISBN '%s' уже существует!\n", ISBN);
        return;
    }

    Book* new_book = create_book(title, author, annotation, ISBN, pub_date);
    if (new_book) {
        *root = add_book_to_tree(*root, new_book);
        printf("Книга успешно добавлена в каталог!\n");
    } else {
        printf("Ошибка при добавлении книги!\n");
    }
}

void delete_book_menu(Book** root) {
    char ISBN[20];

    printf("\nУдаление книги\n");
    get_input("Введите ISBN книги для удаления: ", ISBN, 20);

    if (find_book_by_ISBN(*root, ISBN) == NULL) {
        printf("Книга с ISBN '%s' не найдена в каталоге.\n", ISBN);
        return;
    }

    *root = delete_book_by_ISBN(*root, ISBN);
    printf("Книга с ISBN '%s' успешно удалена из каталога.\n", ISBN);
}

void search_by_ISBN_menu(Book* root) {
    char ISBN[20];

    printf("\nПоиск книги по ISBN\n");
    get_input("Введите ISBN: ", ISBN, 20);

    Book* book = find_book_by_ISBN(root, ISBN);
    if (book) {
        printf("\nНайдена книга:\n");
        printf("Название: %s\n", book->title);
        printf("Автор: %s\n", book->author);
        printf("Аннотация: %s\n", book->annotation);
        printf("ISBN: %s\n", book->ISBN);
        printf("Дата публикации: %s\n", book->publication_date);
    } else {
        printf("Книга с ISBN '%s' не найдена.\n", ISBN);
    }
}

void search_by_keywords_menu(Book* root) {
    char input[200];

    printf("\nПоиск по ключевым словам\n");
    get_input("Введите ключевые слова (через пробел): ", input, 200);

    search_by_keywords(root, input);
}

void show_all_books_menu(Book* root) {
    if (root == NULL) {
        printf("\nКаталог пуст. Нет книг для отображения.\n");
        return;
    }

    printf("\n=== ВСЕ КНИГИ В КАТАЛОГЕ ===\n");
    int count = 0;
    display_all_books(root, &count);
    printf("\nВсего книг в каталоге: %d\n", count);
}

void init_sample_data(Book** root) {
    *root = add_book_to_tree(*root,
        create_book("Война и мир", "Лев Толстой",
                   "Роман-эпопея, описывающий русское общество в эпоху войн против Наполеона",
                   "978-5-389-07464-2", "1869"));

    *root = add_book_to_tree(*root,
        create_book("Преступление и наказание", "Федор Достоевский",
                   "Психологический роман о студенте, совершившем убийство",
                   "978-5-17-090324-5", "1866"));

    *root = add_book_to_tree(*root,
        create_book("Мастер и Маргарита", "Михаил Булгаков",
                   "Роман о дьяволе, посещающем Москву 1930-х годов",
                   "978-5-17-067807-8", "1967"));
}