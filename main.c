#include <stdio.h>
#include <stdlib.h>
#include "user_interface.h"

int main() {
    Book* catalog = NULL;
    int choice;
    char buffer[10];
    init_sample_data(&catalog);
    printf("Библиотечный каталог запущен. Загружено 3 тестовые книги.\n");

    while (1) {
        display_menu();

        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            choice = atoi(buffer);

            switch (choice) {
                case 1:
                    show_all_books_menu(catalog);
                    break;
                case 2:
                    add_new_book_menu(&catalog);
                    break;
                case 3:
                    search_by_ISBN_menu(catalog);
                    break;
                case 4:
                    search_by_keywords_menu(catalog);
                    break;
                case 5:
                    delete_book_menu(&catalog);
                    break;
                case 6:
                    free_tree(catalog);
                    printf("Программа завершена. До свидания!\n");
                    return 0;
                default:
                    printf("Неверный выбор. Попробуйте снова.\n");
            }
        }
    }
    return 0;
}