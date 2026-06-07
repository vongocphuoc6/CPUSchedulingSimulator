#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 30

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int is_completed;
} Process;
void printProcesses(Process *processes, int num_processes) {
    printf("Process \t Burst Time\t Arrival Time\t Waiting Time\t Turnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].burst_time, processes[i].arrival_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

int readInputFile(char *filename, Process *processes, int *num_processes) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Cannot open file %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%d %d %d", &processes[count].process_id, &processes[count].arrival_time, &processes[count].burst_time) == 3) {
        processes[count].remaining_time = processes[count].burst_time;
        processes[count].is_completed = 0;
        count++;
    }

    fclose(file);
    *num_processes = count;

    return 0;
}

void sortProcesses(int at[], int bt[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                int temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;
            }
        }
    }
}

void FCFS(char *filename, Process *processes, int n) {
	 FILE *outputFile; // Khai b o con tr? t?i file

    char outputFileName[100]; // Chu?i luu t n file output
    if (readInputFile(filename, processes, &n) != -1) {
        int bt[MAX_PROCESSES], at[MAX_PROCESSES], wt[MAX_PROCESSES], tat[MAX_PROCESSES], temp[MAX_PROCESSES];
        float awt = 0, atat = 0;

        // Kh?i t?o m?ng at v  bt t? d? li?u processes sau khi d?c t? file
        for (int i = 0; i < n; i++) {
            at[i] = processes[i].arrival_time;
            bt[i] = processes[i].burst_time;
        }

        // S?p x?p ti?n tr nh theo th?i gian d?n (arrival time)
        sortProcesses(at, bt, n);

        temp[0] = 0;

        printf("Process \t Burst Time\t Arrival Time\t Waiting Time\t Turnaround Time\n");
        for (int i = 0; i < n; i++) {
            wt[i] = 0;
            tat[i] = 0;
            temp[i + 1] = temp[i] + bt[i];
            wt[i] = temp[i] - at[i];
            tat[i] = wt[i] + bt[i];
            awt = awt + wt[i];
            atat = atat + tat[i];
            printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, bt[i], at[i], wt[i], tat[i]);
        }

        awt = awt / n;
        atat = atat / n;
        printf("Average waiting time = %.4f\n", awt);
        printf("Average turnaround time = %.4f\n", atat);
           // Bi?u d? Gantt
        // Bi?u d? Gantt
        printf("\nGantt Chart:\n");
        printf(" ");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < bt[i]; j++) {
                printf("-");
            }
            printf("|");
        }
        printf("\n");

        printf("0");
        int current_time = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < bt[i]; j++) {
                printf(" ");
            }
            current_time += bt[i];
            printf("%d", current_time);
        }
        printf("\n");
        printf("Processes:\n");
        printf("\n");
        printf("0");
        current_time = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < bt[i]; j++) {
                printf(" ");
            }
            printf("P%d", i+1);
        }
        printf("\n"); 
        
        // M? file output
        sprintf(outputFileName, "%s_output.txt", filename); // T n file output.txt
        outputFile = fopen(outputFileName, "w"); // M? file d? ghi

        if (outputFile == NULL) {
            printf("Error opening output file!\n");
            exit(1);
        }

        // Ghi d? li?u xu?ng file
        fprintf(outputFile, "First Come First Served - FCFS \n");
        fprintf(outputFile, "Process \t Burst Time\t Arrival Time\t Waiting Time\t Turnaround Time\n");
        for (int i = 0; i < n; i++) {
            fprintf(outputFile, "%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, bt[i], at[i], wt[i], tat[i]);
        }
        

        fprintf(outputFile, "Average waiting time = %.4f\n", awt);
        fprintf(outputFile, "Average turnaround time = %.4f\n", atat);
        fprintf(outputFile, "-------------------------------------------------------------------------------------------------------\n");

        //   ng file
        fclose(outputFile);
    } 
}



void SJF(char *filename) {
    Process processes[MAX_PROCESSES];
    int num_processes;
 FILE *outputFile; // Khai b o con tr? t?i file

    char outputFileName[100]; // Chu?i luu t n file output
    if (readInputFile(filename, processes, &num_processes) != -1) {
        int current_time = 0;
        int completed = 0;

        while (completed != num_processes) {
            int shortest = -1;
            int shortest_burst = INT_MAX;

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].arrival_time <= current_time && processes[i].is_completed == 0) {
                    if (processes[i].burst_time < shortest_burst) {
                        shortest_burst = processes[i].burst_time;
                        shortest = i;
                    }
                }
            }

            if (shortest == -1) {
                current_time++;
            } else {
                processes[shortest].completion_time = current_time + processes[shortest].burst_time;
                current_time += processes[shortest].burst_time;
                processes[shortest].turnaround_time = processes[shortest].completion_time - processes[shortest].arrival_time;
                processes[shortest].waiting_time = processes[shortest].turnaround_time - processes[shortest].burst_time;
                processes[shortest].is_completed = 1;
                completed++;
            }
        }

        // In th ng tin ti?n tr nh sau khi t nh to n
        printf("Process \t Burst Time\t Arrival Time\t Waiting Time\t Turnaround Time\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, processes[i].burst_time, processes[i].arrival_time, processes[i].waiting_time, processes[i].turnaround_time);
        }

        // T nh to n v  in k?t qu? trung b nh
        float total_waiting_time = 0, total_turnaround_time = 0;
        for (int i = 0; i < num_processes; i++) {
            total_waiting_time += processes[i].waiting_time;
            total_turnaround_time += processes[i].turnaround_time;
        }

        printf("Average Waiting Time: %.2f\n", total_waiting_time / num_processes);
        printf("Average Turnaround Time: %.2f\n", total_turnaround_time / num_processes);
       
     // M? file output
            sprintf(outputFileName, "%s_output.txt", filename); // T n file output.txt
            outputFile = fopen(outputFileName, "a+"); // M? file d? ghi, kh ng m?t d? li?u cu

            if (outputFile == NULL) {
                printf("Error opening output file!\n");
                exit(1);
            }

            // Ghi d? li?u xu?ng file
              fprintf(outputFile, "Shorstest Job First - SJF \n");
            fprintf(outputFile, "Process \t Burst Time\t Arrival Time\t Waiting Time\t Turnaround Time\n");
            for (int i = 0; i < num_processes; i++) {
                fprintf(outputFile, "%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, processes[i].burst_time, processes[i].arrival_time, processes[i].waiting_time, processes[i].turnaround_time);
            }

            fprintf(outputFile, "Average Waiting Time: %.2f\n", total_waiting_time / num_processes);
            fprintf(outputFile, "Average Turnaround Time: %.2f\n", total_turnaround_time / num_processes);
            fprintf(outputFile, "-------------------------------------------------------------------------------------------\n");

            //   ng file
            fclose(outputFile);

    }
}
void printGanttChartSJF(Process *processes, int num_processes) {
    printf("Gantt Chart\n");
    int current_time = 0;
    while (1) {
        int shortest = -1;
        int shortest_burst = INT_MAX;

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].is_completed == 0) {
                if (processes[i].burst_time < shortest_burst) {
                    shortest_burst = processes[i].burst_time;
                    shortest = i;
                }
            }
        }

        if (shortest == -1) {
            printf(" %d ", current_time);
            current_time++;
        } else {
            printf(" %d | P%d ", current_time, processes[shortest].process_id);
            current_time += processes[shortest].burst_time;
            processes[shortest].is_completed = 1;
        }

        int all_completed = 1;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].is_completed == 0) {
                all_completed = 0;
                break;
            }
        }

        if (all_completed == 1) {
            printf(" %d\n", current_time);
            break;
        }
    }
}



void SRTF(Process *processes, int num_processes,char *filename) {
    int current_time = 0;
    int completed = 0;
    char ganttChart[1000];
    strcpy(ganttChart, "Gantt Chart: ");
    int current_process_id = -1;
    // Mo hoac tao file da ghi du lieu
    FILE *outputFile;
    char outputFileName[100]; // Chuui luu ten file output

    printf("\nProcess ID   Burst Time   Arrival Time   Waiting Time   Turnaround Time\n");

    while (completed != num_processes) {
        int shortest = -1;
        int shortest_burst = INT_MAX;

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time < shortest_burst && processes[i].remaining_time > 0) {
                shortest_burst = processes[i].remaining_time;
                shortest = i;
            }
        }

        if (shortest == -1) {
            current_time++;
        } else {
            processes[shortest].remaining_time--;

            if (processes[shortest].remaining_time == 0) {
                completed++;
                int turnaround_time = current_time - processes[shortest].arrival_time + 1;
                int waiting_time = turnaround_time - processes[shortest].burst_time;

                processes[shortest].turnaround_time = turnaround_time;
                processes[shortest].waiting_time = waiting_time;

                printf("%10d%13d%15d%15d%18d\n", processes[shortest].process_id, processes[shortest].burst_time, processes[shortest].arrival_time, waiting_time, turnaround_time);

                shortest_burst = INT_MAX;
                shortest = -1;
            }
            current_time++;
        }

        if (shortest != -1 && current_process_id != processes[shortest].process_id) {
            // Ghi th√¥ng tin v? ti?n tr√¨nh v√†o bi?u ?? Gantt n?u c√≥ ti?n tr√¨nh m?i ???c ch?n
            sprintf(ganttChart + strlen(ganttChart), "P%d---|", processes[shortest].process_id);
            current_process_id = processes[shortest].process_id;
}
    }

    float avg_waiting_time = 0, avg_turnaround_time = 0;
    for (int i = 0; i < num_processes; i++) {
        avg_waiting_time += processes[i].waiting_time;
        avg_turnaround_time += processes[i].turnaround_time;
    }

    avg_waiting_time /= num_processes;
    avg_turnaround_time /= num_processes;

    printf("\nAverage Waiting Time: %.2f\n", avg_waiting_time);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround_time);
    sprintf(outputFileName, "%s_output.txt", filename); 
    
    // Ve bieu do Gantt
    printf("\n%s\n", ganttChart);
    // Mo file da ghi, kh ng m?t du lieu cu
    outputFile = fopen(outputFileName, "a+");

    if (outputFile == NULL) {
        printf("Error opening output file!\n");
        exit(1);
    }

    // Ghi du lieu xuong file
    fprintf(outputFile, "Shortest Remaining Time First - SRTF \n");
    fprintf(outputFile, "Process ID   Burst Time   Arrival Time   Waiting Time   Turnaround Time\n");

    for (int i = 0; i < num_processes; i++) {
        fprintf(outputFile, "%10d%13d%15d%15d%18d\n", processes[i].process_id, processes[i].burst_time, processes[i].arrival_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    fprintf(outputFile, "\nAverage Waiting Time: %.2f\n", avg_waiting_time);
    fprintf(outputFile, "Average Turnaround Time: %.2f\n", avg_turnaround_time);
    fprintf(outputFile, "-------------------------------------------------------------------------------------------\n");

    // dong file
    fclose(outputFile);
}


void RoundRobin(Process *processes, int n, int quantum_time,char *filename) {
    int remaining_time[MAX_PROCESSES] = {0};
    int total_waiting_time = 0, total_turnaround_time = 0;
    
    // Sao chÈp burst_time v‡o remaining_time d? s? d?ng trong thu?t to·n
    for (int i = 0; i < n; ++i) {
        remaining_time[i] = processes[i].burst_time;
    }

    int current_time = 0;
    int completed = 0;
    
    FILE *outputFile;
    char outputFileName[100];
    
    // Mo hoac tao file de ghi du lieu
	sprintf(outputFileName, "%s_output.txt", filename);
	outputFile = fopen(outputFileName, "a+");
	
	if (outputFile == NULL) {
	    printf("Error opening output file!\n");
	    exit(1);
	}
	
	// Ghi du lieu xuong file
	fprintf(outputFile, "Round Robin (Quantum Time = %d)\n", quantum_time);
	fprintf(outputFile, "Process ID   Burst Time   Arrival Time   Turnaround Time   Waiting Time\n");


    printf("\nProcess ID   Burst Time   Arrival Time   Waiting Time   Turnaround Time\n");
    while (completed != n) {
        for (int i = 0; i < n; ++i) {
            if (remaining_time[i] > 0) {
                if (remaining_time[i] <= quantum_time) {
                    // Ti?n trÏnh i ho‡n th‡nh trong m?t quantum_time
                    current_time += remaining_time[i];
                    processes[i].is_completed = 1;
                    remaining_time[i] = 0;
                    completed++;

                    int turnaround_time = current_time - processes[i].arrival_time;
                    int waiting_time = turnaround_time - processes[i].burst_time;

                    printf("%10d%13d%15d%15d%18d\n", processes[i].process_id, processes[i].burst_time, processes[i].arrival_time, waiting_time, turnaround_time);
					fprintf(outputFile, "%10d%13d%15d%15d%18d\n", processes[i].process_id, processes[i].burst_time, processes[i].arrival_time, waiting_time, turnaround_time);

                    total_waiting_time += waiting_time;
                    total_turnaround_time += turnaround_time;
                } else {
                    // Ti?n trÏnh i v?n cÚn th?i gian
                    current_time += quantum_time;
                    remaining_time[i] -= quantum_time;
                }
            }
        }
    }

    float avg_waiting_time = (float)total_waiting_time / n;
    float avg_turnaround_time = (float)total_turnaround_time / n;

    printf("\nAverage Waiting Time: %.2f\n", avg_waiting_time);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround_time);

    fprintf(outputFile, "\nAverage Waiting Time: %.2f\n", avg_waiting_time);
    fprintf(outputFile, "Average Turnaround Time: %.2f\n", avg_turnaround_time);
    fprintf(outputFile, "-------------------------------------------------------------------------------------------\n");

    // –Ûng file
    fclose(outputFile);
}


int main() {
    int choice;
    char filename[20];
    Process processes[MAX_PROCESSES];
    int num_processes;
    int quantum_time;

    do {
        printf("\n=== CPU Scheduling ===\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. SRTF\n");
        printf("4. Round Robin\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
            	
                printf("Enter the input file name: ");
                scanf("%s", filename);
                if (readInputFile(filename, processes, &num_processes) != -1) {
                    FCFS(filename,processes, num_processes);
                    if (strcmp(filename, "input1.txt") == 0) {
        printf("With file input1.txt, processes will be arranged in ascending order according to burst time and random arrival time.\n");
    }
     if (strcmp(filename, "input2.txt") == 0) {
        printf("With file input2.txt, processes will be arranged in descending order according to burst time and random arrival time.\n");
    }
     if (strcmp(filename, "input3.txt") == 0) {
        printf("With the input3.txt file, the processes will be arranged randomly but most processes with large burst times will be at the top.\n");
    }
     if (strcmp(filename, "input4.txt") == 0) {
        printf("With the input4.txt file, the processes will be arranged randomly but most processes with small burst times will be at the top..\n");
    }     
                    // Print FCFS results
                    // ...
                }
                break;
            case 2:
                // Similar steps for SJF
                printf("Enter the input file name: ");
                scanf("%s", filename);
                if (readInputFile(filename, processes, &num_processes) != -1) {
                    SJF(filename);
                    printGanttChartSJF(processes, num_processes);
                    if (strcmp(filename, "input1.txt") == 0) {
        printf("With file input1.txt, processes will be arranged in ascending order according to burst time and random arrival time.\n");
    }
    if (strcmp(filename, "input2.txt") == 0) {
        printf("With file input2.txt, processes will be arranged in descending order according to burst time and random arrival time.\n");
    }
     if (strcmp(filename, "input3.txt") == 0) {
        printf("With the input3.txt file, the processes will be arranged randomly but most processes with large burst times will be at the top.\n");
    }
     if (strcmp(filename, "input4.txt") == 0) {
        printf("With the input4.txt file, the processes will be arranged randomly but most processes with small burst times will be at the top..\n");
    }              // Print FCFS results
                    // ...
                }
                break;
            case 3:
                // Similar steps for SRTF
                 printf("Enter the input file name: ");
                scanf("%s", filename);
                if (readInputFile(filename, processes, &num_processes) != -1) {
                    SRTF(processes, num_processes, filename);
                    if (strcmp(filename, "input1.txt") == 0) {
        printf("With file input1.txt, processes will be arranged in ascending order according to burst time and random arrival time.\n");
    }
    if (strcmp(filename, "input2.txt") == 0) {
        printf("With file input2.txt, processes will be arranged in descending order according to burst time and random arrival time.\n");
    }
      if (strcmp(filename, "input3.txt") == 0) {
        printf("With the input3.txt file, the processes will be arranged randomly but most processes with large burst times will be at the top.\n");
    }   
	 if (strcmp(filename, "input4.txt") == 0) {
        printf("With the input4.txt file, the processes will be arranged randomly but most processes with small burst times will be at the top..\n");
    }              // In k?t qu? c?a SRTF
                    // ...
                }
                break;
                break;
            case 4:
                // Get quantum time for Round Robin
                printf("Enter quantum time: ");
                scanf("%d", &quantum_time);
                printf("Enter the input file name: ");
                scanf("%s", filename);
    

                num_processes = readInputFile(filename, processes, &num_processes);
                 if (readInputFile(filename, processes, &num_processes) != -1) {
        RoundRobin(processes, num_processes, quantum_time,filename);
        if (strcmp(filename, "input1.txt") == 0) {
        printf("With file input1.txt, processes will be arranged in ascending order according to burst time and random arrival time.\n");
    }
    if (strcmp(filename, "input2.txt") == 0) {
        printf("With file input2.txt, processes will be arranged in descending order according to burst time and random arrival time.\n");
    }
     if (strcmp(filename, "input3.txt") == 0) {
        printf("With the input3.txt file, the processes will be arranged randomly but most processes with large burst times will be at the top.\n");
    }
     if (strcmp(filename, "input4.txt") == 0) {
        printf("With the input4.txt file, the processes will be arranged randomly but most processes with small burst times will be at the top..\n");
    }     
    }
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
