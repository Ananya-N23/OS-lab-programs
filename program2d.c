#include <stdio.h>

#define MAX 10

struct process {
    char process_name;
    int arr_time;
    int bst_time;
    int ct;
    int waiting_time;
    int turn_around_time;
    int priority;
    int status;
} process_queue[MAX];

int limit;

void arr_time_sorting() {
    struct process temp;
    for (int i = 0; i < limit - 1; i++) {
        for (int j = i + 1; j < limit; j++) {
            if (process_queue[i].arr_time > process_queue[j].arr_time) {
                temp = process_queue[i];
                process_queue[i] = process_queue[j];
                process_queue[j] = temp;
            }
        }
    }
}

int main() {
    int i, time = 0, total_bst_time = 0, selected, completed = 0;
    char c;
    float wait_time = 0, turn_around_time = 0;
    float average_waiting_time, average_turn_around_time;

    printf("Enter Total Number of Processes (max %d):\t", MAX);
    scanf("%d", &limit);

    if (limit <= 0 || limit > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (i = 0, c = 'A'; i < limit; i++, c++) {
        process_queue[i].process_name = c;
        printf("\nEnter Details For Process [%c]:\n", process_queue[i].process_name);
        printf("Enter Arrival Time:\t");
        scanf("%d", &process_queue[i].arr_time);
        printf("Enter Burst Time:\t");
        scanf("%d", &process_queue[i].bst_time);
        printf("Enter Priority:\t\t");
        scanf("%d", &process_queue[i].priority);

        process_queue[i].status = 0;
        total_bst_time += process_queue[i].bst_time;
    }

    arr_time_sorting();

    process_queue[MAX - 1].priority = 9999;

    printf("\nProcess Name\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnAround Time");

    time = process_queue[0].arr_time;

    while (completed < limit) {
        selected = MAX - 1;

        for (i = 0; i < limit; i++) {
            if (process_queue[i].arr_time <= time &&
                process_queue[i].status == 0 &&
                process_queue[i].priority < process_queue[selected].priority) {
                selected = i;
            }
        }

        if (selected == MAX - 1) {
            time++;
            continue;
        }

        time += process_queue[selected].bst_time;
        process_queue[selected].ct = time;
        process_queue[selected].turn_around_time =
            process_queue[selected].ct - process_queue[selected].arr_time;
        process_queue[selected].waiting_time =
            process_queue[selected].turn_around_time - process_queue[selected].bst_time;
        process_queue[selected].status = 1;
        completed++;

        wait_time += process_queue[selected].waiting_time;
        turn_around_time += process_queue[selected].turn_around_time;

        printf("\n%c\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d",
               process_queue[selected].process_name,
               process_queue[selected].arr_time,
               process_queue[selected].bst_time,
               process_queue[selected].priority,
               process_queue[selected].waiting_time,
               process_queue[selected].turn_around_time);
    }

    average_waiting_time = wait_time / limit;
    average_turn_around_time = turn_around_time / limit;

    printf("\n\nAverage Waiting Time:\t%.2f\n", average_waiting_time);
    printf("Average Turnaround Time:\t%.2f\n", average_turn_around_time);

    return 0;
}