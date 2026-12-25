/* Crown 0.1 - uso: crown jogo.crown */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raylib.h"

#define MAX 1000

typedef struct {
    char w[4][128];   /* palavras da linha */
    int n, line, end; /* end: onde o bloco termina */
} Cmd;

static Cmd code[MAX];
static int total = 0;
static float px = 100, py = 100, ps = 50;
static Color cor = GOLD;

static void erro(int line, const char *msg) {
    printf("Crown: erro na linha %d: %s\n", line, msg);
    exit(1);
}

static int is(int i, const char *name) { return strcmp(code[i].w[0], name) == 0; }
static int num(int i, int k) { return atoi(code[i].w[k]); }

/* separa a linha em palavras; texto entre aspas conta como uma */
static void split(char *s, Cmd *c) {
    while (c->n < 4) {
        s += strspn(s, " \t\r\n");
        if (!*s) return;
        const char *sep = " \t\r\n";
        if (*s == '"') { s++; sep = "\""; }
        size_t len = strcspn(s, sep);
        snprintf(c->w[c->n++], 128, "%.*s", (int)len, s);
        s += len;
        if (*s) s++;
    }
}

static void load(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { printf("Crown: nao achei o arquivo %s\n", path); exit(1); }
    char buf[512];
    int stack[MAX], top = 0, line = 0;
    while (fgets(buf, sizeof buf, f)) {
        line++;
        Cmd c = {0};
        c.line = line;
        split(buf, &c);
        if (c.n == 0 || c.w[0][0] == '#') continue;
        if (total == MAX) erro(line, "codigo grande demais");
        code[total] = c;
        int i = total++;
        int need = is(i, "game") || is(i, "player") || is(i, "text") ? 4
                 : is(i, "if") || is(i, "move") ? 3
                 : is(i, "color") ? 2
                 : is(i, "loop") || is(i, "end") ? 1 : 0;
        if (!need) erro(line, "comando desconhecido");
        if (c.n < need) erro(line, "faltam informacoes");
        if (is(i, "loop") || is(i, "if")) stack[top++] = i;
        if (is(i, "end")) {
            if (!top) erro(line, "end sobrando");
            code[stack[--top]].end = i;
        }
    }
    fclose(f);
    if (top) erro(code[stack[top - 1]].line, "faltou o end");
}

static int key(int i) {
    const char *k = code[i].w[2];
    if (!strcmp(k, "right")) return KEY_RIGHT;
    if (!strcmp(k, "left")) return KEY_LEFT;
    if (!strcmp(k, "up")) return KEY_UP;
    if (!strcmp(k, "down")) return KEY_DOWN;
    if (!strcmp(k, "space")) return KEY_SPACE;
    erro(code[i].line, "tecla desconhecida");
    return 0;
}

static Color color(int i) {
    const char *c = code[i].w[1];
    if (!strcmp(c, "red")) return RED;
    if (!strcmp(c, "blue")) return BLUE;
    if (!strcmp(c, "green")) return GREEN;
    if (!strcmp(c, "gold")) return GOLD;
    if (!strcmp(c, "pink")) return PINK;
    if (!strcmp(c, "white")) return WHITE;
    erro(code[i].line, "cor desconhecida");
    return WHITE;
}

/* executa os comandos de 'from' ate antes de 'to' */
static void run(int from, int to) {
    for (int i = from; i < to; i++) {
        if (is(i, "player")) { px = num(i, 1); py = num(i, 2); ps = num(i, 3); }
        else if (is(i, "color")) cor = color(i);
        else if (is(i, "move")) { px += num(i, 1); py += num(i, 2); }
        else if (is(i, "text")) DrawText(code[i].w[1], num(i, 2), num(i, 3), 20, cor);
        else if (is(i, "if")) {
            if (IsKeyDown(key(i))) run(i + 1, code[i].end);
            i = code[i].end;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { printf("Uso: crown jogo.crown\n"); return 1; }
    load(argv[1]);

    int game = -1, loop = -1;
    for (int i = 0; i < total; i++) {
        if (is(i, "game") && game < 0) game = i;
        if (is(i, "loop") && loop < 0) loop = i;
    }
    if (game < 0 || loop < 0) { printf("Crown: preciso de 'game' e 'loop'\n"); return 1; }

    InitWindow(num(game, 1), num(game, 2), code[game].w[3]);
    SetTargetFPS(60);
    run(0, loop); /* comandos de preparo */

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        run(loop + 1, code[loop].end);
        DrawRectangle((int)px, (int)py, (int)ps, (int)ps, cor);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}