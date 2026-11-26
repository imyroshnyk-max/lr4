#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct LogEntry {
    int id;
    char *message;
    char *timestamp;
} LogEntry;

void free_entry(LogEntry *entry);

LogEntry* create_entry(int id, const char *msg, const char *time) {
    LogEntry *entry = (LogEntry*)malloc(sizeof(LogEntry));
    if (!entry) return NULL;

    entry->id = id;
    entry->message = strdup(msg);
    entry->timestamp = strdup(time);
    if (!entry->message || !entry->timestamp) {
        free_entry(entry);
        return NULL;
    }
    return entry;
}
void free_entry(LogEntry *entry) {
    if (!entry) return;

    free(entry->message);
    free(entry->timestamp);
    free(entry);
}
void format_log_header(const char *title) {
    size_t size = strlen(title) + 1;
    char *header_buffer = malloc(size);
    if (!header_buffer) return;
    memcpy(header_buffer, title, size);
    printf("Header: %s\n", header_buffer);
    free(header_buffer);
}
int main() {
    SetConsoleOutputCP(65001);
    printf("--- Запуск програми журналу подій ---\n");
    format_log_header("Цей заголовок є занадто довгим для 16 байт");

    LogEntry *entry = create_entry(101, "Системна помилка підключення", "12:45:30");
    if (entry) {
        printf("Запис [%d] [%s]: %s\n", entry->id, entry->timestamp, entry->message);
        free_entry(entry);
    }

    return 0;
}