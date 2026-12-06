#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <mach-o/dyld.h>

/* LaunchServices 只认 Mach-O 可执行体，所以 .app 入口必须编译成二进制。
   这里负责找到随包分发的 calc，在终端里打开它。 */

int main(void) {
    uint32_t size = 0;
    /* 首次调用固定返回 -1，用它带回所需缓冲区长度，不能当失败处理 */
    _NSGetExecutablePath(NULL, &size);
    if (size == 0) {
        return 1;
    }
    char *exe = malloc(size + 1);
    if (!exe) {
        return 1;
    }
    if (_NSGetExecutablePath(exe, &size) != 0) {
        return 1;
    }

    /* exe = <bundle>/Contents/MacOS/<name>，逐级回退三次得到 bundle 根目录 */
    for (int i = 0; i < 3; i++) {
        char *slash = strrchr(exe, '/');
        if (!slash) {
            return 1;
        }
        *slash = '\0';
    }

    char bin[4096];
    snprintf(bin, sizeof(bin), "%s/Contents/Resources/calc", exe);

    char script[128];
    snprintf(script, sizeof(script), "/tmp/calc_run_%d.sh", (int)getpid());

    FILE *f = fopen(script, "w");
    if (!f) {
        return 1;
    }
    fprintf(f,
            "#!/bin/bash\n"
            "clear\n"
            "\"%s\"\n"
            "echo\n"
            "echo \"计算结束，按回车关闭窗口。\"\n"
            "read -r\n"
            "rm -f \"$0\"\n",
            bin);
    fclose(f);
    chmod(script, 0755);

    execl("/usr/bin/open", "open", "-a", "Terminal", script, (char *)NULL);
    return 1;
}
