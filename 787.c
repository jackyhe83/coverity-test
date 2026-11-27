/* CWE-787 / CWE-120 数组越界写、缓冲区溢出
 * Coverity 检查器: OVERRUN / STRING_OVERFLOW
 * 期望: bad_787 应被报出; good_787 不应被报出
 */
#include <stdio.h>
#include <string.h>

int bad_787(const char *user_input)
{
    char buf[16];
    strcpy(buf, user_input);     /* 输入长度 > 15 时越界写 */
    return (int)strlen(buf);
}

int good_787(const char *user_input)
{
    char buf[16];
    snprintf(buf, sizeof(buf), "%s", user_input);
    return (int)strlen(buf);
}
