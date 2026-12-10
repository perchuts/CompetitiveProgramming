#include "Alice.h"
#include "Bob.h"
#include <cstdio>
#include <cassert>
int main() {
	int N, M;
	assert(scanf("%d%d", &N, &M) == 2);
	std::vector<int> C(N), U(M), V(M);
	for (int i = 0; i < M; ++i)
		assert(scanf("%d%d", &U[i], &V[i]) == 2);
	for (int i = 0; i < N; ++i)
		assert(scanf("%d", &C[i]) == 1);
	std::vector<int> X = Alice(N, M, U, V, C);
	//for (int i = 0; i < X.size(); i += 2) {
	//	printf("%d%d ", X[i+1], X[i]);
	//}
	//printf("\n");
	std::vector<int> Ans = Bob(N, M, U, V, X);
	for (int i = 0; i < M; ++i) {
		assert(Ans[U[i]-1] != Ans[V[i]-1]);
	}
	for (int i = 0; i < N; ++i)
		printf("%d ", Ans[i]);
	putchar('\n');
	return 0;
}
