//Slip16-b

#include <stdio.h>

#define MAX 10

int graph[MAX][MAX], path[MAX];
int n;

// Function to check if vertex can be added
int isSafe(int v, int pos)
{
    // Check if current vertex is connected
    if(graph[path[pos - 1]][v] == 0)
        return 0;

    // Check if vertex already included
    for(int i = 0; i < pos; i++)
    {
        if(path[i] == v)
            return 0;
    }

    return 1;
}

// Function to solve Hamiltonian Cycle
int hamCycle(int pos)
{
    // If all vertices are included
    if(pos == n)
    {
        // Check if last vertex connects to first
        if(graph[path[pos - 1]][path[0]] == 1)
            return 1;
        else
            return 0;
    }

    // Try different vertices
    for(int v = 1; v < n; v++)
    {
        if(isSafe(v, pos))
        {
            path[pos] = v;

            if(hamCycle(pos + 1))
                return 1;

            // Backtrack
            path[pos] = -1;
        }
    }

    return 0;
}

int main()
{
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    // Initialize path
    for(int i = 0; i < n; i++)
    {
        path[i] = -1;
    }

    path[0] = 0;

    if(hamCycle(1))
    {
        printf("\nHamiltonian Cycle exists:\n");

        for(int i = 0; i < n; i++)
        {
            printf("%d -> ", path[i]);
        }

        printf("%d\n", path[0]);
    }
    else
    {
        printf("\nHamiltonian Cycle does not exist.\n");
    }

    return 0;
}

/*Enter number of vertices: 5

Enter adjacency matrix:
0 1 0 1 0
1 0 1 1 1
0 1 0 0 1
1 1 0 0 1
0 1 1 1 0

Hamiltonian Cycle exists:
0 -> 1 -> 2 -> 4 -> 3 -> 0 */