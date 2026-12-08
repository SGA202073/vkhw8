int* buildPrefixSum(int* arr, int n)
{
    int* prefixSum = new int[n];
    prefixSum[0] = arr[0];
    for(int i = 1; i < n; i++)
        prefixSum[i] = prefixSum[i - 1] + arr[i];
    return prefixSum;
}
int findMaxLenhght(int* arr, int n)
{
    if(n == 0)
        return 0;
    int* trans = new int[n];
    for( int i = 0; i < n; i++)
        trans[i] = (arr[i] == 1) ? 1 : -1;
    int* prefixSum = buildPrefixSum(trans, n);
    std::unordered_map<int, int> first;
    first[0] = -1;
    int best = 0;
    for (int i = 0; i < n; i++)
    {
        int p = prefixSum[i];
        auto it = first.find(p);
        if(it != first.end())
        {
            int len = i - it->second;
            if (len > best)
                best = len;
        }
        else
            first[p] = i;
    }
    delete[] trans;
    delete[] prefixSum;
    return best;
}
/*замена 0 на -1 делается чтобы при одинаковом вхождении 0  и 1
их сумма равнялась 0 и тогда надо просто искать одинаковые
префиксные суммы. далее мы ищем первую суммы с таким же значением,
чтобы найти макисимальную длину и перезаписываем best пока не дойдем до конца
( в целом не неписано было, что надо пояснять... решил так)*/