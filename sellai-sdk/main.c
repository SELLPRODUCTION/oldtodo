// main.c — demo host CLI / демо-хост CLI
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "sellai.h"
#include "app/core/app/app_init/app_init.h"
#include "app/core/program/program_init/program_init.h"
#include "app/core/enviroment/enviroment_init/enviroment_init.h"
int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: sellai-host <repo-path> <question...>\n");
        printf("env: OLLAMA_URL (default http://127.0.0.1:11434), SELLAI_MODEL\n");
        return 1;
    }
    const char *repo = argv[1];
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
