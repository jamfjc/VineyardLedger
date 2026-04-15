#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200
#define FNAME "vineyards.dat"

typedef struct {
    char location[50];
    char site[50];
    char plot[50];
    char grape[50];
    int area;
    char type[50];
    int damage;
} Vineyard;

Vineyard db[MAX];
int n = 0;

void trim(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || s[len-1] == ' '))
        s[--len] = '\0';
}

void readstr(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fgets(buf, size, stdin);
    trim(buf);
}

int readint(const char *prompt) {
    char buf[20];
    char *end;
    printf("%s", prompt);
    fgets(buf, sizeof(buf), stdin);
    return (int)strtol(buf, &end, 10);
}

void load() {
    FILE *f = fopen(FNAME, "r");
    if (!f) return;
    char line[300];
    while (n < MAX && fgets(line, sizeof(line), f)) {
        trim(line);
        if (strlen(line) == 0) continue;
        if (sscanf(line, "%49[^|]|%49[^|]|%49[^|]|%49[^|]|%d|%49[^|]|%d",
            db[n].location, db[n].site, db[n].plot,
            db[n].grape, &db[n].area, db[n].type, &db[n].damage) == 7)
            n++;
    }
    fclose(f);
}

void save() {
    FILE *f = fopen(FNAME, "w");
    if (!f) { printf("Error saving.\n"); return; }
    for (int i = 0; i < n; i++)
        fprintf(f, "%s|%s|%s|%s|%d|%s|%d\n",
            db[i].location, db[i].site, db[i].plot,
            db[i].grape, db[i].area, db[i].type, db[i].damage);
    fclose(f);
}

void print_record(int i) {
    printf("[%d] %s | %s | %s | %s | %d sqf | %s | %d%%\n",
        i+1, db[i].location, db[i].site, db[i].plot,
        db[i].grape, db[i].area, db[i].type, db[i].damage);
}

void fill(Vineyard *v) {
    readstr("Location: ", v->location, 50);
    readstr("Site: ", v->site, 50);
    readstr("Plot: ", v->plot, 50);
    readstr("Grape variety: ", v->grape, 50);
    v->area = readint("Area (sq. fathoms): ");
    readstr("Vineyard type: ", v->type, 50);
    v->damage = readint("Damage %: ");
}

void add() {
    if (n >= MAX) { printf("Storage full.\n"); return; }
    fill(&db[n++]);
    save();
    printf("Record added.\n");
}

void modify() {
    int i = readint("Record number: ");
    if (i < 1 || i > n) { printf("Invalid.\n"); return; }
    fill(&db[i-1]);
    save();
    printf("Updated.\n");
}

void delete() {
    int i = readint("Record number: ");
    if (i < 1 || i > n) { printf("Invalid.\n"); return; }
    for (int j = i-1; j < n-1; j++) db[j] = db[j+1];
    n--;
    save();
    printf("Deleted.\n");
}

void list_all() {
    if (n == 0) { printf("No records.\n"); return; }
    for (int i = 0; i < n; i++) print_record(i);
}

void list_location() {
    char loc[50];
    readstr("Location: ", loc, 50);
    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcasecmp(db[i].location, loc) == 0) { print_record(i); found = 1; }
    if (!found) printf("No results.\n");
}

void list_grape() {
    char grape[50];
    readstr("Grape variety: ", grape, 50);
    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcasecmp(db[i].grape, grape) == 0) { print_record(i); found = 1; }
    if (!found) printf("No results.\n");
}

int main() {
    load();
    char buf[10];
    int choice;
    while (1) {
        printf("\n1. Add\n2. Modify\n3. Delete\n4. List all\n5. List by location\n6. List by grape\n0. Exit\nChoice: ");
        fgets(buf, sizeof(buf), stdin);
        choice = (int)strtol(buf, NULL, 10);
        switch (choice) {
            case 1: add(); break;
            case 2: modify(); break;
            case 3: delete(); break;
            case 4: list_all(); break;
            case 5: list_location(); break;
            case 6: list_grape(); break;
            case 0: printf("Goodbye.\n"); return 0;
            default: printf("Invalid choice. Please enter a number between 0 and 6.\n");
        }
    }
}
