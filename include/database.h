#ifndef DATABASE_H
#define DATABASE_H

#include <stddef.h>

#define MAX_RECORDS 1000
#define MAX_KEY_LEN 256
#define MAX_VALUE_LEN 1024
#define MAX_FILENAME_LEN 512

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    char filename[MAX_FILENAME_LEN];
    Record records[MAX_RECORDS];
    size_t count;
} KeyValueStore;

void store_init(KeyValueStore *store, const char *filename);

int store_load(KeyValueStore *store);

int store_save(const KeyValueStore *store);

int store_set(KeyValueStore *store, const char *key, const char *value);

const char *store_get(const KeyValueStore *store, const char *key);

int store_delete(KeyValueStore *store, const char *key);

void store_list(const KeyValueStore *store);

int store_binary_search(const KeyValueStore *store, const char *key);

void store_sort_by_key(KeyValueStore *store);

#endif