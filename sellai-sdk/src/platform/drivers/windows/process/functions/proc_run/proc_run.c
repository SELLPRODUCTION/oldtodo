// proc_run — CreateProcess argv capture / захопити вивід CreateProcess за argv
// Libraries
#include <windows.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/process/functions/proc_run/proc_run.h"
#include "constants/sdk_constants.h"
static size_t append(char *buf, size_t cap, size_t len, const char *s, size_t n) {
    if (len + n >= cap) n = cap - 1 - len;
    memcpy(buf + len, s, n);
    return len + n;
}
static size_t quote_arg(char *buf, size_t cap, size_t len, const char *arg) {
    len = append(buf, cap, len, "\"", 1);
    size_t bs = 0;
    for (const char *p = arg; *p; p++) {
        if (*p == '\\') { bs++; continue; }
        if (*p == '"') {
            for (size_t i = 0; i < bs * 2 + 1; i++) len = append(buf, cap, len, "\\", 1);
            len = append(buf, cap, len, "\"", 1);
        } else {
            for (size_t i = 0; i < bs; i++) len = append(buf, cap, len, "\\", 1);
            len = append(buf, cap, len, p, 1);
        }
        bs = 0;
    }
    for (size_t i = 0; i < bs * 2; i++) len = append(buf, cap, len, "\\", 1);
    return append(buf, cap, len, "\"", 1);
}
SellStatus proc_run(const char *const argv[], char *out, size_t outsz, int *exitcode) {
    if (!argv || !argv[0] || !out || outsz == 0) return SDK_ERR_INVALID;
    out[0] = 0;
    if (exitcode) *exitcode = -1;
    char cmd[SDK_CMD_SIZE];
    size_t len = 0;
    for (size_t i = 0; argv[i]; i++) {
        if (i) len = append(cmd, sizeof cmd, len, " ", 1);
        len = quote_arg(cmd, sizeof cmd, len, argv[i]);
    }
    cmd[len] = 0;
    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof sa;
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = TRUE;
    HANDLE rd = NULL, wr = NULL;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return SDK_ERR_IO;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOA si;
    ZeroMemory(&si, sizeof si);
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = wr;
    si.hStdError = wr;
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof pi);
    BOOL ok = CreateProcessA(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return SDK_ERR_IO; }
    size_t total = 0;
    DWORD n = 0;
    char drain[4096];
    for (;;) {
        char *dst = total < outsz - 1 ? out + total : drain;
        DWORD cap = (DWORD)(total < outsz - 1 ? outsz - 1 - total : sizeof drain);
        if (!ReadFile(rd, dst, cap, &n, NULL) || n == 0) break;
        if (dst == out) total += n;
    }
    out[total] = 0;
    WaitForSingleObject(pi.hProcess, 60000);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(rd);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (exitcode) *exitcode = (int)code;
    return SDK_OK;
}