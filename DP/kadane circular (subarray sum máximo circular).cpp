#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Kadane Classico - O(N) | Maior soma de subarray contiguo NAO-VAZIO (linear).
ll maxSubarraySum(const vector<ll>& arr) {
    ll currMax = arr[0], bestMax = arr[0];
    for (size_t i = 1; i < arr.size(); i++) {
        currMax = max(arr[i], currMax + arr[i]);
        bestMax = max(bestMax, currMax);
    }
    return bestMax;
}

// Kadane Circular - O(N) | Maior soma de subarray contiguo NAO-VAZIO em array circular.
// Ideia: o melhor subarray circular ou nao da a volta (normalSum), ou da a volta nas
// bordas — o que equivale a SomaTotal - MenorSubarrayInterno (totalSum - minSum).
ll maxCircularSum(const vector<ll>& arr) {
    ll totalSum = 0;
    ll currMax = 0, currMin = 0;
    ll maxSum = arr[0], minSum = arr[0];

    for (ll x : arr) {
        currMax = max(currMax + x, x);
        maxSum = max(maxSum, currMax);

        currMin = min(currMin + x, x);
        minSum = min(minSum, currMin);

        totalSum += x;
    }

    // Se todos os elementos sao negativos, totalSum == minSum (subarray vazio proibido):
    // nesse caso a resposta obrigatoriamente e o maior elemento unico (maxSum).
    if (minSum == totalSum) return maxSum;

    return max(maxSum, totalSum - minSum);
}
