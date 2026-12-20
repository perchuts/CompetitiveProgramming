tt = int(input())

for _ in range(tt):
    n = int(input())
    a = [[0] * (2*n-1) for _ in range(n)]
    for i in range(n):
        a[i][i+n-1] = 1
        li, *v = map(int, input().split())
        for k in v:
            a[i][k-1] = 1
    ld = -1
    last = 1
    for i in range(n):
        pivot = -1
        for j in range(n-1):
            if a[i][j] != 0:
                pivot = j
                break
        if pivot == -1:
            ld = i
            break
        for j in range(i+1, n):
            c = a[j][pivot]
            for k in range(2*n-1):
                a[j][k] = (a[i][pivot] * a[j][k] - c * a[i][k]) // last
        last = a[i][pivot]
    assert ld != -1
    l1 = []
    l2 = []
    for j in range(n):
        if a[ld][n-1+j] < 0:
            l1.append(j+1)
        if a[ld][n-1+j] > 0:
            l2.append(j+1)
    print(len(l1), *l1)
    print(len(l2), *l2)
        

            



