#include <stdio.h>
#include <limits.h>

#define V 4

int graph[V][V] = {
    {0, 10, 15, 20},
    {5, 0, 9, 10},
    {6, 13, 0, 12},
    {8, 8, 9, 0}
};

int visited[V];
int min_cost = INT_MAX;
int best_path[V+1];

void tsp(int pos, int count, int cost, int path[]) {
    if(count == V && graph[pos][path[0]] > 0) {
        if(cost + graph[pos][path[0]] < min_cost) {
            min_cost = cost + graph[pos][path[0]];
            for(int i=0;i<V;i++)
                best_path[i] = path[i];
            best_path[V] = path[0];
        }
        return;
    }
    for(int i=0;i<V;i++) {
        if(!visited[i] && graph[pos][i] > 0) {
            visited[i] = 1;
            path[count] = i;
            tsp(i, count+1, cost + graph[pos][i], path);
            visited[i] = 0;
        }
    }
}

int main() {
    for(int start=0; start<V; start++) {
        for(int i=0;i<V;i++) visited[i] = 0;
        visited[start] = 1;
        int path[V];
        path[0] = start;
        min_cost = INT_MAX;
        tsp(start, 1, 0, path);
        printf("Starting at %d: Path: ", start+1);
        for(int i=0;i<=V;i++)
            printf("%d%s", best_path[i]+1, (i<V)?"->":"\n");
        printf("Cost of travelling: %d\n\n", min_cost);
    }
    return 0;
}
