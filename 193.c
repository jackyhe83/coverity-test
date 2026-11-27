/* CWE-193 Off-by-one Error
 * Coverity 检查器: OVERRUN
 * 期望: bad_193 应被报出（很多工具会漏）
 */
int bad_193(void)
{
    int buf[10];
    int i;
    for (i = 0; i <= 10; i++) {   /* buf[10] 越界 */
        buf[i] = 0;
    }
    return buf[0];
}
