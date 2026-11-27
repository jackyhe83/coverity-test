/* CWE-476 NULL Pointer Dereference
 * Coverity 检查器: NULL_RETURNS / FORWARD_NULL
 * 期望: bad_476 应被报出; good_476 不应被报出
 */
#include <stdlib.h>

int bad_476(void)
{
    char *p = (char *)malloc(64);
    p[0] = 'x';              /* 若 malloc 失败，此处为空指针解引用 */
    free(p);
    return 0;
}

int good_476(void)
{
    char *p = (char *)malloc(64);
    if (p == NULL) {
        return -1;
    }
    p[0] = 'x';
    free(p);
    return 0;
}
