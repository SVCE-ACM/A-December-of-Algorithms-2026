
#include <stdio.h>

#define MAX 100005

int value[MAX], left[MAX], right[MAX];
int queue[MAX];
long long gain[MAX];

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        left[i] = -1;
        right[i] = -1;
    }

    int rootValue;
    scanf("%d", &rootValue);

    if (rootValue == -1)
        return 0;

    value[0] = rootValue;

    int count = 1;
    int front = 0, rear = 0;

    queue[rear++] = 0;

    int inputCount = 1;

    while (front < rear && inputCount < n) {

        int parent = queue[front++];

        for (int side = 0; side < 2 && inputCount < n; side++) {

            int x;
            scanf("%d", &x);
            inputCount++;

            if (x == -1)
                continue;

            value[count] = x;

            if (side == 0)
                left[parent] = count;
            else
                right[parent] = count;

            queue[rear++] = count;
            count++;
        }
    }

    long long answer = -1000000000000000LL;

    // Reverse creation order: children before parents
    for (int i = count - 1; i >= 0; i--) {

        long long l = 0, r = 0;

        if (left[i] != -1 && gain[left[i]] > 0)
            l = gain[left[i]];

        if (right[i] != -1 && gain[right[i]] > 0)
            r = gain[right[i]];

        long long throughNode = value[i] + l + r;

        if (throughNode > answer)
            answer = throughNode;

        gain[i] = value[i] + (l > r ? l : r);
    }

    printf("%lld\n", answer);

    return 0;
}
