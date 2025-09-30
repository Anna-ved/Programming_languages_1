//
// Created by Анна on 30.09.2025.
//

#ifndef LABWORK1_BOOK_COLLECTION_H
#define LABWORK1_BOOK_COLLECTION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR 100
#define MAX_ANNOTATION 500

typedef struct Book {
    char title[MAX_STR];
    char author[MAX_STR];
    char annotation[MAX_ANNOTATION];
    char ISBN[20];
    char publication_date[20];
    struct Book* left;
    struct Book* right;
} Book;

Book* create_book(const char* title, const char* author, const char* annotation,
                  const char* ISBN, const char* pub_date);
Book* add_book_to_tree(Book* root, Book* new_book);
Book* find_book_by_ISBN(Book* root, const char* ISBN);
Book* delete_book_by_ISBN(Book* root, const char* ISBN);
void display_all_books(Book* root, int* count);
void free_tree(Book* root);

#endif //LABWORK1_BOOK_COLLECTION_H