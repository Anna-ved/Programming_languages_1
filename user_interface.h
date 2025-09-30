//
// Created by Анна on 30.09.2025.
//

#ifndef LABWORK1_USER_INTERFACE_H
#define LABWORK1_USER_INTERFACE_H

#include "book_collection.h"
#include "library_logic.h"

// Функции пользовательского интерфейса
void display_menu();
void get_input(const char* prompt, char* buffer, int size);
void add_new_book_menu(Book** root);
void delete_book_menu(Book** root);
void search_by_ISBN_menu(Book* root);
void search_by_keywords_menu(Book* root);
void show_all_books_menu(Book* root);
void init_sample_data(Book** root);

#endif //LABWORK1_USER_INTERFACE_H