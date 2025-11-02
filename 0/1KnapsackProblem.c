#include <stdio.h>
#include <time.h>

// Structure to store each item’s info
struct Item {
    int value;
    int weight;
    float ratio;
};

// Function to sort items by value/weight ratio (for greedy method)
void sortItems(struct Item arr[], int n) {
    struct Item temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].ratio < arr[j].ratio) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Simple max function
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Greedy approach (approximation)
void knapsackGreedy(struct Item arr[], int n, int W) {
    int totalWeight = 0;
    float totalValue = 0.0;

    sortItems(arr, n);
    printf("\n--- Greedy Approach ---\n");

    for (int i = 0; i < n; i++) {
        if (totalWeight + arr[i].weight <= W) {
            totalWeight += arr[i].weight;
            totalValue += arr[i].value;
        }
    }

    printf("Approximate Total Value: %.2f\n", totalValue);
}

// Dynamic Programming approach (exact solution)
int knapsackDP(struct Item arr[], int n, int W) {
    int dp[n + 1][W + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (arr[i - 1].weight <= w)
                dp[i][w] = max(arr[i - 1].value + dp[i - 1][w - arr[i - 1].weight], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // Print chosen items (optional)
    printf("\n--- Dynamic Programming Approach ---\n");
    printf("Maximum Total Value: %d\n", dp[n][W]);

    return dp[n][W];
}

int main() {
    int n, W;
    printf("Enter number of items: ");
    scanf("%d", &n);

    struct Item arr[n];

    printf("Enter value and weight of each item:\n");
    for (int i = 0; i < n; i++) {
        printf("Item %d (value weight): ", i + 1);
        scanf("%d %d", &arr[i].value, &arr[i].weight);
        arr[i].ratio = (float)arr[i].value / arr[i].weight;
    }

    printf("Enter Knapsack Capacity: ");
    scanf("%d", &W);

    // Copy of same dataset for both methods
    struct Item itemsCopy[n];
    for (int i = 0; i < n; i++) {
        itemsCopy[i] = arr[i];
    }

    // Time calculation for Greedy
    clock_t startGreedy = clock();
    knapsackGreedy(arr, n, W);
    clock_t endGreedy = clock();

    double timeGreedy = (double)(endGreedy - startGreedy) / CLOCKS_PER_SEC;

    // Time calculation for DP
    clock_t startDP = clock();
    knapsackDP(itemsCopy, n, W);
    clock_t endDP = clock();

    double timeDP = (double)(endDP - startDP) / CLOCKS_PER_SEC;

    printf("\n--- Performance Analysis ---\n");
    printf("Time taken by Greedy: %.6f seconds\n", timeGreedy);
    printf("Time taken by DP: %.6f seconds\n", timeDP);

    printf("\nObservation:\n");
    if (timeGreedy < timeDP)
        printf("Greedy approach runs faster but gives an approximate answer.\n");
    else
        printf("Dynamic Programming is slower but gives the exact optimal solution.\n");

    printf("\nTime Complexity Summary:\n");
    printf("Greedy: O(n log n) (due to sorting)\n");
    printf("Dynamic Programming: O(n * W)\n");

    return 0;
}
