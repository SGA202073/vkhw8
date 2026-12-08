#include<unordered_map>
int* buildPrefixSum(int* nums, int n)
{
    int* prefixSum = new int[n];
    prefixSum[0] = nums[0];
    for(int i = 1; i < n; i++)
        prefixSum[i] = prefixSum[i - 1] + nums[i];
    return prefixSum;
}
int subarraySum(int* nums, int n, int k)
{
    if(n == 0)
        return 0;
    int* prefixSum = buildPrefixSum(nums, n);
    std::unordered_map<int, int> count;
    count[0] = 1;
    int result = 0;
    for(int i = 0; i < n; i++)
    {
        int target = prefixSum[i] - k;
        if(count.find(target) != count.end())
            result += count[target];
        count[prefixSum[i]]++;
    }
    delete[] prefixSum;
    return result;
}
/* используем функцию buildPrefixSum из первой задачи, 
чтобы явно построить массив префиксных сумм. 
сумма подмассива от l до r равна k тогда и только тогда,
 когда prefixSum[r] - prefixSum[l-1] = k. 
отсюда следует, что prefixSum[l-1] = prefixSum[r] - k. 
идем по массиву prefixSum и используем хеш-таблицу,
 чтобы считать, сколько раз уже встречалась нужная нам сумма. 
для каждого prefixSum[i] вычисляем target = prefixSum[i] - k
 и прибавляем к ответу количество вхождений target в таблицу. 
затем добавляем текущую prefixSum[i] в таблицу. 
сложность O(N) по времени и O(N) по памяти */