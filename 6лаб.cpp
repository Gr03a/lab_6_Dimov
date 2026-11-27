#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX 30

struct Graph {
    int n;
    int a[MAX][MAX];
};

struct List {
    int n;
    int count[MAX];
    int nb[MAX][MAX];
};

struct Graph emptyGraph(int n) {
    struct Graph g;
    int i, j;
    g.n = n;
    for (i = 0; i < MAX; i++)
        for (j = 0; j < MAX; j++)
            g.a[i][j] = 0;
    return g;
}

struct Graph randomGraph(int n, int prob) {
    struct Graph g;
    int i, j;
    g = emptyGraph(n);
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (rand() % 100 < prob) {
                g.a[i][j] = 1;
                g.a[j][i] = 1;
            }
    return g;
}

void printGraph(struct Graph g) {
    int i, j;
    if (g.n == 0) { printf("Граф пуст.\n"); return; }
    printf("Матрица смежности (%d x %d):\n      ", g.n, g.n);
    for (j = 0; j < g.n; j++) printf("v%-2d", j + 1);
    printf("\n");
    for (i = 0; i < g.n; i++) {
        printf("v%-3d ", i + 1);
        for (j = 0; j < g.n; j++) printf("%-3d", g.a[i][j]);
        printf("\n");
    }
}

struct List emptyList(int n) {
    struct List l;
    int i;
    l.n = n;
    for (i = 0; i < MAX; i++) l.count[i] = 0;
    return l;
}

void addListEdge(struct List* l, int u, int v) {
    int i;
    for (i = 0; i < l->count[u]; i++)
        if (l->nb[u][i] == v) return;
    l->nb[u][l->count[u]] = v;
    l->count[u] = l->count[u] + 1;
}

struct List graphToList(struct Graph g) {
    struct List l;
    int i, j;
    l = emptyList(g.n);
    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++)
            if (g.a[i][j]) addListEdge(&l, i, j);
    return l;
}

void printList(struct List l) {
    int i, j;
    if (l.n == 0) { printf("Списки смежности пусты.\n"); return; }
    printf("Списки смежности:\n");
    for (i = 0; i < l.n; i++) {
        printf("  v%d: ", i + 1);
        if (l.count[i] == 0) printf("нет смежных вершин");
        for (j = 0; j < l.count[i]; j++) {
            if (j > 0) printf(", ");
            printf("v%d", l.nb[i][j] + 1);
        }
        printf("\n");
    }
}

void buildMap(int n, int u, int v, int map[]) {
    int i, cur = 0;
    for (i = 0; i < n; i++) {
        if (i == v) map[i] = map[u];
        else { map[i] = cur; cur = cur + 1; }
    }
}

struct Graph identifyVertices(struct Graph g, int u, int v) {
    struct Graph res;
    int map[MAX];
    int i, j, t;

    if (u < 1 || u > g.n || v < 1 || v > g.n || u == v) {
        printf("Некорректные номера вершин!\n");
        return emptyGraph(0);
    }

    u = u - 1;
    v = v - 1;
    if (u > v) { t = u; u = v; v = t; }

    res = emptyGraph(g.n - 1);
    buildMap(g.n, u, v, map);

    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++)
            if (g.a[i][j]) res.a[map[i]][map[j]] = 1;

    return res;
}

struct Graph contractEdge(struct Graph g, int u, int v) {
    struct Graph res;
    int map[MAX];
    int i, j, t;

    if (!g.a[u - 1][v - 1]) {
        printf("Ребра (v%d, v%d) нет! Стягивание невозможно.\n", u, v);
        return emptyGraph(0);
    }

    u = u - 1;
    v = v - 1;
    if (u > v) { t = u; u = v; v = t; }

    res = emptyGraph(g.n - 1);
    buildMap(g.n, u, v, map);

    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++) {
            if (!g.a[i][j]) continue;
            if ((i == u || i == v) && (j == u || j == v)) continue;
            res.a[map[i]][map[j]] = 1;
        }

    return res;
}

struct Graph splitVertex(struct Graph g, int u) {
    struct Graph res;
    int i, j, u0;

    if (g.n + 1 > MAX) {
        printf("Слишком много вершин!\n");
        return emptyGraph(0);
    }

    u0 = u - 1;
    res = emptyGraph(g.n + 1);

    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++)
            res.a[i][j] = g.a[i][j];

    for (i = 0; i < g.n; i++)
        if (g.a[u0][i]) {
            res.a[g.n][i] = 1;
            res.a[i][g.n] = 1;
        }
       
   if (g.a[u0][u0])res.a[g.n][g.n] = 1;

    res.a[u0][g.n] = 1;
    res.a[g.n][u0] = 1;

    return res;
}

struct List listIdentify(struct List l, int u, int v) {
    struct List res;
    int map[MAX];
    int i, j, t;

    u = u - 1;
    v = v - 1;
    if (u > v) { t = u; u = v; v = t; }

    res = emptyList(l.n - 1);
    buildMap(l.n, u, v, map);

    for (i = 0; i < l.n; i++)
        for (j = 0; j < l.count[i]; j++)
            addListEdge(&res, map[i], map[l.nb[i][j]]);

    return res;
}

struct List listContract(struct List l, int u, int v) {
    struct List res;
    int map[MAX];
    int i, j, t;

    u = u - 1;
    v = v - 1;
    if (u > v) { t = u; u = v; v = t; }

    res = emptyList(l.n - 1);
    buildMap(l.n, u, v, map);

    for (i = 0; i < l.n; i++) {
        for (j = 0; j < l.count[i]; j++) {
            int ni = map[i];
            int nj = map[l.nb[i][j]];
            if (ni == nj) continue;
            addListEdge(&res, ni, nj);
        }
    }

    return res;
}

struct List listSplit(struct List l, int u) {
    struct List res;
    int i, j,k, u0;

    u0 = u - 1;
    res = emptyList(l.n + 1);

    for (i = 0; i < l.n; i++)
        for (j = 0; j < l.count[i]; j++)
            addListEdge(&res, i, l.nb[i][j]);

    for (j = 0; j < l.count[u0]; j++) {
        addListEdge(&res, l.n, l.nb[u0][j]);
        addListEdge(&res, l.nb[u0][j], l.n);
    }
    for (j = 0; j < l.count[u0]; j++) {
        if (l.nb[u0][j] == u0) {
            addListEdge(&res, l.n, l.n);
            break; 
        }
    }
    addListEdge(&res, u0, l.n);
    addListEdge(&res, l.n, u0);

    return res;
}

struct Graph unionGraphs(struct Graph g1, struct Graph g2) {
    struct Graph res;
    int n, i, j, a, b;
    n = (g1.n > g2.n) ? g1.n : g2.n;
    res = emptyGraph(n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            a = (i < g1.n && j < g1.n) ? g1.a[i][j] : 0;
            b = (i < g2.n && j < g2.n) ? g2.a[i][j] : 0;
            if (a || b) res.a[i][j] = 1;
        }
    return res;
}

struct Graph intersectGraphs(struct Graph g1, struct Graph g2) {
    struct Graph res;
    int n, i, j;
    n = (g1.n < g2.n) ? g1.n : g2.n;
    res = emptyGraph(n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (g1.a[i][j] && g2.a[i][j]) res.a[i][j] = 1;
    return res;
}

struct Graph ringSumGraphs(struct Graph g1, struct Graph g2) {
    struct Graph tmp, res;
    int n, i, j, a, b, cnt, deg, map[MAX];

    n = (g1.n > g2.n) ? g1.n : g2.n;
    tmp = emptyGraph(n);

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            a = (i < g1.n && j < g1.n) ? g1.a[i][j] : 0;
            b = (i < g2.n && j < g2.n) ? g2.a[i][j] : 0;
            if (a != b) tmp.a[i][j] = 1;
        }

    cnt = 0;
    for (i = 0; i < n; i++) {
        deg = 0;
        for (j = 0; j < n; j++) deg = deg + tmp.a[i][j];
        if (deg > 0) { map[i] = cnt; cnt = cnt + 1; }
        else map[i] = -1;
    }

    if (cnt == 0) {
        printf("Кольцевая сумма не содержит рёбер.\n");
        return emptyGraph(0);
    }

    res = emptyGraph(cnt);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (tmp.a[i][j]) res.a[map[i]][map[j]] = 1;

    return res;
}

void cartesianProduct(struct Graph g1, struct Graph g2) {
    struct Graph prod;
    int n1, n2, total, i, j, k, l, r, c;

    n1 = g1.n;
    n2 = g2.n;
    total = n1 * n2;

    if (total > MAX) {
        printf("Слишком много вершин: %d * %d = %d > MAX = %d\n", n1, n2, total, MAX);
        return;
    }

    prod = emptyGraph(total);
    for (i = 0; i < n1; i++)
        for (k = 0; k < n2; k++) {
            r = i * n2 + k;
            for (j = 0; j < n1; j++)
                for (l = 0; l < n2; l++) {
                    c = j * n2 + l;
                    if (i == j && g2.a[k][l]) prod.a[r][c] = 1;
                    if (k == l && g1.a[i][j]) prod.a[r][c] = 1;
                }
        }

    printf("\nДекартово произведение G1 x G2 (%d x %d):\n        ", total, total);
    for (i = 0; i < n1; i++)
        for (k = 0; k < n2; k++)
            printf("(%d,%d) ", i + 1, k + 1);
    printf("\n");

    for (i = 0; i < n1; i++)
        for (k = 0; k < n2; k++) {
            r = i * n2 + k;
            printf("(%d,%d)   ", i + 1, k + 1);
            for (c = 0; c < total; c++) printf("%-6d", prod.a[r][c]);
            printf("\n");
        }
}

int main() {
    struct Graph g1, g2, res;
    struct List l1, l2, lres;
    int choice, op, u, v, gnum, n, p1, p2;

    setlocale(LC_ALL, "RU-ru.utf8");
    srand((unsigned int)time(NULL));

    printf("Введите число вершин для G1 и G2 (1..%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Некорректный размер, берём n = 4.\n");
        n = 4;
    }

    printf("Введите вероятность рёбер G1 (%%): ");
    if (scanf("%d", &p1) != 1 || p1 < 0 || p1 > 100) {
        printf("Некорректная вероятность, берём 60%%.\n");
        p1 = 60;
    }

    printf("Введите вероятность рёбер G2 (%%): ");
    if (scanf("%d", &p2) != 1 || p2 < 0 || p2 > 100) {
        printf("Некорректная вероятность, берём 50%%.\n");
        p2 = 50;
    }

    g1 = randomGraph(n, p1);
    g2 = randomGraph(n, p2);
    l1 = graphToList(g1);
    l2 = graphToList(g2);

    do {
        printf("\n   МЕНЮ    \n");
        printf("1.Унарные операции (матрица)\n");
        printf("2.Унарные операции (списки)\n");
        printf("3.Бинарные операции над G1 и G2\n");
        printf("4.Декартово произведение G1 x G2\n");
        printf("5.Показать графы G1 и G2\n");
        printf("0.Выход\n");
        printf("Введите номер операции:");

        if (scanf("%d", &choice) != 1 || choice == 0) break;

        if (choice == 1 || choice == 2) {
            printf("\nВыберите граф: 1 - G1, 2 - G2: ");
            if (scanf("%d", &gnum) != 1 || (gnum != 1 && gnum != 2)) continue;

            printf("\n1. Отождествление\n2. Стягивание\n3. Расщепление\nВыбор: ");
            if (scanf("%d", &op) != 1) continue;

            if (gnum == 1) {
                if (op == 1) {
                    printf("Введите u и v: ");
                    if (scanf("%d %d", &u, &v) != 2) continue;
                    if (choice == 1) res = identifyVertices(g1, u, v);
                    else             lres = listIdentify(l1, u, v);
                }
                else if (op == 2) {
                    printf("Введите u и v: ");
                    if (scanf("%d %d", &u, &v) != 2) continue;
                    if (choice == 1) res = contractEdge(g1, u, v);
                    else             lres = listContract(l1, u, v);
                }
                else {
                    printf("Введите u: ");
                    if (scanf("%d", &u) != 1) continue;
                    if (choice == 1) res = splitVertex(g1, u);
                    else             lres = listSplit(l1, u);
                }

                if (choice == 1) {
                    printGraph(res);
                    g1 = res;
                    l1 = graphToList(g1);
                }
                else {
                    printList(lres);
                    l1 = lres;
                }
            }
            else {
                if (op == 1) {
                    printf("Введите u и v: ");
                    if (scanf("%d %d", &u, &v) != 2) continue;
                    if (choice == 1) res = identifyVertices(g2, u, v);
                    else             lres = listIdentify(l2, u, v);
                }
                else if (op == 2) {
                    printf("Введите u и v: ");
                    if (scanf("%d %d", &u, &v) != 2) continue;
                    if (choice == 1) res = contractEdge(g2, u, v);
                    else             lres = listContract(l2, u, v);
                }
                else {
                    printf("Введите u: ");
                    if (scanf("%d", &u) != 1) continue;
                    if (choice == 1) res = splitVertex(g2, u);
                    else             lres = listSplit(l2, u);
                }

                if (choice == 1) {
                    printGraph(res);
                    g2 = res;
                    l2 = graphToList(g2);
                }
                else {
                    printList(lres);
                    l2 = lres;
                }
            }
        }
        else if (choice == 3) {
            printf("\n   Объединение    \n");
            res = unionGraphs(g1, g2);
            printGraph(res);

            printf("\n    Пересечение    \n");
            res = intersectGraphs(g1, g2);
            printGraph(res);

            printf("\n    Кольцевая сумма    \n");
            res = ringSumGraphs(g1, g2);
            printGraph(res);
        }
        else if (choice == 4) {
            cartesianProduct(g1, g2);
        }
        else if (choice == 5) {
            printf("\n    Граф G1    \n");
            printGraph(g1); printList(l1);
            printf("\n    Граф G2    \n");
            printGraph(g2); printList(l2);
        }
    } while (1);

    return 0;
}
