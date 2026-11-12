Okay, we know the Sieve of Eratosthenes now, but we still don't know how to use it for prime factorization.

Well, there is a pretty neat trick. We'll modify the Sieve array into an SPF array, which is basically the smallest prime factor of a number.
Now, to find the prime factorization of a number x
, we'll do the following steps:
Divide x
 by lpf[x]
, which is basically its lowest prime factor.
Now, repeat step 1 again for (x/lpf[x])
, which is the new number we obtained after dividing x
 by lpf[x]
.
Keep doing this process until the number becomes 1.
At most, we can divide a number log2(X)
 times. Hence, the prime factorization time complexity decreases significantly.
// 1) Fill Lowest Prime Factor of number array
// 2) For a number X, keep dividing by itself by lpf[X] and replacing X = X / lpf[X]

vector<int> lpf(maxn + 1, 1);
for (int i = 2; i <= maxn; i++) {
    if (lpf[i] == 1) {
        lpf[i] = i;
        for (int j = i * i; j <= maxn; j += i) {
            if(lpf[j]==1) lpf[j] = i;
        }
    }
}

// now to factorize
while (num != 1) {
    cout << lpf[num] << " ";
    num /= lpf[num];
}
