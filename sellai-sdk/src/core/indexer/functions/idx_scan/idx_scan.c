// idx_scan — recursive directory walk / рекурсивний обхід каталогів
// Libraries
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
// Scripts
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
static int skip_dir(const char *name) {
    return name[0] == '.' || strcmp(name, "node_modules") == 0 || strcmp(name, "build") == 0 ||
           strcmp(name, "build_root") == 0 || strcmp(name, "dist") == 0 || strcmp(name, "out") == 0;
}
static int wanted_file(const char *name) {
    const char *dot = strrchr(name, '.');
    if (!dot) return 0;
    return strcmp(dot, ".c") == 0 || strcmp(dot, ".h") == 0 || strcmp(dot, ".md") == 0 || strcmp(dot, ".ts") == 0;
}
static int is_keyword(const char *s) {
    static const char *kw[] = {"if", "for", "while", "switch", "return", "sizeof", "else", "do"};
    for (size_t i = 0; i < sizeof kw / sizeof kw[0]; i++) if (strcmp(s, kw[i]) == 0) return 1;
    return 0;
}
static void extract_symbols(Indexer *idx, const char *rel, const char *text) {
    const char *p = text;
    while (*p) {
        const char *line = p;
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        if (len > 0 && line[0] != '#' && !(line[0] == '/' && line[1] == '/')) {
            for (size_t i = 0; i + 1 < len; i++) {
                if (line[i] == '(' && i > 0 && (isalnum((unsigned char)line[i - 1]) || line[i - 1] == '_')) {
                    size_t end = i;
                    size_t start = end;
                    while (start > 0 && (isalnum((unsigned char)line[start - 1]) || line[start - 1] == '_')) start--;
                    size_t n = end - start;
                    if (n >= 3 && n < SDK_SYM_SIZE && idx->sym_count < SDK_MAX_SYMS) {
                        char name[SDK_SYM_SIZE];
                        memcpy(name, line + start, n);
                        name[n] = 0;
                        if (!is_keyword(name) && (start == 0 || !(isalnum((unsigned char)line[start - 1]) || line[start - 1] == '_' || line[start - 1] == '.' || line[start - 1] == '>'))) {
                            Symbol *s = &idx->syms[idx->sym_count++];
                            memcpy(s->name, name, n);
                            s->name[n] = 0;
                            size_t rl = strlen(rel);
                            if (rl >= SDK_PATH_SIZE) rl = SDK_PATH_SIZE - 1;
                            memcpy(s->file, rel, rl);
                            s->file[rl] = 0;
                        }
                    }
                    break;
                }
            }
        }
        p = nl ? nl + 1 : p + len;
    }
}
static SellStatus walk(Indexer *idx, const char *root, const char *rel) {
    char dirpath[SDK_PATH_SIZE * 2];
    if (rel[0]) snprintf(dirpath, sizeof dirpath, "%s/%s", root, rel);
    else snprintf(dirpath, sizeof dirpath, "%s", root);
    DIR *d = opendir(dirpath);
    if (!d) return SDK_ERR_IO;
    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        char child[SDK_PATH_SIZE * 2];
        if (rel[0]) snprintf(child, sizeof child, "%s/%s", rel, e->d_name);
        else snprintf(child, sizeof child, "%s", e->d_name);
        char full[SDK_PATH_SIZE * 4];
        snprintf(full, sizeof full, "%s/%s", root, child);
        DIR *sub = opendir(full);
        if (sub) {
            closedir(sub);
            if (!skip_dir(e->d_name)) walk(idx, root, child);
        } else if (wanted_file(e->d_name) && idx->file_count < SDK_MAX_FILES) {
            char text[SDK_EXCERPT_SIZE * 4];
            FILE *f = fopen(full, "rb");
            if (!f) continue;
            size_t n = fread(text, 1, sizeof text - 1, f);
            fclose(f);
            text[n] = 0;
            size_t cl = strlen(child);
            if (cl >= SDK_PATH_SIZE) cl = SDK_PATH_SIZE - 1;
            memcpy(idx->files[idx->file_count], child, cl);
            idx->files[idx->file_count][cl] = 0;
            idx->file_count++;
            fb_register(idx->fb, idx->files[idx->file_count - 1], full);
            extract_symbols(idx, idx->files[idx->file_count - 1], text);
        }
    }
    closedir(d);
    return SDK_OK;
}
SellStatus idx_scan(Indexer *idx, const char *root) {
    if (!idx || !idx->ready || !root) return SDK_ERR_INVALID;
    idx->file_count = 0;
    idx->sym_count = 0;
    return walk(idx, root, "");
}
