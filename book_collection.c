//
// Created by Анна on 30.09.2025.
//
#include "book_collection.h"

Book* create_book(const char* title, const char* author, const char* annotation,
                  const char* ISBN, const char* pub_date) {
    Book* new_book = (Book*)malloc(sizeof(Book));
    if (new_book) {
        strcpy(new_book->title, title);
        strcpy(new_book->author, author);
        strcpy(new_book->annotation, annotation);
        strcpy(new_book->ISBN, ISBN);
        strcpy(new_book->publication_date, pub_date);
        new_book->left = NULL;
        new_book->right = NULL;
    }
    return new_book;
}

//Добавить книгу
Book* add_book_to_tree(Book* root, Book* new_book) {
    if (root == NULL) {
        return new_book;
    }

    if (strcmp(new_book->ISBN, root->ISBN) < 0) {
        root->left = add_book_to_tree(root->left, new_book);
    } else {
        root->right = add_book_to_tree(root->right, new_book);
    }
    return root;
}

//Найти книгу по ISBN
Book* find_book_by_ISBN(Book* root, const char* ISBN) {
    if (root == NULL) return NULL;

    int cmp = strcmp(ISBN, root->ISBN);
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return find_book_by_ISBN(root->left, ISBN);
    } else {
        return find_book_by_ISBN(root->right, ISBN);
    }
}

//Удалить книгу
Book* delete_book_by_ISBN(Book* root, const char* ISBN) {
    if (root == NULL) return NULL;

    int cmp = strcmp(ISBN, root->ISBN);

    if (cmp < 0) {
        root->left = delete_book_by_ISBN(root->left, ISBN);
    } else if (cmp > 0) {
        root->right = delete_book_by_ISBN(root->right, ISBN);
    } else {
        if (root->left == NULL) {
            Book* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Book* temp = root->left;
            free(root);
            return temp;
        } else {
            Book* min_right = root->right;
            while (min_right->left != NULL) {
                min_right = min_right->left;
            }

            strcpy(root->title, min_right->title);
            strcpy(root->author, min_right->author);
            strcpy(root->annotation, min_right->annotation);
            strcpy(root->ISBN, min_right->ISBN);
            strcpy(root->publication_date, min_right->publication_date);

            root->right = delete_book_by_ISBN(root->right, min_right->ISBN);
        }
    }
    return root;
}

//Показать книги
void display_all_books(Book* root, int* count) {
    if (root == NULL) return;

    display_all_books(root->left, count);

    (*count)++;
    printf("\n%d. Название: %s\n", *count, root->title);
    printf("   Автор: %s\n", root->author);
    printf("   ISBN: %s\n", root->ISBN);
    printf("   Дата публикации: %s\n", root->publication_date);
    printf("   Аннотация: %.100s%s\n", root->annotation,
           strlen(root->annotation) > 100 ? "..." : "");

    display_all_books(root->right, count);
}

//Освобождение памяти!
void free_tree(Book* root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}