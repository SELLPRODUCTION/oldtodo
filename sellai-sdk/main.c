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
int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: sellai-host <repo-path> <question...>\n");
        printf("       sellai-host <repo-path> head|sync|changes [n]|show <ref> <path>|watch [sec] [ticks]\n");
        printf("env: OLLAMA_URL (default http://127.0.0.1:11434), SELLAI_MODEL\n");
        return 1;
    }
    const char *repo = argv[1];
    if (strcmp(argv[2], "head") == 0 || strcmp(argv[2], "sync") == 0 ||
        strcmp(argv[2], "changes") == 0 || strcmp(argv[2], "show") == 0 ||
        strcmp(argv[2], "watch") == 0) {
        return vcs_command(repo, argc, argv);
    }
    char question[2048];
    question[0] = 0;
    for (int i = 2; i < argc; i++) {
        if (i > 2) strncat(question, " ", sizeof question - strlen(question) - 1);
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
    char out[SDK_ANSWER_SIZE];
    st = ai_ask(ai, question, out, sizeof out);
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