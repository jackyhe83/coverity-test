/* CWE-416 释放后使用 / 重复释放
 * Coverity 检查器: USE_AFTER_FREE / DOUBLE_FREE
 * 期望: bad_416 应被报出; good_416 不应被报出
 */
#include <stdlib.h>

struct node {
    int v;
    struct node *next;
};

void bad_416(struct node *n)
{
    int v = n->v;
    free(n);
    n->v = v;                    /* 已释放内存被写 */
}

void good_416(struct node *n)
{
    int v = n->v;
    free(n);
    n = NULL;
    (void)v;
    (void)n;
}
