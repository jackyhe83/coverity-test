/* CWE-134 Uncontrolled Format String
 * Coverity 检查器: TAINTED_STRING (格式串相关)
 * 期望: bad_134 应被报出; good_134 不应被报出
 */
#include <stdio.h>

void bad_134(const char *user_input)
{
    printf(user_input);          /* 输入含 %n 可写内存 */
}

void good_134(const char *user_input)
{
    printf("%s", user_input);
}
