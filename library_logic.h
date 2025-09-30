//
// Created by Анна on 30.09.2025.
//

#ifndef LABWORK1_LIBRARY_LOGIC_H
#define LABWORK1_LIBRARY_LOGIC_H

#include "book_collection.h"
#include <ctype.h>

typedef struct SearchResult {
    Book* book;
    int match_count;
    int in_annotation;
} SearchResult;

void search_by_keywords(Book* root, const char* input);
void search_books_recursive(Book* root, const char** keywords, int keyword_count,
                           SearchResult* results, int* result_count);
void sort_search_results(SearchResult* results, int count);
int count_keyword_matches(const char* text, const char* keyword);

#endif //LABWORK1_LIBRARY_LOGIC_H