/* CWE-401 资源泄漏（含错误返回路径泄漏）
 * Coverity 检查器: RESOURCE_LEAK
 * 期望: bad_401 应被报出; good_401 不应被报出
 */
#include <stdio.h>

#define F401 "/tmp/cwe401_a.txt"

int bad_401(void)
{
    FILE *f = fopen(F401, "r");
    if (f == NULL) {
        return -1;
    }
    if (ferror(f)) {
        return -1;               /* 未 fclose 即返回，句柄泄漏 */
    }
    fclose(f);
    return 0;
}

int good_401(void)
{
    FILE *f = fopen(F401, "r");
    if (f == NULL) {
        return -1;
    }
    if (ferror(f)) {
        fclose(f);               /* 先释放再返回 */
        return -1;
    }
    fclose(f);
    return 0;
}
