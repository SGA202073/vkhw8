int* buildPrefixSum(int* arr, int n)
{
    int* prefixSum = new int[n];
    prefixSum[0] = arr[0];
    for(int i = 1; i < n; i++)
        prefixSum[i] = prefixSum[i - 1] + arr[i];
    return prefixSum;
}
int rangeSum(int* prefixSum, int l, int r)
{
    if(l == 0)
        return prefixSum[r];
    return prefixSum[r] - prefixSum[l - 1];
}
int maxSubarraySumK(int* arr, int n, int k)
{
    if(n == 0 || k <= 0 || k > n)
        return 0;
    int* prefixSum = buildPrefixSum(arr, n);
    int max_sum = rangeSum(prefixSum,0, k-1);
    for(int i = 1; i <= n - k; i++)
    {
        int current_sum = rangeSum(prefixSum, i, i + k - 1);
        if(current_sum > max_sum)
            max_sum = current_sum;
    }
    delete[] prefixSum;
    return max_sum;
}
/*buildPrefixSum создает массив префиксных сумм, rangeSum находит сумму
подмассива за О(1) как разность префиксов. Проходим циклом по всем массивам
 длины к, находим их сумму и обновляем максимум, если надо. сложность О(Н) 
  по времени вместо О(Н*К) как обысно при переборе, О(н) по памяти*/