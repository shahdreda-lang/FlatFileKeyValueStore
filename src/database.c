
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include "database.h"

/* Initialize the database */
void store_init(KeyValueStore *store, const char *filename) {
    if (store == NULL) {
        return;
    }

    store->filename[0] = '\0';
    store->count = 0;

    if (filename == NULL || filename[0] == '\0') {
        return;
    }

    size_t filename_length = strlen(filename);

    if (filename_length >= MAX_FILENAME_LEN) {
        return;
    }

    strcpy(store->filename, filename);
}

/* Save database to file */
int store_save(const KeyValueStore *store) {
    if (store == NULL || store->filename[0] == '\0' ||
        store->count > MAX_RECORDS) {
        return 0;
    }

    /* Validate all records before opening the file */
    for (size_t i = 0; i < store->count; i++) {
        const char *key = store->records[i].key;
        const char *value = store->records[i].value;

        if (key[0] == '\0' ||
            strpbrk(key, "\t\r\n") != NULL ||
            strpbrk(value, "\t\r\n") != NULL) {
            return 0;
        }
    }

    FILE *file = fopen(store->filename, "w");

    if (file == NULL) {
        return 0;
    }

    for (size_t i = 0; i < store->count; i++) {
        if (fprintf(file, "%s\t%s\n",
                    store->records[i].key,
                    store->records[i].value) < 0) {
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        return 0;
    }

    return 1;
}

/* Load database from file */
int store_load(KeyValueStore *store) {
    if (store == NULL || store->filename[0] == '\0') {
        return 0;
    }

    errno = 0;
    FILE *file = fopen(store->filename, "r");

    if (file == NULL) {
        if (errno != ENOENT) {
            return 0;
        }

        file = fopen(store->filename, "w");

        if (file == NULL) {
            return 0;
        }

        if (fclose(file) != 0) {
            return 0;
        }

        store->count = 0;
        return 1;
    }

    store->count = 0;

    char line[MAX_KEY_LEN + MAX_VALUE_LEN + 3];

    while (fgets(line, sizeof(line), file) != NULL) {
        size_t line_length = strlen(line);

        /* Skip incomplete lines that exceed the buffer size */
        if (line_length > 0 &&
            line[line_length - 1] != '\n' &&
            !feof(file)) {

            int ch;

            while ((ch = fgetc(file)) != '\n' && ch != EOF) {
                /* Discard the remaining part of the line */
            }

            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';

        char *separator = strchr(line, '\t');

        /* Skip malformed records */
        if (separator == NULL) {
            continue;
        }

        *separator = '\0';

        char *key = line;
        char *value = separator + 1;

        /* Skip records with empty keys */
        if (key[0] == '\0') {
            continue;
        }

        if (!store_set(store, key, value)) {
            fclose(file);
            return 0;
        }
    }

    int read_error = ferror(file);
    int close_error = fclose(file);

    if (read_error || close_error != 0) {
        return 0;
    }

    return 1;
}

/* Add or update a key-value pair */
int store_set(KeyValueStore *store, const char *key, const char *value) {
    if (store == NULL || key == NULL || value == NULL) {
        return 0;
    }

    size_t key_length = strlen(key);
    size_t value_length = strlen(value);

    if (key_length == 0 ||
        key_length >= MAX_KEY_LEN ||
        value_length >= MAX_VALUE_LEN) {
        return 0;
    }

    if (strpbrk(key, "\t\r\n") != NULL ||
        strpbrk(value, "\t\r\n") != NULL) {
        return 0;
    }

    for (size_t i = 0; i < store->count; i++) {
        if (strcmp(store->records[i].key, key) == 0) {
            strcpy(store->records[i].value, value);
            return 1;
        }
    }

    if (store->count >= MAX_RECORDS) {
        return 0;
    }

    strcpy(store->records[store->count].key, key);
    strcpy(store->records[store->count].value, value);

    store->count++;

    return 1;
}

/* Get value using its key */
const char *store_get(const KeyValueStore *store, const char *key) {
    if (store == NULL || key == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < store->count; i++) {
        if (strcmp(store->records[i].key, key) == 0) {
            return store->records[i].value;
        }
    }

    return NULL;
}

/* Delete a key-value pair */
int store_delete(KeyValueStore *store, const char *key) {
    if (store == NULL || key == NULL) {
        return 0;
    }

    for (size_t i = 0; i < store->count; i++) {
        if (strcmp(store->records[i].key, key) == 0) {
            for (size_t j = i; j < store->count - 1; j++) {
                store->records[j] = store->records[j + 1];
            }

            store->count--;
            return 1;
        }
    }

    return 0;
}

/* Display all records */
void store_list(const KeyValueStore *store) {
    if (store == NULL || store->count == 0) {
        printf("Database is empty!\n");
        return;
    }

    for (size_t i = 0; i < store->count; i++) {
        printf("Key: %s | Value: %s\n",
               store->records[i].key,
               store->records[i].value);
    }
}

/* Compare records by key */
static int compare_records_by_key(const void *a, const void *b) {
    const Record *record_a = (const Record *)a;
    const Record *record_b = (const Record *)b;

    return strcmp(record_a->key, record_b->key);
}

/* Sort records by key */
void store_sort_by_key(KeyValueStore *store) {
    if (store == NULL || store->count > MAX_RECORDS) {
        return;
    }

    qsort(store->records, store->count,
          sizeof(Record), compare_records_by_key);
}

/* Binary Search for a key */
int store_binary_search(const KeyValueStore *store, const char *key) {
    if (store == NULL || key == NULL ||
        store->count > MAX_RECORDS) {
        return -1;
    }

    int low = 0;
    int high = (int)store->count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int result = strcmp(store->records[mid].key, key);

        if (result == 0) {
            return mid;
        }

        if (result < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}