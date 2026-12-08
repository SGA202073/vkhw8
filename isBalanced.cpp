#include <string>
bool isBalanced(const std::string& s)
{
    int n = (int)s.size();
    if (n == 0)
        return true;
    int* trans = new int[n];
    for (int i = 0; i < n; i++)
        trans[i] = (s[i] == '(') ? 1 : -1;
    int* prefixSum = buildPrefixSum(trans, n);
    bool ok = true;
    for (int i = 0; i < n; i++)
        if (prefixSum[i] < 0)
        {
            ok = false;
            break;
        }
    if (prefixSum[n - 1] != 0)
        ok = false;
    delete[] trans;
    delete[] prefixSum;
    return ok;
}
/*используем префиксные суммы для отслеживания баланса. 
считаем открывающую скобку за +1, а закрывающую за -1. 
идем по строке и накапливаем сумму. если на каком-то шаге 
баланс стал меньше 0, значит закрывающих скобок больше, 
чем открывающих на этом префиксе, то есть последовательность некорректна. 
в конце проверяем, что итоговый баланс равен 0. это гарантирует, что всех скобок поровну. 
линейное время O(N) и O(N) по памяти */