#include <bits/stdc++.h>
using namespace std;


#define MAXN (int)(2e5 + 10)

int n;
int a[MAXN];

int solve_naive ()
{
	int ret = 0;
	for (int l = 1; l <= n; ++l) {
		int s = 0;
		for (int r = l; r <= n; ++r) {
			/* για κάθε υποπίνακα a[l...r] */
			s += a[r];
			ret = max(ret, s);
		}
	}

	return ret;
}

int dp[MAXN];

int solve_dp ()
{
	dp[0] = 0;
	int ret = 0;
	for (int i=1; i<=n; ++i) {
		dp[i] = a[i] + max(0, dp[i - 1]);
		ret = max(ret, dp[i]);
	}
	return ret;
}

int main ()
{

	scanf("%d", &n);
	for (int i=1; i<=n; ++i) scanf("%d", &a[i]);

	printf("%d\n", solve_naive());

}
