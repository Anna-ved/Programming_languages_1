//
// Created by Анна on 30.09.2025.
//
#include "library_logic.h"

int count_keyword_matches(const char* text, const char* keyword) {
    char lower_text[MAX_ANNOTATION];
    char lower_keyword[50];
    strcpy(lower_text, text);
    strcpy(lower_keyword, keyword);

    int count = 0;
    char* pos = lower_text;
    while ((pos = strstr(pos, lower_keyword)) != NULL) {
        count++;
        pos++;
    }
    return count;
}

void search_books_recursive(Book* root, const char** keywords, int keyword_count,
                           SearchResult* results, int* result_count) {
    if (root == NULL) return;

    search_books_recursive(root->left, keywords, keyword_count, results, result_count);

    int total_matches = 0;
    int in_annotation = 0;

    for (int i = 0; i < keyword_count; i++) {
        int title_matches = count_keyword_matches(root->title, keywords[i]);
        int author_matches = count_keyword_matches(root->author, keywords[i]);
        int annotation_matches = count_keyword_matches(root->annotation, keywords[i]);

        total_matches += title_matches + author_matches + annotation_matches;
        if (annotation_matches > 0) {
            in_annotation = 1;
        }
    }

    if (total_matches > 0) {
        results[*result_count].book = root;
        results[*result_count].match_count = total_matches;
        results[*result_count].in_annotation = in_annotation;
        (*result_count)++;
    }

    search_books_recursive(root->right, keywords, keyword_count, results, result_count);
}

void sort_search_results(SearchResult* results, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (results[j].match_count < results[j + 1].match_count) {
                SearchResult temp = results[j];
                results[j] = results[j + 1];
                results[j + 1] = temp;
            }
        }
    }
}

void search_by_keywords(Book* root, const char* input) {
    char input_copy[200];
    char* keywords[10];
    int keyword_count = 0;

    strcpy(input_copy, input);

    char* token = strtok(input_copy, " ");
    while (token != NULL && keyword_count < 10) {
        keywords[keyword_count] = token;
        keyword_count++;
        token = strtok(NULL, " ");
    }

    if (keyword_count == 0) {
        printf("Не введены ключевые слова для поиска.\n");
        return;
    }

    SearchResult results[100];
    int result_count = 0;
    search_books_recursive(root, (const char**)keywords, keyword_count, results, &result_count);
    sort_search_results(results, result_count);

    if (result_count == 0) {
        printf("Книги по заданным ключевым словам не найдены.\n");
    } else {
        printf("\nРезультаты поиска (%d):\n", result_count);
        for (int i = 0; i < result_count; i++) {
            printf("\n%d. Название: %s\n", i + 1, results[i].book->title);
            printf("   Автор: %s\n", results[i].book->author);
            printf("   ISBN: %s\n", results[i].book->ISBN);
            printf("   Дата публикации: %s\n", results[i].book->publication_date);
            if (results[i].in_annotation) {
                printf("   (ключевые слова найдены в аннотации)\n");
            }
        }
    }
}