// main.c — demo host CLI / демо-хост CLI
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#define SLEEP(s) Sleep((DWORD)(s) * 1000)
#else
#include <unistd.h>
#define SLEEP(s) sleep(s)
#endif
// Scripts
#include "sellai.h"
#include "app/core/app/app_init/app_init.h"
#include "app/core/program/program_init/program_init.h"
#include "app/core/enviroment/enviroment_init/enviroment_init.h"
#include "core/vcs/functions/vcs_head/vcs_head.h"
#include "core/vcs/functions/vcs_changes/vcs_changes.h"
#include "core/vcs/functions/vcs_show/vcs_show.h"
#include "core/vcs/functions/vcs_sync/vcs_sync.h"
#include "core/memory/functions/mem_init/mem_init.h"
#include "core/memory/functions/mem_record/mem_record.h"
#include "core/memory/functions/mem_recent/mem_recent.h"
#include "core/knowledge/functions/kb_init/kb_init.h"
#include "core/knowledge/functions/kb_add/kb_add.h"
#include "core/knowledge/functions/kb_find/kb_find.h"
#include "core/graph/state/graph.h"
#include "core/graph/functions/graph_init/graph_init.h"
#include "core/graph/functions/graph_build/graph_build.h"
#include "core/graph/functions/graph_relations/graph_relations.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
static int know_command(const char *repo, int argc, char **argv) {
    const char *cmd = argv[2];
    char out[SDK_VCS_SIZE];
    SellStatus st = SDK_ERR_INVALID;
    if (strcmp(cmd, "journal") == 0) {
        Memory *m = malloc(sizeof(Memory));
        if (!m) { printf("nomem\n"); return 2; }
        st = mem_init(m, repo);
        if (st == SDK_OK) st = mem_recent(m, argc > 3 ? atoi(argv[3]) : 10, out, sizeof out);
        printf("%s\n--- status %d ---\n", st == SDK_OK ? out : "", (int)st);
        free(m);
    } else if (strcmp(cmd, "note") == 0) {
        if (argc < 5) { printf("usage: sellai-host <repo> note <topic> <text...>\n"); return 1; }
        char text[2048];
        text[0] = 0;
        for (int i = 4; i < argc; i++) {
            if (i > 4) strncat(text, " ", sizeof text - strlen(text) - 1);
            strncat(text, argv[i], sizeof text - strlen(text) - 1);
        }
        Knowledge *k = malloc(sizeof(Knowledge));
        if (!k) { printf("nomem\n"); return 2; }
        st = kb_init(k, repo);
        if (st == SDK_OK) st = kb_add(k, argv[3], text, "");
        printf("--- status %d ---\n", (int)st);
        free(k);
    } else if (strcmp(cmd, "notes") == 0) {
        if (argc < 4) { printf("usage: sellai-host <repo> notes <query...>\n"); return 1; }
        Knowledge *k = malloc(sizeof(Knowledge));
        if (!k) { printf("nomem\n"); return 2; }
        st = kb_init(k, repo);
        if (st == SDK_OK) st = kb_find(k, argv[3], out, sizeof out);
        printf("%s\n--- status %d ---\n", st == SDK_OK ? out : "", (int)st);
        free(k);
    } else if (strcmp(cmd, "graph") == 0) {
        if (argc < 4) { printf("usage: sellai-host <repo> graph <path>\n"); return 1; }
        Filebase *fb = malloc(sizeof(Filebase));
        Indexer *idx = malloc(sizeof(Indexer));
        Graph *g = malloc(sizeof(Graph));
        if (!fb || !idx || !g) { printf("nomem\n"); return 2; }
        fb_init(fb, repo);
        st = idx_init(idx, fb);
        if (st == SDK_OK) st = idx_scan(idx, repo);
        if (st == SDK_OK) st = graph_init(g, idx);
        if (st == SDK_OK) st = graph_build(g);
        if (st == SDK_OK) {
            printf("edges: %zu\n", g->count);
            st = graph_relations(g, argv[3], out, sizeof out);
            printf("%s\n", out);
        }
        printf("--- status %d ---\n", (int)st);
        free(g);
        free(idx);
        free(fb);
    } else {
        return 1;
    }
    return st == SDK_OK ? 0 : 4;
}
static int vcs_command(const char *repo, int argc, char **argv) {
    const char *cmd = argv[2];
    char out[SDK_VCS_SIZE];
    SellStatus st = SDK_ERR_INVALID;
    if (strcmp(cmd, "head") == 0) {
        st = vcs_head(repo, out, sizeof out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "sync") == 0) {
        st = vcs_sync(repo, out, sizeof out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "changes") == 0) {
        int n = argc > 3 ? atoi(argv[3]) : 10;
        st = vcs_changes(repo, n, out, sizeof out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "show") == 0) {
        if (argc < 5) { printf("usage: sellai-host <repo> show <ref> <path>\n"); return 1; }
        st = vcs_show(repo, argv[3], argv[4], out, sizeof out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "watch") == 0) {
        int interval = argc > 3 ? atoi(argv[3]) : 5;
        int ticks = argc > 4 ? atoi(argv[4]) : 0;
        if (interval < 1) interval = 1;
        char prev[SDK_VCS_SIZE] = "";
        for (int i = 0; ticks == 0 || i < ticks; i++) {
            st = vcs_head(repo, out, sizeof out);
            if (st != SDK_OK) { printf("watch: head failed %d\n", (int)st); return 4; }
            if (prev[0] && strcmp(prev, out) != 0) {
                printf("HEAD %s -> %s\n", prev, out);
                char log[SDK_VCS_SIZE];
                if (vcs_changes(repo, 1, log, sizeof log) == SDK_OK) printf("%s\n", log);
                fflush(stdout);
            } else if (!prev[0]) {
                printf("watching %s at %s (every %ds)\n", repo, out, interval);
                fflush(stdout);
            }
            snprintf(prev, sizeof prev, "%s", out);
            SLEEP(interval);
        }
        return 0;
    } else {
        return 1;
    }
    printf("--- status %d ---\n", (int)st);
    return st == SDK_OK ? 0 : 4;
}
static void print_token(const char *t, void *ud) {
    (void)ud;
    fputs(t, stdout);
    fflush(stdout);
}
int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: sellai-host <repo-path> <question...>\n");
        printf("       sellai-host <repo-path> head|sync|changes [n]|show <ref> <path>|watch [sec] [ticks]\n");
        printf("       sellai-host <repo-path> journal [n]|note <topic> <text...>|notes <query>|graph <path>\n");
        printf("       sellai-host <repo-path> stream <question...>\n");
        printf("       sellai-host <repo-path> serve [port]   (env: SELLAI_GITHUB_SECRET)\n");
        printf("env: OLLAMA_URL (default http://127.0.0.1:11434), SELLAI_MODEL\n");
        return 1;
    }
    const char *repo = argv[1];
    if (strcmp(argv[2], "head") == 0 || strcmp(argv[2], "sync") == 0 ||
        strcmp(argv[2], "changes") == 0 || strcmp(argv[2], "show") == 0 ||
        strcmp(argv[2], "watch") == 0) {
        return vcs_command(repo, argc, argv);
    }
    if (strcmp(argv[2], "journal") == 0 || strcmp(argv[2], "note") == 0 ||
        strcmp(argv[2], "notes") == 0 || strcmp(argv[2], "graph") == 0) {
        return know_command(repo, argc, argv);
    }
    int streaming = strcmp(argv[2], "stream") == 0;
    char question[2048];
    question[0] = 0;
    int qstart = streaming ? 3 : 2;
    for (int i = qstart; i < argc; i++) {
        if (i > qstart) strncat(question, " ", sizeof question - strlen(question) - 1);
        strncat(question, argv[i], sizeof question - strlen(question) - 1);
    }
    const char *url = getenv("OLLAMA_URL");
    if (!url || !*url) url = "http://127.0.0.1:11434";
    const char *model = getenv("SELLAI_MODEL");
    if (!model || !*model) model = "qwen3-coder:30b-a3b-q4_K_M";
    AiProgram *prog = program_init(1, "sellai-host", "0.1.0");
    AiApp *app = app_init(1, prog, NULL);
    AiEnviroment *env = enviroment_init(1, "cli", app);
    (void)env;
    AiCore *ai = malloc(sizeof(AiCore));
    if (!ai) { printf("nomem\n"); return 2; }
    SellStatus st = ai_init(ai, repo, url, model);
    if (st != SDK_OK) { printf("ai_init failed: %d (repo: %s)\n", (int)st, repo); free(ai); return 2; }
    printf("index: %zu files, %zu symbols; model: %s\n", ai->idx.file_count, ai->idx.sym_count, model);
    if (strcmp(argv[2], "serve") == 0) {
        int port = argc > 3 ? atoi(argv[3]) : 8788;
        Server *srv = malloc(sizeof(Server));
        if (!srv) { printf("nomem\n"); free(ai); return 2; }
        SellStatus ss = server_init(srv, ai, getenv("SELLAI_GITHUB_SECRET"), port);
        if (ss != SDK_OK) { printf("server_init failed: %d\n", (int)ss); free(srv); free(ai); return 2; }
        ss = server_serve(srv);
        printf("serve stopped: %d\n", (int)ss);
        free(srv);
        free(ai);
        free(app);
        free(prog);
        free(env);
        return 4;
    }
    char out[SDK_ANSWER_SIZE];
    if (streaming) {
        st = ai_ask_stream(ai, question, print_token, NULL, out, sizeof out);
        printf("\n");
    } else {
        st = ai_ask(ai, question, out, sizeof out);
    }
    printf("--- status %d ---\n%s\n", (int)st, out);
    size_t n = 0;
    sdk_functions(&n);
    printf("registry: %zu functions\n", n);
    free(ai);
    free(app);
    free(prog);
    free(env);
    return st == SDK_OK ? 0 : (st == SDK_ERR_NOT_FOUND ? 3 : 4);
}