//Slip16-a

#include <stdio.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int n, capacity;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int profit[n], weight[n];

    printf("Enter profits of items:\n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &profit[i]);
    }

    printf("Enter weights of items:\n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &weight[i]);
    }

    printf("Enter capacity of knapsack: ");
    scanf("%d", &capacity);

    int dp[n + 1][capacity + 1];

    // Initialize DP table
    for(int i = 0; i <= n; i++)
    {
        for(int w = 0; w <= capacity; w++)
        {
            if(i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }
            else if(weight[i - 1] <= w)
            {
                dp[i][w] = max(
                    profit[i - 1] + dp[i - 1][w - weight[i - 1]],
                    dp[i - 1][w]
                );
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    printf("\nMaximum Profit = %d\n", dp[n][capacity]);

    // Display selected items
    printf("Selected items are:\n");

    int w = capacity;

    for(int i = n; i > 0 && w > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            printf("Item %d (Profit = %d, Weight = %d)\n",
                   i, profit[i - 1], weight[i - 1]);

            w = w - weight[i - 1];
        }
    }

    return 0;
}


/* Enter number of items: 4

Enter profits of items:
1 2 5 6

Enter weights of items:
2 3 4 5

Enter capacity of knapsack: 8

Maximum Profit = 8

Selected items are:
Item 4 (Profit = 6, Weight = 5)
Item 2 (Profit = 2, Weight = 3)   */