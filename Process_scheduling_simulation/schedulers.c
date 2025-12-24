#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
};

void sortByArrival(struct Process p[], int n) {
    struct Process temp;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (p[j].arrival_time > p[j+1].arrival_time) {
                temp = p[j+1];
                p[j+1] = p[j];
                p[j] = temp;
            }
        }
    }
}

void displayResults(struct Process p[], int n, char *algo_name, int gantt[], int gantt_size) {
    float total_wt = 0;
    float total_tat = 0;
    float total_rt = 0;
    printf("\n=== %s ===\n", algo_name);
    printf("Gantt Chart: ");
    for (int i = 0; i < gantt_size; i++) {
        if (i == 0 || gantt[i] != gantt[i - 1])
            printf("| P%d ", gantt[i]);
    }
    printf("|\n");
    printf("PID\tAT\tBT\tWT\tTAT\tRT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].waiting_time,
               p[i].turnaround_time,
               p[i].response_time);
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
        total_rt += p[i].response_time;
    }
    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Response Time: %.2f\n", total_rt / n);
}

void FCFS(struct Process p[], int n) {
    sortByArrival(p, n);
    int current_time = 0;
    int total_burst = 0;
    for (int i = 0; i < n; i++)
        total_burst += p[i].burst_time;
    int *gantt = malloc(sizeof(int) * total_burst);
    if (gantt == NULL) {
        perror("malloc failed");
        return;
    }
    int gantt_size = 0;
    for (int i = 0; i < n; i++) {
        if (current_time < p[i].arrival_time){
            current_time = p[i].arrival_time;
	}
        for (int j = 0; j < p[i].burst_time; j++){
            gantt[gantt_size++] = p[i].pid;
	}
        p[i].waiting_time = current_time - p[i].arrival_time;
        p[i].response_time = p[i].waiting_time;
        current_time += p[i].burst_time;
        p[i].turnaround_time = current_time - p[i].arrival_time;
    }
    displayResults(p, n, "First Come First Served (FCFS)", gantt, gantt_size);
    free(gantt);
}

void SJF(struct Process p[], int n) {
    sortByArrival(p, n);
    int completed = 0;
    int current_time = 0;
    int total_burst = 0;
    for (int i = 0; i < n; i++){
        total_burst += p[i].burst_time;
    }
    int *visited = malloc(sizeof(int) * n);
    if (visited == NULL) {
        perror("malloc failed");
        return;
    }
    int *gantt = malloc(sizeof(int) * total_burst);
    if (gantt == NULL) {
        perror("malloc failed");
        free(visited);
        return;
    }
    int gantt_size = 0;
    for (int i = 0; i < n; i++)
        visited[i] = 0;
    while (completed != n) {
        int idx = -1;
        int min_bt = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= current_time && !visited[i]) {
                if (p[i].burst_time < min_bt) {
                    min_bt = p[i].burst_time;
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            current_time++;
            continue;
        }
        visited[idx] = 1;
        p[idx].response_time = current_time - p[idx].arrival_time;
        p[idx].waiting_time = p[idx].response_time;
        for (int j = 0; j < p[idx].burst_time; j++){
            gantt[gantt_size++] = p[idx].pid;
	}
        current_time += p[idx].burst_time;
        p[idx].turnaround_time = current_time - p[idx].arrival_time;
        completed++;
    }
    displayResults(p, n, "Shortest Job First (SJF)", gantt, gantt_size);
    free(visited);
    free(gantt);
}

int main() {
/*Implement two process scheduling algorithms:
    First Come First Served (FCFS):
    Shortest Job First (SJF)
*/
    	int n;
    struct Process *p = NULL;
    printf("Enter the number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of processes\n");
        return 1;
    }
    p = malloc(n * sizeof(struct Process));
    if (p == NULL) {
        perror("malloc failed");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time and burst time for process %d: ", p[i].pid);
        if (scanf("%d %d", &p[i].arrival_time, &p[i].burst_time) != 2) {
            printf("Invalid input\n");
            free(p);
            return 1;
        }
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
        p[i].response_time = 0;
    }
    FCFS(p, n);
    SJF(p, n);
    free(p);
    return 0;
}

