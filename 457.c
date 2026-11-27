/* CWE-457 使用未初始化变量
 * Coverity 检查器: UNINIT
 * 期望: bad_457 应被报出; good_457 不应被报出
 */
int bad_457(int cond)
{
    int x;
    if (cond) {
        x = 1;
    }
    return x;                    /* cond 为假时返回未初始化值 */
}

int good_457(int cond)
{
    int x = 0;
    if (cond) {
        x = 1;
    }
    return x;
}
