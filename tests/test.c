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

    /* Test SET */
    assert(store_set(db, "name", "Shahd"));
    assert(strcmp(store_get(db, "name"), "Shahd") == 0);

    /* Test UPDATE */
    assert(store_set(db, "name", "Ahmed"));
    assert(strcmp(store_get(db, "name"), "Ahmed") == 0);

    /* Test GET with missing key */
    assert(store_get(db, "unknown") == NULL);

    /* Test DELETE */
    assert(store_delete(db, "name"));
    assert(store_get(db, "name") == NULL);

    /* Test saving data */
    assert(store_set(db, "city", "Cairo"));
    assert(store_save(db));

    /* Test loading saved data */
    KeyValueStore *db2 = malloc(sizeof(KeyValueStore));

    assert(db2 != NULL);

    store_init(db2, "data/test_database.txt");

    assert(store_load(db2));
    assert(strcmp(store_get(db2, "city"), "Cairo") == 0);

    printf("All tests passed successfully!\n");

    free(db);
    free(db2);

    return 0;
}