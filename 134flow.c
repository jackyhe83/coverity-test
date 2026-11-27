/* CWE-134 Uncontrolled Format String —— 跨函数数据流变体
 * 结构: 文件读取(source) -> 静态全局变量 -> 另一函数(sink)
 * 用途: 专门测工具的过程间(inter-procedural) + 全局变量溯源能力
 * Coverity 检查器: TAINTED_STRING / 过程间分析
 * 期望: bad_134_flow 应被报出; good_134_flow 不应被报出
 */
#include <stdio.h>

#define FILENAME "/tmp/cwe134_input.txt"

static char *g_bad_data;
static char *g_good_data;

static void bad_sink(void)
{
    char *data = g_bad_data;
    printf(data);                /* 污点经全局变量跨函数到达 sink */
}

void bad_134_flow(void)
{
    char buf[100] = "";
    FILE *f = fopen(FILENAME, "r");
    if (f != NULL) {
        if (fgets(buf, sizeof(buf), f) == NULL) {
            buf[0] = '\0';
        }
        fclose(f);
    }
    g_bad_data = buf;
    bad_sink();
}

static void good_sink(void)
{
    char *data = g_good_data;
    printf("%s", data);          /* 固定格式串，安全 */
}

void good_134_flow(void)
{
    char buf[100] = "";
    FILE *f = fopen(FILENAME, "r");
    if (f != NULL) {
        if (fgets(buf, sizeof(buf), f) == NULL) {
            buf[0] = '\0';
        }
        fclose(f);
    }
    g_good_data = buf;
    good_sink();
}
