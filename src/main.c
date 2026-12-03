#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"

/* Read a line from the user */
void read_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
    }
}

/* Main program */
int main(void) {
    KeyValueStore db;

    store_init(&db, "data/database.txt");

    if (!store_load(&db)) {
        printf("Error loading database!\n");
        return 1;
    }

    int choice;
    char input[32];
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];

    do {
        printf("\n===== KEY VALUE STORE =====\n");
        printf("1. SET (Add/Update)\n");
        printf("2. GET (Search)\n");
        printf("3. DELETE (Remove)\n");
        printf("4. LIST ALL\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");

        read_input(input, sizeof(input));
        choice = atoi(input);

        switch (choice) {

            case 1:
                printf("Enter key: ");
                read_input(key, sizeof(key));

                printf("Enter value: ");
                read_input(value, sizeof(value));

                if (store_set(&db, key, value)) {
                    if (store_save(&db)) {
                        printf("Data saved successfully!\n");
                    } else {
                        printf("Error saving data!\n");
                    }
                } else {
                    printf("Invalid key or value!\n");
                }
                break;

            case 2: {
                printf("Enter key: ");
                read_input(key, sizeof(key));

                const char *result = store_get(&db, key);

                if (result != NULL) {
                    printf("Value: %s\n", result);
                } else {
                    printf("Key not found!\n");
                }
                break;
            }

            case 3:
                printf("Enter key: ");
                read_input(key, sizeof(key));

                if (store_delete(&db, key)) {
                    if (store_save(&db)) {
                        printf("Key deleted successfully!\n");
                    } else {
                        printf("Error saving data!\n");
                    }
                } else {
                    printf("Key not found!\n");
                }
                break;

            case 4:
                store_list(&db);
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}