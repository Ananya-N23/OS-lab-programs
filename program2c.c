#include <stdio.h>

#define MAX 20

struct process {
    char name;
    int at, bt, wt, tt, rt;
    int completed;
    float ntt;
};

struct process p[MAX];
int n;

// Circular queue implementation to prevent overflow regardless of time quantum
int q[MAX];
int front = -1, rear = -1;

void enqueue(int idx) {
    if ((rear + 1) % MAX == front) {
        return; // Queue is full
    }
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    q[rear] = idx;
}

int dequeue(void) {
    if (front == -1) {
        return -1; // Queue is empty
    }
    int temp = q[front];
    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
    return temp;
}

int isInQueue(int idx) {
    if (front == -1) {
        return 0;
    }
    int k = front;
    while (1) {
        if (q[k] == idx) {
            return 1;
        }
        if (k == rear) {
            break;
        }
        k = (k + 1) % MAX;
    }
    return 0;
}

// Stable sort by arrival time (preserves input order on ties)
void sortByArrival(void) {
    struct process temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].at > p[j + 1].at) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

int main(void) {
    int i, j, time = 0, tq, completed_count = 0;
    char c = 'A';
    float avgwt = 0.0f, avgtt = 0.0f;

    printf("Enter no of processes (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (i = 0; i < n; i++, c++) {
        p[i].name = c;
        printf("Enter arrival time and burst time of process %c: ", p[i].name);
        if (scanf("%d %d", &p[i].at, &p[i].bt) != 2 || p[i].at < 0 || p[i].bt <= 0) {
            printf("Invalid arrival or burst time.\n");
            return 1;
        }
        p[i].rt = p[i].bt;
        p[i].completed = 0;
        p[i].wt = 0;
        p[i].tt = 0;
        p[i].ntt = 0.0f;
    }

    printf("Enter the time quantum: ");
    if (scanf("%d", &tq) != 1 || tq <= 0) {
        printf("Time quantum must be positive.\n");
        return 1;
    }

    sortByArrival();
    time = p[0].at;

    // Enqueue all processes arriving at the initial minimum arrival time
    for (j = 0; j < n; j++) {
        if (p[j].at == time) {
            enqueue(j);
        }
    }

    printf("\nProcess execution order: ");
    while (completed_count < n) {
        i = dequeue();

        // If CPU is idle, jump to the next uncompleted process arrival
        if (i == -1) {
            int next_at = -1;
            for (j = 0; j < n; j++) {
                if (!p[j].completed) {
                    if (next_at == -1 || p[j].at < next_at) {
                        next_at = p[j].at;
                    }
                }
            }
            time = next_at;
            for (j = 0; j < n; j++) {
                if (!p[j].completed && p[j].at == time) {
                    enqueue(j);
                }
            }
            continue;
        }

        if (p[i].rt <= tq) {
            time += p[i].rt;
            p[i].rt = 0;
            p[i].completed = 1;
            completed_count++;
            printf("%c ", p[i].name);

            p[i].tt = time - p[i].at;
            p[i].wt = p[i].tt - p[i].bt;
            p[i].ntt = (float)p[i].tt / p[i].bt;

            for (j = 0; j < n; j++) {
                if (p[j].at <= time && !p[j].completed && j != i && !isInQueue(j)) {
                    enqueue(j);
                }
            }
        } else {
            time += tq;
            p[i].rt -= tq;
            printf("%c ", p[i].name);

            for (j = 0; j < n; j++) {
                if (p[j].at <= time && !p[j].completed && j != i && !isInQueue(j)) {
                    enqueue(j);
                }
            }
            enqueue(i);
        }
    }

    printf("\n\nName\tAT\tBT\tWT\tTT\tNTT\n");
    for (i = 0; i < n; i++) {
        avgwt += p[i].wt;
        avgtt += p[i].tt;
        printf("%c\t%d\t%d\t%d\t%d\t%.2f\n",
               p[i].name, p[i].at, p[i].bt, p[i].wt, p[i].tt, p[i].ntt);
    }

    printf("\nAverage waiting time: %.2f\n", avgwt / n);
    printf("Average turnaround time: %.2f\n", avgtt / n);

    return 0;
}