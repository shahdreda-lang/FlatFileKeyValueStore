#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "database.h"

int main(void) {

    KeyValueStore *db = malloc(sizeof(KeyValueStore));

    assert(db != NULL);

    store_init(db, "data/test_database.txt");

    assert(store_load(db));

    db->count = 0;
/* Test GET from empty database */
assert(store_get(db, "name") == NULL);
    /* Test SET */
    /* Test Invalid Empty Key */
assert(!store_set(db, "", "value"));
/* Test Invalid Key Length */
char long_key[MAX_KEY_LEN + 1];

memset(long_key, 'A', MAX_KEY_LEN);
long_key[MAX_KEY_LEN] = '\0';

assert(!store_set(db, long_key, "value"));
/* Test Tab Characters */
assert(!store_set(db, "bad\tkey", "value"));
assert(!store_set(db, "key", "bad\tvalue"));
/* Test NULL Values */
assert(!store_set(db, NULL, "value"));
assert(!store_set(db, "key", NULL));
/* Test Invalid Value Length */
char long_value[MAX_VALUE_LEN + 1];

memset(long_value, 'B', MAX_VALUE_LEN);
long_value[MAX_VALUE_LEN] = '\0';

assert(!store_set(db, "key", long_value));
    assert(store_set(db, "name", "Shahd"));
    assert(strcmp(store_get(db, "name"), "Shahd") == 0);

    /* Test UPDATE */
    assert(store_set(db, "name", "Ahmed"));
    assert(strcmp(store_get(db, "name"), "Ahmed") == 0);

       /* Test Duplicate Keys */
    assert(store_set(db, "name", "Mona"));
    assert(store_set(db, "name", "Shahd"));
    assert(strcmp(store_get(db, "name"), "Shahd") == 0);
    assert(db->count == 1);

    /* Test Empty Value */
    assert(store_set(db, "empty", ""));
    assert(strcmp(store_get(db, "empty"), "") == 0);

    /* Test GET with missing key */
    assert(store_get(db, "unknown") == NULL);
/* Test GET with NULL key */
assert(store_get(db, NULL) == NULL);
   /* Test DELETE */
assert(store_set(db, "first", "one"));
assert(store_set(db, "middle", "two"));
assert(store_set(db, "last", "three"));

assert(store_delete(db, "middle"));
/* Test DELETE with missing key */
assert(!store_delete(db, "unknown"));
/* Test DELETE with NULL key */
assert(!store_delete(db, NULL));
assert(store_get(db, "middle") == NULL);
assert(strcmp(store_get(db, "first"), "one") == 0);
assert(strcmp(store_get(db, "last"), "three") == 0);

    /* Test saving data */
    assert(store_set(db, "city", "Cairo"));
    assert(store_save(db));

    /* Test loading saved data */
    KeyValueStore *db2 = malloc(sizeof(KeyValueStore));

    assert(db2 != NULL);

    store_init(db2, "data/test_database.txt");

    assert(store_load(db2));
    assert(strcmp(store_get(db2, "city"), "Cairo") == 0);

        /* Test Malformed Records */
    FILE *file = fopen("data/malformed_test.txt", "w");

    assert(file != NULL);

    fprintf(file, "broken_record\n");
fprintf(file, "\tEmptyKey\n");
fprintf(file, "valid\tHello\n");

    fclose(file);

    KeyValueStore *db3 = malloc(sizeof(KeyValueStore));

    assert(db3 != NULL);

    store_init(db3, "data/malformed_test.txt");

    assert(store_load(db3));
    assert(db3->count == 1);
    assert(strcmp(store_get(db3, "valid"), "Hello") == 0);

    free(db3);
    remove("data/malformed_test.txt");

    /* Test Maximum Records */
KeyValueStore *db4 = malloc(sizeof(KeyValueStore));

assert(db4 != NULL);

store_init(db4, "data/max_test.txt");

for (int i = 0; i < MAX_RECORDS; i++) {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];

    sprintf(key, "key%d", i);
    sprintf(value, "value%d", i);

    assert(store_set(db4, key, value));
}

/* Adding one more record should fail */
assert(!store_set(db4, "extra", "value"));

assert(db4->count == MAX_RECORDS);

free(db4);
/* Test Loading Non-Existing File */
KeyValueStore *db5 = malloc(sizeof(KeyValueStore));

assert(db5 != NULL);

store_init(db5, "data/new_test_database.txt");

remove("data/new_test_database.txt");

assert(store_load(db5));
assert(db5->count == 0);

free(db5);
remove("data/new_test_database.txt");
/* Test Saving to Invalid Path */
KeyValueStore *db6 = malloc(sizeof(KeyValueStore));

assert(db6 != NULL);

store_init(db6, "data/no_such_directory/test.txt");

assert(!store_save(db6));

free(db6);
    /* Test Binary Search */
    assert(store_set(db, "banana", "yellow"));
    assert(store_set(db, "apple", "red"));
    assert(store_set(db, "orange", "orange"));

    /* Binary Search requires sorted records */
    store_sort_by_key(db);

    int index = store_binary_search(db, "apple");
    assert(index != -1);
    assert(strcmp(db->records[index].value, "red") == 0);

    /* Test Binary Search with missing key */
    assert(store_binary_search(db, "grape") == -1);

    /* Test Binary Search with NULL */
    assert(store_binary_search(db, NULL) == -1);
    printf("All tests passed successfully!\n");

    free(db);
    free(db2);

    return 0;
}