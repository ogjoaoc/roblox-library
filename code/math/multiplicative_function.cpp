int low[N]; // low[x] armazena p^k (a maior potência do menor primo de x)
int f[N], lp[N];
vector<int> primes;

void multiplicative_function() {
    f[1] = 1;
    
    for (int i = 2; i < N; ++i) {
        if (lp[i] == 0) {
            lp[i] = i;
            primes.push_back(i);
            low[i] = i;
            f[i] = /* calcular f(p) */;
        }

        for (int &p : primes) {
            if (p > lp[i] || i * p >= N) break;

            int x = i * p;
            lp[x] = p;

            if (i % p != 0) {
                // Coprimos
                low[x] = p;
                f[x] = f[i] * f[p];
            } else {
                // Não-coprimos: a potência de p aumentou
                low[x] = low[i] * p;
                
                if (i == low[i]) {
                    // x é uma potência pura do primo p (x = p^k)
                    f[x] = /* calcular f(p^k) */;
                } else {
                    // x = p^k * m, onde m e p^k são coprimos
                    f[x] = f[low[x]] * f[x / low[x]];
                }
                break;
            }
        }
    }
}

/*
CASOS DE USO (Substituir nas linhas de f[i] e f[x]):

1. Totiente de Euler (phi)
   f[p]   : f[i] = i - 1;
   f[p^k] : f[x] = f[i] * p;

2. Möbius (mu)
   f[p]   : f[i] = -1;
   f[p^k] : f[x] = 0;

3. Quantidade de Divisores
   f[p]   : f[i] = 2;
   f[p^k] : f[x] = f[i] + 1;

4. Soma de Divisores [usar long long]
   f[p]   : f[i] = i + 1;
   f[p^k] : f[x] = f[i] * p + 1;

5. Soma dos divisores elevado a k
    f[i] = p^k + 1;
    f[x] = f[i] * p^k + 1;
*/
