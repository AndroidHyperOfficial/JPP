// Java++ 1.0 Self-Hosted Bootstrap Compiler (bootstrap.c)
// Generated from jpp.jpp + jpp_std.jpp

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>
#include <regex.h>
#include <pthread.h>
#include <sys/stat.h>
#include <termios.h>

// ==========================================
// 1. Strings & Interpolation (jpp_std)
// ==========================================
typedef struct String String;
struct String {
    char* data;
    int64_t len;
};

String String_from(char* raw) {
    int64_t len = raw ? (int64_t)strlen(raw) : 0;
    char* buf = (char*)malloc((size_t)len + 1);
    if (raw) memcpy(buf, raw, (size_t)len);
    buf[len] = '\0';
    String s = { buf, len };
    return s;
}

String String_concat(String *self, String other) {
    int64_t total = self->len + other.len;
    char* buf = (char*)malloc((size_t)total + 1);
    if (self->data) memcpy(buf, self->data, (size_t)self->len);
    if (other.data) memcpy(buf + self->len, other.data, (size_t)other.len);
    buf[total] = '\0';
    String s = { buf, total };
    return s;
}

String jpp_fmt(char* fmt, ...) {
    char buf[4096];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    return String_from(buf);
}

void jpp_print_cstr(char* s) { printf("%s\n", s ? s : "null"); }
void jpp_print_jstr(String s) { printf("%s\n", s.data ? s.data : ""); }
void jpp_print_int(int64_t v) { printf("%lld\n", (long long)v); }
void jpp_print_float(double v) { printf("%g\n", v); }
void jpp_print_bool(bool v) { printf("%s\n", v ? "true" : "false"); }

#define println(x) _Generic((x), \
    char*: jpp_print_cstr, \
    const char*: jpp_print_cstr, \
    String: jpp_print_jstr, \
    double: jpp_print_float, \
    float: jpp_print_float, \
    bool: jpp_print_bool, \
    default: jpp_print_int)(x)

// ==========================================
// 2. Collections: IntList, StringList & Map
// ==========================================
typedef int64_t (*JppMapFn)(int64_t);
typedef bool (*JppFilterFn)(int64_t);

typedef struct IntList IntList;
struct IntList {
    int64_t* items;
    int64_t len;
    int64_t cap;
};

IntList IntList_new(void) {
    IntList l = { (int64_t*)calloc(16, sizeof(int64_t)), 0, 16 };
    return l;
}

void IntList_push(IntList *self, int64_t val) {
    if (self->len >= self->cap) {
        self->cap = self->cap ? self->cap * 2 : 16;
        self->items = (int64_t*)realloc(self->items, (size_t)self->cap * sizeof(int64_t));
    }
    self->items[self->len++] = val;
}

int64_t IntList_get(IntList *self, int64_t idx) {
    if (idx < 0 || idx >= self->len) {
        fprintf(stderr, "panic: index %lld out of bounds (len %lld)\n", (long long)idx, (long long)self->len);
        exit(1);
    }
    return self->items[idx];
}

IntList IntList_map(IntList *self, JppMapFn f) {
    IntList out = IntList_new();
    for (int64_t i = 0; i < self->len; i++) IntList_push(&out, f(self->items[i]));
    return out;
}

IntList IntList_filter(IntList *self, JppFilterFn f) {
    IntList out = IntList_new();
    for (int64_t i = 0; i < self->len; i++) {
        if (f(self->items[i])) IntList_push(&out, self->items[i]);
    }
    return out;
}

typedef struct StringList StringList;
struct StringList {
    String* items;
    int64_t len;
    int64_t cap;
};

StringList StringList_new(void) {
    StringList l = { (String*)calloc(16, sizeof(String)), 0, 16 };
    return l;
}

void StringList_push(StringList *self, char* val) {
    if (self->len >= self->cap) {
        self->cap = self->cap ? self->cap * 2 : 16;
        self->items = (String*)realloc(self->items, (size_t)self->cap * sizeof(String));
    }
    self->items[self->len++] = String_from(val);
}

String StringList_get(StringList *self, int64_t idx) {
    if (idx < 0 || idx >= self->len) return String_from("");
    return self->items[idx];
}

typedef struct Map Map;
struct Map {
    char* keys[256];
    char* vals[256];
    int64_t len;
};

Map Map_new(void) {
    Map m;
    memset(&m, 0, sizeof(Map));
    return m;
}

void Map_set(Map *self, char* k, char* v) {
    for (int64_t i = 0; i < self->len; i++) {
        if (strcmp(self->keys[i], k) == 0) {
            free(self->vals[i]);
            self->vals[i] = strdup(v);
            return;
        }
    }
    if (self->len < 256) {
        self->keys[self->len] = strdup(k);
        self->vals[self->len] = strdup(v);
        self->len++;
    }
}

char* Map_get(Map *self, char* k) {
    for (int64_t i = 0; i < self->len; i++) {
        if (strcmp(self->keys[i], k) == 0) return self->vals[i];
    }
    return "";
}

bool Map_has(Map *self, char* k) {
    for (int64_t i = 0; i < self->len; i++) {
        if (strcmp(self->keys[i], k) == 0) return true;
    }
    return false;
}

// ==========================================
// 3. Result Error Handling (`ok`, `err`, `?`)
// ==========================================
typedef struct Result Result;
struct Result {
    bool is_ok;
    char* value;
    char* error;
};

Result ok(char* val) {
    Result r = { true, val ? strdup(val) : strdup(""), "" };
    return r;
}

Result err(char* msg) {
    Result r = { false, "", msg ? strdup(msg) : strdup("error") };
    return r;
}

char* jpp_try(Result r) {
    if (!r.is_ok) {
        fprintf(stderr, "error: %s\n", r.error);
        exit(1);
    }
    return r.value;
}

// ==========================================
// 4. File I/O, Shell, CLI Args & Time
// ==========================================
Result file_read(char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return err("cannot open file");
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = (char*)malloc((size_t)sz + 1);
    fread(buf, 1, (size_t)sz, f);
    buf[sz] = '\0';
    fclose(f);
    return ok(buf);
}

bool file_write(char* path, char* content) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;
    fwrite(content, 1, strlen(content), f);
    fclose(f);
    return true;
}

String sh(char* cmd) {
    FILE* p = popen(cmd, "r");
    if (!p) return String_from("");
    char* out = (char*)calloc(65536, 1);
    size_t total = 0;
    size_t n = 0;
    while ((n = fread(out + total, 1, 1024, p)) > 0 && total + n < 65535) {
        total += n;
    }
    pclose(p);
    String s = { out, (int64_t)total };
    return s;
}

static int jpp_argc = 0;
static char** jpp_argv = NULL;

bool args_flag(char* name) {
    for (int i = 1; i < jpp_argc; i++) {
        if (strcmp(jpp_argv[i], name) == 0) return true;
    }
    return false;
}

char* args_opt(char* name, char* fallback) {
    for (int i = 1; i + 1 < jpp_argc; i++) {
        if (strcmp(jpp_argv[i], name) == 0) return jpp_argv[i + 1];
    }
    return fallback;
}

int64_t time_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + (int64_t)ts.tv_nsec / 1000000;
}

void time_sleep_ms(int64_t ms) {
    usleep((useconds_t)(ms * 1000));
}

// ==========================================
// 5. Regex, JSON, HTTP & Concurrency
// ==========================================
bool regex_match(char* pattern, char* text) {
    regex_t re;
    if (regcomp(&re, pattern, REG_EXTENDED | REG_NOSUB) != 0) return false;
    int rc = regexec(&re, text, 0, NULL, 0);
    regfree(&re);
    return rc == 0;
}

Map json_parse(char* raw) {
    Map m = Map_new();
    if (!raw) return m;
    char* p = raw;
    while (*p) {
        char* k1 = strchr(p, '"');
        if (!k1) break;
        char* k2 = strchr(k1 + 1, '"');
        if (!k2) break;
        char key[128] = {0};
        size_t klen = (size_t)(k2 - (k1 + 1));
        if (klen >= sizeof(key)) klen = sizeof(key) - 1;
        memcpy(key, k1 + 1, klen);
        char* colon = strchr(k2 + 1, ':');
        if (!colon) break;
        p = colon + 1;
        while (*p == ' ' || *p == '\t' || *p == '\n') p++;
        char val[512] = {0};
        if (*p == '"') {
            char* v2 = strchr(p + 1, '"');
            if (!v2) break;
            size_t vlen = (size_t)(v2 - (p + 1));
            if (vlen >= sizeof(val)) vlen = sizeof(val) - 1;
            memcpy(val, p + 1, vlen);
            p = v2 + 1;
        } else {
            size_t vi = 0;
            while (*p && *p != ',' && *p != '}' && *p != '\n' && vi < sizeof(val) - 1) {
                val[vi++] = *p++;
            }
        }
        Map_set(&m, key, val);
    }
    return m;
}

String json_stringify(Map m) {
    char buf[8192];
    strcpy(buf, "{");
    for (int64_t i = 0; i < m.len; i++) {
        char pair[512];
        snprintf(pair, sizeof(pair), "%s\"%s\":\"%s\"", i > 0 ? "," : "", m.keys[i], m.vals[i]);
        strncat(buf, pair, sizeof(buf) - strlen(buf) - 2);
    }
    strcat(buf, "}");
    return String_from(buf);
}

String http_get(char* url) {
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "curl -fsSL \"%s\"", url);
    return sh(cmd);
}

String http_post(char* url, char* body) {
    char cmd[2048];
    snprintf(cmd, sizeof(cmd), "curl -fsSL -X POST -H 'Content-Type: application/json' -d '%s' \"%s\"", body, url);
    return sh(cmd);
}

typedef struct Channel Channel;
struct Channel {
    int64_t queue[256];
    int64_t head;
    int64_t tail;
    pthread_mutex_t lock;
};

Channel Channel_new(void) {
    Channel ch;
    memset(&ch, 0, sizeof(Channel));
    pthread_mutex_init(&ch.lock, NULL);
    return ch;
}

void Channel_send(Channel *self, int64_t val) {
    pthread_mutex_lock(&self->lock);
    self->queue[self->tail % 256] = val;
    self->tail++;
    pthread_mutex_unlock(&self->lock);
}

int64_t Channel_recv(Channel *self) {
    while (true) {
        pthread_mutex_lock(&self->lock);
        if (self->head < self->tail) {
            int64_t v = self->queue[self->head % 256];
            self->head++;
            pthread_mutex_unlock(&self->lock);
            return v;
        }
        pthread_mutex_unlock(&self->lock);
        usleep(100);
    }
}

// ==========================================
// 6. Lexer & Compiler Frontend (jpp.jpp)
// ==========================================
typedef enum {
    TK_EOF, TK_IDENT, TK_INT, TK_FLOAT, TK_STRING, TK_PREPROC,
    TK_FN, TK_LET, TK_MUT, TK_STRUCT, TK_IMPL, TK_ENUM,
    TK_IF, TK_ELSE, TK_FOR, TK_IN, TK_WHILE, TK_RETURN,
    TK_MATCH, TK_DEFER, TK_TEST, TK_BENCH, TK_IMPORT,
    TK_TRUE, TK_FALSE, TK_SELF,
    TK_LPAREN, TK_RPAREN, TK_LBRACE, TK_RBRACE, TK_LBRACK, TK_RBRACK,
    TK_COLON, TK_SEMI, TK_COMMA, TK_DOT, TK_DOTDOT, TK_ARROW, TK_FATARROW,
    TK_PIPE, TK_QMARK, TK_OP
} TokenKind;

typedef struct Token Token;
struct Token {
    TokenKind kind;
    char lexeme[512];
    int64_t line;
    int64_t col;
};

typedef struct Lexer Lexer;
struct Lexer {
    char* src;
    size_t pos;
    int64_t line;
    int64_t col;
};

void Lexer_init(Lexer *self, char* source) {
    self->src = source;
    self->pos = 0;
    self->line = 1;
    self->col = 1;
}

Token Lexer_next(Lexer *self) {
    Token t;
    memset(&t, 0, sizeof(Token));
    while (self->src[self->pos]) {
        char c = self->src[self->pos];
        if (c == ' ' || c == '\t' || c == '\r') {
            self->pos++;
            self->col++;
            continue;
        }
        if (c == '\n') {
            self->pos++;
            self->line++;
            self->col = 1;
            continue;
        }
        if (c == '/' && self->src[self->pos + 1] == '/') {
            while (self->src[self->pos] && self->src[self->pos] != '\n') self->pos++;
            continue;
        }
        break;
    }

    t.line = self->line;
    t.col = self->col;
    char c = self->src[self->pos];
    if (!c) { t.kind = TK_EOF; return t; }

    if (c == '#' && self->col == 1) {
        size_t n = 0;
        while (self->src[self->pos] && self->src[self->pos] != '\n' && n < 510) {
            if (self->src[self->pos] == '\\' && self->src[self->pos + 1] == '\n') {
                t.lexeme[n++] = self->src[self->pos++];
                t.lexeme[n++] = self->src[self->pos++];
                self->line++;
                self->col = 1;
                continue;
            }
            t.lexeme[n++] = self->src[self->pos++];
            self->col++;
        }
        t.lexeme[n] = '\0';
        t.kind = TK_PREPROC;
        return t;
    }

    if (c == '\'') {
        int64_t start = (int64_t)self->pos;
        self->pos++; self->col++;
        if (self->src[self->pos] == '\\') { self->pos += 2; self->col += 2; }
        else { self->pos++; self->col++; }
        if (self->src[self->pos] == '\'') { self->pos++; self->col++; }
        int64_t len = (int64_t)self->pos - start;
        strncpy(t.lexeme, self->src + start, (size_t)len);
        t.lexeme[len] = '\0';
        t.kind = TK_INT;
        return t;
    }

    if (c == '"') {
        self->pos++;
        self->col++;
        size_t n = 0;
        while (self->src[self->pos] && self->src[self->pos] != '"' && n < 510) {
            if (self->src[self->pos] == '\\' && self->src[self->pos + 1]) {
                t.lexeme[n++] = self->src[self->pos++];
            }
            t.lexeme[n++] = self->src[self->pos++];
            self->col++;
        }
        if (self->src[self->pos] == '"') { self->pos++; self->col++; }
        t.lexeme[n] = '\0';
        t.kind = TK_STRING;
        return t;
    }

    if (isdigit((unsigned char)c)) {
        size_t n = 0;
        bool is_flt = false;
        if (c == '0' && (self->src[self->pos + 1] == 'x' || self->src[self->pos + 1] == 'X')) {
            t.lexeme[n++] = self->src[self->pos++];
            t.lexeme[n++] = self->src[self->pos++];
            self->col += 2;
            while (isxdigit((unsigned char)self->src[self->pos]) && n < 510) {
                t.lexeme[n++] = self->src[self->pos++];
                self->col++;
            }
            t.lexeme[n] = '\0';
            t.kind = TK_INT;
            return t;
        }
        while ((isdigit((unsigned char)self->src[self->pos]) || (self->src[self->pos] == '.' && self->src[self->pos + 1] != '.')) && n < 510) {
            if (self->src[self->pos] == '.') is_flt = true;
            t.lexeme[n++] = self->src[self->pos++];
            self->col++;
        }
        t.lexeme[n] = '\0';
        t.kind = is_flt ? TK_FLOAT : TK_INT;
        return t;
    }

    if (isalpha((unsigned char)c) || c == '_') {
        size_t n = 0;
        while ((isalnum((unsigned char)self->src[self->pos]) || self->src[self->pos] == '_') && n < 510) {
            t.lexeme[n++] = self->src[self->pos++];
            self->col++;
        }
        t.lexeme[n] = '\0';
        if (strcmp(t.lexeme, "fn") == 0) t.kind = TK_FN;
        else if (strcmp(t.lexeme, "let") == 0) t.kind = TK_LET;
        else if (strcmp(t.lexeme, "mut") == 0) t.kind = TK_MUT;
        else if (strcmp(t.lexeme, "struct") == 0) t.kind = TK_STRUCT;
        else if (strcmp(t.lexeme, "impl") == 0) t.kind = TK_IMPL;
        else if (strcmp(t.lexeme, "enum") == 0) t.kind = TK_ENUM;
        else if (strcmp(t.lexeme, "if") == 0) t.kind = TK_IF;
        else if (strcmp(t.lexeme, "else") == 0) t.kind = TK_ELSE;
        else if (strcmp(t.lexeme, "for") == 0) t.kind = TK_FOR;
        else if (strcmp(t.lexeme, "in") == 0) t.kind = TK_IN;
        else if (strcmp(t.lexeme, "while") == 0) t.kind = TK_WHILE;
        else if (strcmp(t.lexeme, "return") == 0) t.kind = TK_RETURN;
        else if (strcmp(t.lexeme, "match") == 0) t.kind = TK_MATCH;
        else if (strcmp(t.lexeme, "defer") == 0) t.kind = TK_DEFER;
        else if (strcmp(t.lexeme, "test") == 0) t.kind = TK_TEST;
        else if (strcmp(t.lexeme, "bench") == 0) t.kind = TK_BENCH;
        else if (strcmp(t.lexeme, "import") == 0) t.kind = TK_IMPORT;
        else if (strcmp(t.lexeme, "true") == 0) t.kind = TK_TRUE;
        else if (strcmp(t.lexeme, "false") == 0) t.kind = TK_FALSE;
        else if (strcmp(t.lexeme, "self") == 0) t.kind = TK_SELF;
        else t.kind = TK_IDENT;
        return t;
    }

    self->pos++;
    self->col++;
    t.lexeme[0] = c;
    t.lexeme[1] = '\0';
    if (c == '(') t.kind = TK_LPAREN;
    else if (c == ')') t.kind = TK_RPAREN;
    else if (c == '{') t.kind = TK_LBRACE;
    else if (c == '}') t.kind = TK_RBRACE;
    else if (c == '[') t.kind = TK_LBRACK;
    else if (c == ']') t.kind = TK_RBRACK;
    else if (c == ':') t.kind = TK_COLON;
    else if (c == ';') t.kind = TK_SEMI;
    else if (c == ',') t.kind = TK_COMMA;
    else if (c == '|') t.kind = TK_PIPE;
    else if (c == '?') t.kind = TK_QMARK;
    else if (c == '.' && self->src[self->pos] == '.' && self->src[self->pos + 1] == '.') {
        self->pos += 2; self->col += 2; strcpy(t.lexeme, "..."); t.kind = TK_OP; return t;
    } else if (c == '.' && self->src[self->pos] == '.') {
        self->pos++; self->col++;
        strcpy(t.lexeme, "..");
        t.kind = TK_DOTDOT;
    } else if (c == '.') t.kind = TK_DOT;
    else if (c == '-' && self->src[self->pos] == '>') {
        self->pos++; self->col++;
        strcpy(t.lexeme, "->");
        t.kind = TK_ARROW;
    } else if (c == '=' && self->src[self->pos] == '>') {
        self->pos++; self->col++;
        strcpy(t.lexeme, "=>");
        t.kind = TK_FATARROW;
    } else {
        t.kind = TK_OP;
    }
    return t;
}

char* map_type(char* t) {
    if (strcmp(t, "int") == 0) return "int64_t";
    if (strcmp(t, "float") == 0) return "double";
    if (strcmp(t, "bool") == 0) return "bool";
    if (strcmp(t, "string") == 0) return "String";
    if (strcmp(t, "List") == 0) return "IntList";
    return t;
}

void emit_interpolated_string(FILE* out, char* raw) {
    if (!strchr(raw, '{')) {
        fprintf(out, "\"%s\"", raw);
        return;
    }
    char fmt[2048] = {0};
    char args[2048] = {0};
    size_t fi = 0;
    const char* p = raw;
    while (*p) {
        if (*p == '{') {
            const char* end = strchr(p + 1, '}');
            if (end) {
                char expr[256] = {0};
                size_t elen = (size_t)(end - (p + 1));
                if (elen >= sizeof(expr)) elen = sizeof(expr) - 1;
                memcpy(expr, p + 1, elen);
                fmt[fi++] = '%';
                fmt[fi++] = 's';
                if (args[0] != '\0') strcat(args, ", ");
                strcat(args, expr);
                p = end + 1;
                continue;
            }
        }
        fmt[fi++] = *p++;
    }
    fprintf(out, "jpp_fmt(\"%s\", %s)", fmt, args);
}

typedef struct CompilerState CompilerState;
struct CompilerState {
    char active_struct[128];
    char structs[64][128];
    int64_t struct_count;
    char defer_stmts[32][512];
    int64_t defer_count;
    char test_names[64][128];
    int64_t test_count;
    bool test_mode;
};

void CompilerState_register_struct(CompilerState *self, char* name) {
    if (self->struct_count < 64) {
        strcpy(self->structs[self->struct_count++], name);
    }
}

void CompilerState_emit_tokens(CompilerState *self, Token* toks, int64_t count, FILE* out, char* search_dir) {
    int64_t i = 0;
    int64_t brace_depth = 0;
    while (i < count && toks[i].kind != TK_EOF) {
        if (toks[i].kind == TK_PREPROC) {
            fprintf(out, "%s\n", toks[i].lexeme);
            i++;
            continue;
        }

        if (toks[i].kind == TK_IMPORT && i + 1 < count && toks[i + 1].kind == TK_IDENT) {
            char mod_path[512];
            snprintf(mod_path, sizeof(mod_path), "%s/%s.jpp", search_dir, toks[i + 1].lexeme);
            FILE* mf = fopen(mod_path, "rb");
            if (!mf) {
                const char* home = getenv("HOME");
                snprintf(mod_path, sizeof(mod_path), "%s/jpp-compiler/%s.jpp", home ? home : ".", toks[i + 1].lexeme);
                mf = fopen(mod_path, "rb");
            }
            if (!mf) {
                snprintf(mod_path, sizeof(mod_path), "libs/%s.jpp", toks[i + 1].lexeme);
                mf = fopen(mod_path, "rb");
            }
            if (mf) {
                fseek(mf, 0, SEEK_END);
                long sz = ftell(mf);
                fseek(mf, 0, SEEK_SET);
                char* mbuf = (char*)malloc((size_t)sz + 1);
                fread(mbuf, 1, (size_t)sz, mf);
                mbuf[sz] = '\0';
                fclose(mf);

                Lexer mlx;
                Lexer_init(&mlx, mbuf);
                Token* mtoks = (Token*)calloc(16384, sizeof(Token));
                int64_t mcnt = 0;
                while (mcnt < 16383) {
                    mtoks[mcnt] = Lexer_next(&mlx);
                    if (mtoks[mcnt].kind == TK_EOF) break;
                    mcnt++;
                }
                CompilerState_emit_tokens(self, mtoks, mcnt, out, search_dir);
                free(mtoks);
                free(mbuf);
            }
            i += 2;
            if (i < count && toks[i].kind == TK_SEMI) i++;
            continue;
        }

        if (toks[i].kind == TK_ENUM && i + 2 < count && toks[i + 1].kind == TK_IDENT && toks[i + 2].kind == TK_LBRACE) {
            char* ename = toks[i + 1].lexeme;
            fprintf(out, "typedef enum {\n");
            i += 3;
            while (i < count && toks[i].kind != TK_RBRACE) {
                fprintf(out, "%s", toks[i].lexeme);
                if (toks[i].kind == TK_COMMA) fprintf(out, "\n");
                i++;
            }
            fprintf(out, "\n} %s;\n", ename);
            if (i < count && toks[i].kind == TK_RBRACE) i++;
            continue;
        }

        if (toks[i].kind == TK_STRUCT && i + 2 < count && toks[i + 1].kind == TK_IDENT && toks[i + 2].kind == TK_LBRACE) {
            char* sname = toks[i + 1].lexeme;
            CompilerState_register_struct(self, sname);
            fprintf(out, "typedef struct %s %s;\nstruct %s {\n", sname, sname, sname);
            i += 3;
            while (i < count && toks[i].kind != TK_RBRACE) {
                if (toks[i].kind == TK_IDENT && i + 2 < count && toks[i + 1].kind == TK_COLON) {
                    char* fname = toks[i].lexeme;
                    char* ftype = map_type(toks[i + 2].lexeme);
                    fprintf(out, "    %s", ftype);
                    i += 3;
                    while (i < count && toks[i].kind == TK_OP && strcmp(toks[i].lexeme, "*") == 0) {
                        fprintf(out, "*");
                        i++;
                    }
                    fprintf(out, " %s", fname);
                    while (i < count && toks[i].kind == TK_LBRACK) {
                        fprintf(out, "[");
                        i++;
                        while (i < count && toks[i].kind != TK_RBRACK) {
                            fprintf(out, "%s", toks[i].lexeme);
                            i++;
                        }
                        if (i < count && toks[i].kind == TK_RBRACK) { fprintf(out, "]"); i++; }
                    }
                    fprintf(out, ";\n");
                    if (i < count && (toks[i].kind == TK_SEMI || toks[i].kind == TK_COMMA)) i++;
                } else {
                    i++;
                }
            }
            fprintf(out, "};\n");
            if (i < count && toks[i].kind == TK_RBRACE) i++;
            continue;
        }

        if (toks[i].kind == TK_IMPL && i + 2 < count && toks[i + 1].kind == TK_IDENT && toks[i + 2].kind == TK_LBRACE) {
            strcpy(self->active_struct, toks[i + 1].lexeme);
            brace_depth = 0;
            i += 3;
            continue;
        }

        if (self->active_struct[0] != '\0' && toks[i].kind == TK_RBRACE && brace_depth == 0) {
            self->active_struct[0] = '\0';
            i++;
            continue;
        }

        if (toks[i].kind == TK_TEST && i + 2 < count && toks[i + 1].kind == TK_STRING && toks[i + 2].kind == TK_LBRACE) {
            int64_t tid = self->test_count;
            if (self->test_count < 64) strcpy(self->test_names[self->test_count++], toks[i + 1].lexeme);
            fprintf(out, "void jpp_test_%lld(void) {\n", (long long)tid);
            i += 3;
            brace_depth++;
            continue;
        }

        if (toks[i].kind == TK_BENCH && i + 2 < count && toks[i + 1].kind == TK_STRING && toks[i + 2].kind == TK_LBRACE) {
            fprintf(out, "{\nint64_t _b_start = time_now_ms(); const char* _b_name = \"%s\";\n", toks[i + 1].lexeme);
            i += 3;
            int64_t depth = 1;
            int64_t b_start = i;
            while (i < count && depth > 0) {
                if (toks[i].kind == TK_LBRACE) depth++;
                else if (toks[i].kind == TK_RBRACE) {
                    depth--;
                    if (depth == 0) { i++; break; }
                }
                i++;
            }
            CompilerState_emit_tokens(self, toks + b_start, (i - 1) - b_start, out, search_dir);
            fprintf(out, "\nprintf(\"[bench] %%s: %%lld ms\\n\", _b_name, (long long)(time_now_ms() - _b_start));\n}\n");
            continue;
        }

        if (toks[i].kind == TK_DEFER) {
            i++;
            char dbuf[512] = {0};
            while (i < count && toks[i].kind != TK_SEMI) {
                if (toks[i].kind == TK_STRING) {
                    strcat(dbuf, "\"");
                    strcat(dbuf, toks[i].lexeme);
                    strcat(dbuf, "\"");
                } else {
                    strcat(dbuf, toks[i].lexeme);
                }
                strcat(dbuf, " ");
                i++;
            }
            if (i < count && toks[i].kind == TK_SEMI) i++;
            if (self->defer_count < 32) strcpy(self->defer_stmts[self->defer_count++], dbuf);
            continue;
        }

        if (toks[i].kind == TK_FN && i + 1 < count && toks[i + 1].kind == TK_IDENT) {
            char* fn_name = toks[i + 1].lexeme;
            i += 2;
            char params_buf[1024] = {0};
            if (i < count && toks[i].kind == TK_LPAREN) {
                i++;
                bool first_p = true;
                while (i < count && toks[i].kind != TK_RPAREN) {
                    if (!first_p) strcat(params_buf, ", ");
                    first_p = false;
                    if (toks[i].kind == TK_SELF && self->active_struct[0] != '\0') {
                        strcat(params_buf, self->active_struct);
                        strcat(params_buf, " *self");
                        i++;
                    } else if (toks[i].kind == TK_IDENT && i + 2 < count && toks[i + 1].kind == TK_COLON) {
                        char* pname = toks[i].lexeme;
                        char* ptype = map_type(toks[i + 2].lexeme);
                        strcat(params_buf, ptype);
                        i += 3;
                        while (i < count && toks[i].kind == TK_OP && strcmp(toks[i].lexeme, "*") == 0) {
                            strcat(params_buf, "*");
                            i++;
                        }
                        strcat(params_buf, " ");
                        strcat(params_buf, pname);
                    } else {
                        strcat(params_buf, toks[i].lexeme);
                        i++;
                    }
                    if (i < count && toks[i].kind == TK_COMMA) i++;
                }
                if (i < count && toks[i].kind == TK_RPAREN) i++;
            }

            char ret_type[128] = "void";
            if (i < count && toks[i].kind == TK_ARROW && i + 1 < count) {
                strcpy(ret_type, map_type(toks[i + 1].lexeme));
                i += 2;
                while (i < count && toks[i].kind == TK_OP && strcmp(toks[i].lexeme, "*") == 0) {
                    strcat(ret_type, "*");
                    i++;
                }
            }

            if (strcmp(fn_name, "main") == 0 && self->active_struct[0] == '\0') {
                if (self->test_mode) {
                    fprintf(out, "int jpp_user_main(int argc, char **argv) {\n    jpp_argc = argc; jpp_argv = argv;\n");
                } else {
                    fprintf(out, "int main(int argc, char **argv) {\n    jpp_argc = argc; jpp_argv = argv;\n");
                }
                if (i < count && toks[i].kind == TK_LBRACE) { brace_depth++; i++; }
            } else if (self->active_struct[0] != '\0') {
                fprintf(out, "%s %s_%s(%s)", ret_type, self->active_struct, fn_name, params_buf[0] ? params_buf : "void");
            } else {
                fprintf(out, "%s %s(%s)", ret_type, fn_name, params_buf[0] ? params_buf : "void");
            }
            continue;
        }

        if ((toks[i].kind == TK_LET || toks[i].kind == TK_MUT) && i + 1 < count && toks[i + 1].kind == TK_IDENT) {
            char* vname = toks[i + 1].lexeme;
            if (i + 3 < count && toks[i + 2].kind == TK_COLON) {
                char* vtype = map_type(toks[i + 3].lexeme);
                fprintf(out, "%s", vtype);
                i += 4;
                while (i < count && toks[i].kind == TK_OP && strcmp(toks[i].lexeme, "*") == 0) {
                    fprintf(out, "*");
                    i++;
                }
                fprintf(out, " %s", vname);
            } else {
                fprintf(out, "__auto_type %s", vname);
                i += 2;
            }
            continue;
        }

        if (toks[i].kind == TK_FOR && i + 5 < count && toks[i + 1].kind == TK_IDENT && toks[i + 2].kind == TK_IN) {
            char* iter = toks[i + 1].lexeme;
            char* start_expr = toks[i + 3].lexeme;
            if (toks[i + 4].kind == TK_DOTDOT) {
                char end_expr[256];
                snprintf(end_expr, sizeof(end_expr), "%s", toks[i + 5].lexeme);
                int64_t k = i + 6;
                while (k + 1 < count && toks[k].kind == TK_DOT && toks[k + 1].kind == TK_IDENT) {
                    strncat(end_expr, ".", sizeof(end_expr) - strlen(end_expr) - 1);
                    strncat(end_expr, toks[k + 1].lexeme, sizeof(end_expr) - strlen(end_expr) - 1);
                    k += 2;
                }
                fprintf(out, "for (int64_t %s = %s; %s < %s; %s++)", iter, start_expr, iter, end_expr, iter);
                i = k;
                continue;
            }
        }

        if (toks[i].kind == TK_SELF && i + 3 < count && toks[i + 1].kind == TK_DOT && toks[i + 3].kind == TK_LPAREN && self->active_struct[0] != '\0') {
            fprintf(out, "%s_%s(self", self->active_struct, toks[i + 2].lexeme);
            i += 4;
            if (i < count && toks[i].kind != TK_RPAREN) fprintf(out, ", ");
            continue;
        }

        if (toks[i].kind == TK_SELF && i + 2 < count && toks[i + 1].kind == TK_DOT) {
            fprintf(out, "self->%s", toks[i + 2].lexeme);
            i += 3;
            continue;
        }

        if (toks[i].kind == TK_IDENT && i + 1 < count && toks[i + 1].kind == TK_LPAREN) {
            int64_t scan = i + 2, d = 1;
            while (scan < count && d > 0) {
                if (toks[scan].kind == TK_LPAREN) d++;
                else if (toks[scan].kind == TK_RPAREN) d--;
                scan++;
            }
            if (scan < count && toks[scan].kind == TK_QMARK) { fprintf(out, "jpp_try("); }
        }

        if (toks[i].kind == TK_IDENT && i + 3 < count && toks[i + 1].kind == TK_DOT && toks[i + 2].kind == TK_IDENT && toks[i + 3].kind == TK_LPAREN) {
            char* obj = toks[i].lexeme;
            char* meth = toks[i + 2].lexeme;
            if (strcmp(obj, "File") == 0) { fprintf(out, "file_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "Args") == 0) { fprintf(out, "args_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "Time") == 0) { fprintf(out, "time_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "Regex") == 0) { fprintf(out, "regex_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "Json") == 0) { fprintf(out, "json_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "Http") == 0) { fprintf(out, "http_%s(", meth); i += 4; continue; }
            if (strcmp(obj, "IntList") == 0 || strcmp(obj, "StringList") == 0 || strcmp(obj, "Map") == 0 || strcmp(obj, "Channel") == 0 || strcmp(obj, "String") == 0) {
                fprintf(out, "%s_%s(", obj, meth);
                i += 4;
                continue;
            }
            char* stype = "IntList";
            if (strcmp(obj, "m") == 0 || strcmp(obj, "parsed") == 0 || strcmp(obj, "map") == 0) stype = "Map";
            else if (strcmp(obj, "ch") == 0 || strcmp(obj, "chan") == 0) stype = "Channel";
            else if (strcmp(obj, "s") == 0 || strcmp(obj, "str") == 0) stype = "String";
            fprintf(out, "%s_%s(&%s", stype, meth, obj);
            if (i + 4 < count && toks[i + 4].kind != TK_RPAREN) fprintf(out, ", ");
            i += 4;
            continue;
        }

        if (toks[i].kind == TK_STRING) {
            emit_interpolated_string(out, toks[i].lexeme);
            i++;
            continue;
        }

        if (toks[i].kind == TK_LBRACE) {
            brace_depth++;
            fprintf(out, "{\n");
            i++;
            continue;
        }

        if (toks[i].kind == TK_RBRACE) {
            if (brace_depth == 1 && self->defer_count > 0) {
                for (int64_t d = self->defer_count - 1; d >= 0; d--) {
                    fprintf(out, "    %s;\n", self->defer_stmts[d]);
                }
                self->defer_count = 0;
            }
            brace_depth--;
            fprintf(out, "}\n");
            i++;
            continue;
        }

        if (toks[i].kind == TK_SEMI) {
            if (i > 0 && toks[i - 1].kind == TK_QMARK) fprintf(out, ")");
            fprintf(out, ";\n");
            i++;
            continue;
        }

        fprintf(out, "%s", toks[i].lexeme);
        if (toks[i].kind == TK_STRUCT || toks[i].kind == TK_ENUM || toks[i].kind == TK_IDENT ||
            toks[i].kind == TK_INT || toks[i].kind == TK_FLOAT || toks[i].kind == TK_RETURN ||
            toks[i].kind == TK_ELSE || toks[i].kind == TK_TRUE || toks[i].kind == TK_FALSE) {
            fprintf(out, " ");
        }
        i++;
    }
}

// ==========================================
// 7. CLI, TUI Editor & Subcommands (jpp 1.0)
// ==========================================
void get_stem(char* path, char* out, size_t max_len) {
    const char* slash = strrchr(path, '/');
    const char* base = slash ? slash + 1 : path;
    strncpy(out, base, max_len - 1);
    out[max_len - 1] = '\0';
    char* dot = strrchr(out, '.');
    if (dot) *dot = '\0';
}

bool compile_jpp_file(char* input_path, char* output_bin, char* target_arch, bool check_only, bool test_mode) {
    FILE* in = fopen(input_path, "rb");
    if (!in) {
        fprintf(stderr, "error: cannot open '%s'\n", input_path);
        return false;
    }
    fseek(in, 0, SEEK_END);
    long sz = ftell(in);
    fseek(in, 0, SEEK_SET);
    char* src = (char*)malloc((size_t)sz + 1);
    fread(src, 1, (size_t)sz, in);
    src[sz] = '\0';
    fclose(in);

    char search_dir[512] = ".";
    const char* slash = strrchr(input_path, '/');
    if (slash) {
        size_t dlen = (size_t)(slash - input_path);
        if (dlen >= sizeof(search_dir)) dlen = sizeof(search_dir) - 1;
        memcpy(search_dir, input_path, dlen);
        search_dir[dlen] = '\0';
    }

    Lexer lx;
    Lexer_init(&lx, src);
    Token* toks = (Token*)calloc(32768, sizeof(Token));
    int64_t count = 0;
    while (count < 32767) {
        toks[count] = Lexer_next(&lx);
        if (toks[count].kind == TK_EOF) break;
        count++;
    }

    const char* pfx = getenv("PREFIX") ? getenv("PREFIX") : "/tmp";
    char ir_file[512];
    if (getenv("PREFIX")) {
        snprintf(ir_file, sizeof(ir_file), "%s/tmp/jpp_build.c", pfx);
    } else {
        snprintf(ir_file, sizeof(ir_file), "/tmp/jpp_build.c");
    }
    FILE* out = fopen(ir_file, "w");
    if (!out) {
        fprintf(stderr, "error: cannot write temp IR %s\n", ir_file);
        return false;
    }

    CompilerState state;
    memset(&state, 0, sizeof(CompilerState));
    state.test_mode = test_mode;
    CompilerState_emit_tokens(&state, toks, count, out, search_dir);

    if (test_mode) {
        fprintf(out, "\nint main(void) {\n");
        for (int64_t t = 0; t < state.test_count; t++) {
            fprintf(out, "    printf(\"[test] %s ... \"); jpp_test_%lld(); printf(\"ok\\n\");\n", state.test_names[t], (long long)t);
        }
        fprintf(out, "    return 0;\n}\n");
    }
    fclose(out);

    char cmd[1024];
    if (check_only) {
        snprintf(cmd, sizeof(cmd), "clang -fsyntax-only -Wno-everything \"%s\"", ir_file);
    } else if (strcmp(target_arch, "native") != 0) {
        snprintf(cmd, sizeof(cmd), "clang -O3 -target %s-linux-gnu -Wno-everything -pthread \"%s\" -o \"%s\"", target_arch, ir_file, output_bin);
    } else {
        snprintf(cmd, sizeof(cmd), "clang -O3 -Wno-everything -pthread \"%s\" -o \"%s\"", ir_file, output_bin);
    }

    int rc = system(cmd);
    remove(ir_file);
    free(toks);
    free(src);
    return rc == 0;
}

static struct termios jpp_orig_termios;
void jpp_tui_disable_raw(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &jpp_orig_termios);
    printf("\x1b[?25h\x1b[0m\n");
}

void jpp_tui_edit(char* filename) {
    char lines[512][512];
    memset(lines, 0, sizeof(lines));
    int line_count = 1;
    FILE* f = fopen(filename, "r");
    if (f) {
        line_count = 0;
        while (line_count < 512 && fgets(lines[line_count], 512, f)) {
            lines[line_count][strcspn(lines[line_count], "\r\n")] = '\0';
            line_count++;
        }
        if (line_count == 0) line_count = 1;
        fclose(f);
    }
    tcgetattr(STDIN_FILENO, &jpp_orig_termios);
    atexit(jpp_tui_disable_raw);
    struct termios raw = jpp_orig_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    int cx = 0, cy = 0;
    char status[128] = "Ctrl+S: Save | Ctrl+Q: Quit";
    while (1) {
        printf("\x1b[2J\x1b[H");
        printf("\x1b[7m jpp edit - %s (%d lines) | %s \x1b[0m\r\n", filename, line_count, status);
        for (int i = 0; i < line_count; i++) {
            printf("\x1b[90m%3d |\x1b[0m %s\r\n", i + 1, lines[i]);
        }
        printf("\x1b[%d;%dH", cy + 2, cx + 7);
        fflush(stdout);
        char c;
        if (read(STDIN_FILENO, &c, 1) != 1) break;
        if (c == 17) break;
        if (c == 19) {
            FILE* out = fopen(filename, "w");
            if (out) {
                for (int i = 0; i < line_count; i++) fprintf(out, "%s\n", lines[i]);
                fclose(out);
                snprintf(status, sizeof(status), "saved %s", filename);
            }
        } else if (c == '\r' || c == '\n') {
            if (line_count < 511) {
                for (int i = line_count; i > cy + 1; i--) strcpy(lines[i], lines[i - 1]);
                strcpy(lines[cy + 1], &lines[cy][cx]);
                lines[cy][cx] = '\0';
                line_count++; cy++; cx = 0;
            }
        } else if (c == 127 || c == 8) {
            if (cx > 0) {
                memmove(&lines[cy][cx - 1], &lines[cy][cx], strlen(&lines[cy][cx]) + 1);
                cx--;
            } else if (cy > 0) {
                int prev_len = (int)strlen(lines[cy - 1]);
                strncat(lines[cy - 1], lines[cy], 511 - (size_t)prev_len);
                for (int i = cy; i < line_count - 1; i++) strcpy(lines[i], lines[i + 1]);
                line_count--; cy--; cx = prev_len;
            }
        } else if (c == '\x1b') {
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1 && seq[0] == '[') {
                if (seq[1] == 'A' && cy > 0) cy--;
                if (seq[1] == 'B' && cy < line_count - 1) cy++;
                if (seq[1] == 'C' && cx < (int)strlen(lines[cy])) cx++;
                if (seq[1] == 'D' && cx > 0) cx--;
                if (cx > (int)strlen(lines[cy])) cx = (int)strlen(lines[cy]);
            }
        } else if (c >= 32 && c <= 126) {
            int len = (int)strlen(lines[cy]);
            if (len < 510) {
                memmove(&lines[cy][cx + 1], &lines[cy][cx], (size_t)(len - cx + 1));
                lines[cy][cx] = c;
                cx++;
            }
        }
    }
}

void init_project(char* name) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "mkdir -p \"%s/src\" \"%s/libs\"", name, name);
    system(cmd);

    char main_p[512];
    snprintf(main_p, sizeof(main_p), "%s/src/main.jpp", name);
    FILE* f = fopen(main_p, "w");
    fprintf(f, "import jpp_std;\n\nfn main() {\n    let items = IntList_new();\n    items.push(10);\n    items.push(20);\n    for i in 0..items.len {\n        println(items.get(i));\n    }\n}\n\ntest \"math_check\" {\n    let x = 2 + 2;\n    if (x != 4) exit(1);\n}\n");
    fclose(f);

    char deps_p[512];
    snprintf(deps_p, sizeof(deps_p), "%s/jpp.deps", name);
    FILE* d = fopen(deps_p, "w");
    fprintf(d, "# Java++ dependencies\n");
    fclose(d);
    printf("created %s/\n", name);
}

void run_repl(void) {
    printf("jpp 1.0 (exit to quit)\n");
    char line[1024];
    const char* pfx = getenv("PREFIX");
    char r_src[512], r_bin[512];
    if (pfx) {
        snprintf(r_src, sizeof(r_src), "%s/tmp/jpp_repl.jpp", pfx);
        snprintf(r_bin, sizeof(r_bin), "%s/tmp/jpp_repl_bin", pfx);
    } else {
        snprintf(r_src, sizeof(r_src), "/tmp/jpp_repl.jpp");
        snprintf(r_bin, sizeof(r_bin), "/tmp/jpp_repl_bin");
    }

    while (1) {
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) break;
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, "exit") == 0 || strcmp(line, "quit") == 0) break;
        if (line[0] == '\0') continue;

        FILE* tmp = fopen(r_src, "w");
        if (!tmp) { perror("fopen"); continue; }
        if (strstr(line, "println") || strchr(line, ';')) {
            fprintf(tmp, "import jpp_std;\nfn main() {\n    %s;\n}\n", line);
        } else {
            fprintf(tmp, "import jpp_std;\nfn main() {\n    println(%s);\n}\n", line);
        }
        fclose(tmp);

        if (compile_jpp_file(r_src, r_bin, "native", false, false)) {
            system(r_bin);
        }
        remove(r_src);
        remove(r_bin);
    }
}

int main(int argc, char **argv) {
    jpp_argc = argc;
    jpp_argv = argv;
    if (argc < 2) {
        printf("jpp 1.0\n");
        printf("commands:\n");
        printf("  jpp <file.jpp> [-o out] [--target arch]\n");
        printf("  jpp run [file.jpp]\n");
        printf("  jpp check <file.jpp>\n");
        printf("  jpp test [file.jpp]\n");
        printf("  jpp add <git-url>\n");
        printf("  jpp repl\n");
        printf("  jpp edit <file.jpp>\n");
        printf("  jpp init <project>\n");
        return 0;
    }

    if (strcmp(argv[1], "repl") == 0) {
        run_repl();
        return 0;
    }

    if (strcmp(argv[1], "edit") == 0 && argc >= 3) {
        jpp_tui_edit(argv[2]);
        return 0;
    }

    if (strcmp(argv[1], "init") == 0 && argc >= 3) {
        init_project(argv[2]);
        return 0;
    }

    if (strcmp(argv[1], "add") == 0 && argc >= 3) {
        char cmd[1024];
        snprintf(cmd, sizeof(cmd), "mkdir -p libs && git clone --depth 1 \"%s\" libs/$(basename \"%s\" .git) && echo \"%s\" >> jpp.deps", argv[2], argv[2], argv[2]);
        return system(cmd);
    }

    if (strcmp(argv[1], "check") == 0 && argc >= 3) {
        if (compile_jpp_file(argv[2], "", "native", true, false)) {
            printf("ok: %s\n", argv[2]);
            return 0;
        }
        return 1;
    }

    if (strcmp(argv[1], "test") == 0) {
        char* target = (argc >= 3) ? argv[2] : "src/main.jpp";
        const char* pfx = getenv("PREFIX");
        char tbin[512];
        if (pfx) {
            snprintf(tbin, sizeof(tbin), "%s/tmp/jpp_test_runner", pfx);
        } else {
            snprintf(tbin, sizeof(tbin), "/tmp/jpp_test_runner");
        }
        if (!compile_jpp_file(target, tbin, "native", false, true)) return 1;
        int rc = system(tbin);
        remove(tbin);
        return rc;
    }

    if (strcmp(argv[1], "run") == 0) {
        char* target = (argc >= 3) ? argv[2] : "src/main.jpp";
        char stem[256];
        get_stem(target, stem, sizeof(stem));
        char out_path[300];
        snprintf(out_path, sizeof(out_path), "./%s", stem);
        if (!compile_jpp_file(target, out_path, "native", false, false)) return 1;
        return system(out_path);
    }

    char stem[256];
    get_stem(argv[1], stem, sizeof(stem));
    char out_path[300];
    snprintf(out_path, sizeof(out_path), "./%s", stem);
    char target_arch[64] = "native";

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            snprintf(out_path, sizeof(out_path), "%s", argv[++i]);
        } else if (strcmp(argv[i], "--target") == 0 && i + 1 < argc) {
            snprintf(target_arch, sizeof(target_arch), "%s", argv[++i]);
        }
    }

    if (!compile_jpp_file(argv[1], out_path, target_arch, false, false)) return 1;
    printf("built %s\n", out_path);
    return 0;
}
