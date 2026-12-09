#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_LINE_LEN 1024
#define INPUT_LEN 2048

typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} Document;

static void init_document(Document *doc) {
    doc->count = 0;
    doc->capacity = 10;
    doc->lines = malloc(doc->capacity * sizeof(char *));
    if (!doc->lines) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
}

static void free_document(Document *doc) {
    for (size_t i = 0; i < doc->count; ++i) free(doc->lines[i]);
    free(doc->lines);
    doc->lines = NULL;
    doc->count = doc->capacity = 0;
}

static char *copy_text(const char *text) {
    size_t len = strlen(text);
    char *copy = malloc(len + 1);
    if (!copy) return NULL;
    memcpy(copy, text, len + 1);
    return copy;
}

static int reserve_lines(Document *doc, size_t needed) {
    if (needed > MAX_LINES) return 0;
    if (needed <= doc->capacity) return 1;
    size_t new_capacity = doc->capacity;
    while (new_capacity < needed) new_capacity *= 2;
    if (new_capacity > MAX_LINES) new_capacity = MAX_LINES;
    char **updated = realloc(doc->lines, new_capacity * sizeof(char *));
    if (!updated) return 0;
    doc->lines = updated;
    doc->capacity = new_capacity;
    return 1;
}

/* Line numbers shown to the user start at 1. Insert accepts 1..count+1. */
static int insert_line(Document *doc, size_t line_number, const char *text) {
    if (line_number < 1 || line_number > doc->count + 1 || doc->count >= MAX_LINES)
        return 0;
    char *new_line = copy_text(text);
    if (!new_line || !reserve_lines(doc, doc->count + 1)) {
        free(new_line);
        return 0;
    }
    size_t index = line_number - 1;
    for (size_t i = doc->count; i > index; --i) doc->lines[i] = doc->lines[i - 1];
    doc->lines[index] = new_line;
    ++doc->count;
    return 1;
}

static int delete_line(Document *doc, size_t line_number) {
    if (line_number < 1 || line_number > doc->count) return 0;
    size_t index = line_number - 1;
    free(doc->lines[index]);
    for (size_t i = index; i + 1 < doc->count; ++i) doc->lines[i] = doc->lines[i + 1];
    --doc->count;
    return 1;
}

static void display_document(const Document *doc) {
    if (doc->count == 0) {
        puts("[Document is empty]");
        return;
    }
    for (size_t i = 0; i < doc->count; ++i)
        printf("%zu | %s\n", i + 1, doc->lines[i]);
}

static int save_file(const Document *doc, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    for (size_t i = 0; i < doc->count; ++i)
        fprintf(file, "%s\n", doc->lines[i]);
    int ok = (fclose(file) == 0);
    return ok;
}

static int load_file(Document *doc, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;

    Document temp;
    init_document(&temp);
    char buffer[MAX_LINE_LEN + 2];

    while (fgets(buffer, sizeof(buffer), file)) {
        size_t len = strlen(buffer);
        if (len && buffer[len - 1] == '\n') buffer[--len] = '\0';
        if (len && buffer[len - 1] == '\r') buffer[--len] = '\0';
        if (!insert_line(&temp, temp.count + 1, buffer)) {
            free_document(&temp);
            fclose(file);
            return 0;
        }
    }
    if (ferror(file)) {
        free_document(&temp);
        fclose(file);
        return 0;
    }
    fclose(file);
    free_document(doc);
    *doc = temp;
    return 1;
}

static void search_text(const Document *doc, const char *needle) {
    int found = 0;
    if (!needle || !*needle) {
        puts("Search text cannot be empty.");
        return;
    }
    for (size_t i = 0; i < doc->count; ++i) {
        if (strstr(doc->lines[i], needle)) {
            printf("Found on line %zu: %s\n", i + 1, doc->lines[i]);
            found = 1;
        }
    }
    if (!found) puts("No matches found.");
}

static int replace_in_line(char *line, const char *old_text, const char *new_text) {
    size_t old_len = strlen(old_text), new_len = strlen(new_text);
    if (old_len == 0) return 0;
    char result[MAX_LINE_LEN + 1];
    size_t used = 0;
    int replacements = 0;
    const char *cursor = line;

    while (*cursor) {
        const char *match = strstr(cursor, old_text);
        size_t chunk = match ? (size_t)(match - cursor) : strlen(cursor);
        if (used + chunk > MAX_LINE_LEN) return -1;
        memcpy(result + used, cursor, chunk);
        used += chunk;
        if (!match) break;
        if (used + new_len > MAX_LINE_LEN) return -1;
        memcpy(result + used, new_text, new_len);
        used += new_len;
        cursor = match + old_len;
        ++replacements;
    }
    result[used] = '\0';
    if (replacements) strcpy(line, result);
    return replacements;
}

static void replace_text(Document *doc, const char *old_text, const char *new_text, int one_line, size_t line_number) {
    if (!*old_text) {
        puts("Search text cannot be empty.");
        return;
    }
    if (one_line && (line_number < 1 || line_number > doc->count)) {
        puts("Invalid line number.");
        return;
    }
    int total = 0;
    size_t start = one_line ? line_number - 1 : 0;
    size_t end = one_line ? line_number : doc->count;
    for (size_t i = start; i < end; ++i) {
        int result = replace_in_line(doc->lines[i], old_text, new_text);
        if (result < 0) {
            printf("Replacement skipped on line %zu: result would exceed %d characters.\n", i + 1, MAX_LINE_LEN);
        } else {
            total += result;
        }
    }
    printf("Replacements made: %d\n", total);
}

static void show_stats(const Document *doc) {
    size_t words = 0;
    int in_word = 0;
    for (size_t i = 0; i < doc->count; ++i) {
        for (const unsigned char *p = (const unsigned char *)doc->lines[i]; *p; ++p) {
            if (isspace(*p)) in_word = 0;
            else if (!in_word) { ++words; in_word = 1; }
        }
        in_word = 0;
    }
    printf("Lines: %zu\nWords: %zu\n", doc->count, words);
}

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

static int read_line_input(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) return 0;
    trim_newline(buffer);
    return 1;
}

static int parse_line_number(const char *s, size_t *number) {
    char *end = NULL;
    if (!s || !*s || *s == '-') return 0;
    unsigned long value = strtoul(s, &end, 10);
    if (*end != '\0' || value == 0) return 0;
    *number = (size_t)value;
    return 1;
}

static void print_help(void) {
    puts("\nCommands:");
    puts("  insert <line>  - insert a line; then type its text");
    puts("  delete <line>  - delete a line");
    puts("  display       - show the document");
    puts("  save <file>   - save to a text file");
    puts("  load <file>   - replace document with a text file");
    puts("  search        - search for a phrase");
    puts("  replace       - replace phrase in one line or entire document");
    puts("  stats         - show line and word counts");
    puts("  help          - show this help");
    puts("  quit          - exit the editor");
    puts("Line numbers start at 1. Maximum: 1000 lines, 1024 chars per line.\n");
}

int main(int argc, char **argv) {
    Document doc;
    init_document(&doc);

    if (argc > 1) {
        if (load_file(&doc, argv[1])) printf("Loaded %zu lines from %s\n", doc.count, argv[1]);
        else printf("Could not load %s; starting with an empty document.\n", argv[1]);
    }

    printf("Simple Line Editor (C)\nType 'help' for commands.\n");
    char input[INPUT_LEN], text[MAX_LINE_LEN + 1];

    while (1) {
        if (!read_line_input("editor> ", input, sizeof(input))) break;
        char command[32] = {0}, argument[INPUT_LEN] = {0};
        int parts = sscanf(input, "%31s %2047[^\n]", command, argument);
        if (parts <= 0) continue;

        if (strcmp(command, "insert") == 0) {
            size_t line_no;
            if (parts < 2 || !parse_line_number(argument, &line_no)) {
                puts("Usage: insert <line-number>");
                continue;
            }
            if (!read_line_input("Text: ", text, sizeof(text))) break;
            puts(insert_line(&doc, line_no, text) ? "Line inserted." : "Insert failed: invalid position, limit reached, or out of memory.");
        } else if (strcmp(command, "delete") == 0) {
            size_t line_no;
            if (parts < 2 || !parse_line_number(argument, &line_no)) puts("Usage: delete <line-number>");
            else puts(delete_line(&doc, line_no) ? "Line deleted." : "Invalid line number.");
        } else if (strcmp(command, "display") == 0) {
            display_document(&doc);
        } else if (strcmp(command, "save") == 0) {
            if (parts < 2) puts("Usage: save <filename>");
            else puts(save_file(&doc, argument) ? "File saved." : "Could not save file.");
        } else if (strcmp(command, "load") == 0) {
            if (parts < 2) puts("Usage: load <filename>");
            else puts(load_file(&doc, argument) ? "File loaded." : "Could not load file; current document unchanged.");
        } else if (strcmp(command, "search") == 0) {
            if (!read_line_input("Search phrase: ", text, sizeof(text))) break;
            search_text(&doc, text);
        } else if (strcmp(command, "replace") == 0) {
            char old_text[MAX_LINE_LEN + 1], new_text[MAX_LINE_LEN + 1], scope[32];
            if (!read_line_input("Replace in (line/all): ", scope, sizeof(scope))) break;
            size_t line_no = 0;
            int one_line = strcmp(scope, "line") == 0;
            if (!one_line && strcmp(scope, "all") != 0) {
                puts("Choose 'line' or 'all'.");
                continue;
            }
            if (one_line) {
                char number_text[32];
                if (!read_line_input("Line number: ", number_text, sizeof(number_text)) ||
                    !parse_line_number(number_text, &line_no)) {
                    puts("Invalid line number.");
                    continue;
                }
            }
            if (!read_line_input("Text to find: ", old_text, sizeof(old_text)) ||
                !read_line_input("Replace with: ", new_text, sizeof(new_text))) break;
            replace_text(&doc, old_text, new_text, one_line, line_no);
        } else if (strcmp(command, "stats") == 0) {
            show_stats(&doc);
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            break;
        } else {
            puts("Unknown command. Type 'help' to see available commands.");
        }
    }

    free_document(&doc);
    puts("Goodbye.");
    return 0;
}
