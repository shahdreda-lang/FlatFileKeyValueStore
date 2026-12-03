#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "database.h"

#define PORT 8080
#define BUFFER_SIZE 16384

KeyValueStore db;

/* Send HTTP response */
void send_response(SOCKET client, const char *status,
                   const char *content_type, const char *body) {

    char header[1024];

    int body_length = (int)strlen(body);

    snprintf(header, sizeof(header),
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n",
        status, content_type, body_length);

    send(client, header, (int)strlen(header), 0);
    send(client, body, body_length, 0);
}

/* Decode URL encoded text */
void url_decode(char *text) {
    char *source = text;
    char *destination = text;

    while (*source) {
        if (*source == '+') {
            *destination++ = ' ';
            source++;
        }
        else if (*source == '%' &&
                 source[1] && source[2]) {

            unsigned int value;

            if (sscanf(source + 1, "%2x", &value) == 1) {
                *destination++ = (char)value;
                source += 3;
            } else {
                *destination++ = *source++;
            }
        }
        else {
            *destination++ = *source++;
        }
    }

    *destination = '\0';
}

/* Get value from URL or form data */
int get_parameter(const char *data, const char *name,
                  char *output, size_t output_size) {

    char search[100];

    snprintf(search, sizeof(search), "%s=", name);

    const char *position = strstr(data, search);

    if (position == NULL) {
        return 0;
    }

    position += strlen(search);

    size_t length = strcspn(position, "&");

    if (length >= output_size) {
        return 0;
    }

    memcpy(output, position, length);
    output[length] = '\0';

    url_decode(output);

    return 1;
}

/* Read a file and send it */
void send_file(SOCKET client, const char *filename,
               const char *content_type) {

    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        send_response(client, "404 Not Found",
                      "text/plain", "File not found!");
        return;
    }

    char body[BUFFER_SIZE];

    size_t length = fread(body, 1, sizeof(body) - 1, file);
    body[length] = '\0';

    fclose(file);

    send_response(client, "200 OK", content_type, body);
}

/* Handle client request */
void handle_request(SOCKET client) {

    char request[BUFFER_SIZE];

    int received = recv(client, request,
                        sizeof(request) - 1, 0);

    if (received <= 0) {
        return;
    }

    request[received] = '\0';

    char method[10] = "";
    char path[512] = "";

    sscanf(request, "%9s %511s", method, path);

    /* Home page */
    if (strcmp(method, "GET") == 0 &&
        strcmp(path, "/") == 0) {

        send_file(client, "web/index.html", "text/html");
    }

    /* CSS */
    else if (strcmp(method, "GET") == 0 &&
             strcmp(path, "/style.css") == 0) {

        send_file(client, "web/style.css", "text/css");
    }

    /* JavaScript */
    else if (strcmp(method, "GET") == 0 &&
             strcmp(path, "/script.js") == 0) {

        send_file(client, "web/script.js",
                  "application/javascript");
    }

    /* SET */
    else if (strcmp(method, "POST") == 0 &&
             strcmp(path, "/set") == 0) {

        char key[MAX_KEY_LEN];
        char value[MAX_VALUE_LEN];

        char *body = strstr(request, "\r\n\r\n");

        if (body == NULL) {
            send_response(client, "400 Bad Request",
                          "text/plain", "Invalid request!");
            return;
        }

        body += 4;

        if (get_parameter(body, "key", key, sizeof(key)) &&
            get_parameter(body, "value", value, sizeof(value)) &&
            store_set(&db, key, value) &&
            store_save(&db)) {

            send_response(client, "200 OK",
                          "text/plain", "Data saved successfully!");
        }
        else {
            send_response(client, "400 Bad Request",
                          "text/plain", "Error saving data!");
        }
    }

    /* GET */
    else if (strcmp(method, "GET") == 0 &&
             strncmp(path, "/get?", 5) == 0) {

        char key[MAX_KEY_LEN];

        if (get_parameter(path + 5, "key",
                          key, sizeof(key))) {

            const char *value = store_get(&db, key);

            if (value != NULL) {
                send_response(client, "200 OK",
                              "text/plain", value);
            }
            else {
                send_response(client, "404 Not Found",
                              "text/plain", "Key not found!");
            }
        }
        else {
            send_response(client, "400 Bad Request",
                          "text/plain", "Invalid key!");
        }
    }

    /* DELETE */
    else if (strcmp(method, "POST") == 0 &&
             strcmp(path, "/delete") == 0) {

        char key[MAX_KEY_LEN];

        char *body = strstr(request, "\r\n\r\n");

        if (body == NULL) {
            send_response(client, "400 Bad Request",
                          "text/plain", "Invalid request!");
            return;
        }

        body += 4;

        if (get_parameter(body, "key", key, sizeof(key)) &&
            store_delete(&db, key) &&
            store_save(&db)) {

            send_response(client, "200 OK",
                          "text/plain", "Key deleted successfully!");
        }
        else {
            send_response(client, "404 Not Found",
                          "text/plain", "Key not found!");
        }
    }

    /* LIST */
    else if (strcmp(method, "GET") == 0 &&
             strcmp(path, "/list") == 0) {

        char result[BUFFER_SIZE] = "";

        for (size_t i = 0; i < db.count; i++) {
            char line[1500];

            snprintf(line, sizeof(line),
                     "Key: %s | Value: %s\n",
                     db.records[i].key,
                     db.records[i].value);

            if (strlen(result) + strlen(line) >=
                sizeof(result) - 1) {
                break;
            }

            strcat(result, line);
        }

        if (db.count == 0) {
            strcpy(result, "Database is empty!");
        }

        send_response(client, "200 OK",
                      "text/plain", result);
    }

    else {
        send_response(client, "404 Not Found",
                      "text/plain", "Page not found!");
    }
}

/* Main server */
int main(void) {

    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Winsock initialization failed!\n");
        return 1;
    }

    store_init(&db, "data/database.txt");

    if (!store_load(&db)) {
        printf("Database loading failed!\n");
        WSACleanup();
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    if (server == INVALID_SOCKET) {
        printf("Socket creation failed!\n");
        WSACleanup();
        return 1;
    }

    struct sockaddr_in server_address;

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server, (struct sockaddr *)&server_address,
             sizeof(server_address)) == SOCKET_ERROR) {

        printf("Binding failed! Port may be in use.\n");
        closesocket(server);
        WSACleanup();
        return 1;
    }

    if (listen(server, 5) == SOCKET_ERROR) {
        printf("Listening failed!\n");
        closesocket(server);
        WSACleanup();
        return 1;
    }

    printf("Server is running at http://localhost:%d\n", PORT);

    while (1) {

        SOCKET client = accept(server, NULL, NULL);

        if (client == INVALID_SOCKET) {
            continue;
        }

        handle_request(client);

        closesocket(client);
    }

    closesocket(server);
    WSACleanup();

    return 0;
}