// #include <stdio.h>
// #include <stdlib.h>
// #include <dirent.h>
// #include <string.h>
// #include <unistd.h>
// #include <ctype.h>

// // Function to check if a string is all digits (means it's a process ID)
// int is_number(const char *str) {
//     while (*str) {
//         if (!isdigit(*str++))
//             return 0;
//     }
//     return 1;
// }

// // Function to get total CPU time from /proc/stat
// unsigned long long get_total_cpu_time() {
//     FILE *fp = fopen("/proc/stat", "r");
//     if (!fp) return 0;

//     char line[256];
//     unsigned long long user, nice, system, idle, iowait, irq, softirq, steal;
//     fgets(line, sizeof(line), fp);
//     sscanf(line, "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
//            &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);
//     fclose(fp);

//     return user + nice + system + idle + iowait + irq + softirq + steal;
// }

// // Function to get process CPU time from /proc/[pid]/stat
// unsigned long long get_process_cpu_time(int pid) {
//     char path[64];
//     sprintf(path, "/proc/%d/stat", pid);

//     FILE *fp = fopen(path, "r");
//     if (!fp) return 0;

//     unsigned long long utime, stime;
//     char temp[256];
//     for (int i = 0; i < 13; i++) fscanf(fp, "%s", temp); // skip first 13 fields
//     fscanf(fp, "%llu %llu", &utime, &stime); // read user + system time

//     fclose(fp);
//     return utime + stime;
// }

// int main() {
//     struct dirent *entry;
//     DIR *proc_dir;

//     // Step 1: Initial reading
//     proc_dir = opendir("/proc");
//     if (!proc_dir) {
//         perror("Cannot open /proc directory");
//         return 1;
//     }

//     printf("Tracking CPU usage for 5 seconds...\n\n");

//     // Step 2: First snapshot (before sleep)
//     unsigned long long total1 = get_total_cpu_time();
//     unsigned long long proc_cpu[32768] = {0}; // store first reading for each pid

//     while ((entry = readdir(proc_dir)) != NULL) {
//         if (is_number(entry->d_name)) {
//             int pid = atoi(entry->d_name);
//             proc_cpu[pid] = get_process_cpu_time(pid);
//         }
//     }
//     closedir(proc_dir);

//     // Wait 5 seconds
//     sleep(5);

//     // Step 3: Second snapshot (after sleep)
//     unsigned long long total2 = get_total_cpu_time();
//     unsigned long long total_diff = total2 - total1;

//     proc_dir = opendir("/proc");
//     if (!proc_dir) return 1;

//     printf("PID\tCPU%%\n");
//     printf("-----------------\n");

//     FILE *log = fopen("cpu_usage.log", "w");
//     if (!log) {
//         perror("Cannot open log file");
//         return 1;
//     }

//     // Step 4: Calculate CPU usage difference
//     while ((entry = readdir(proc_dir)) != NULL) {
//         if (is_number(entry->d_name)) {
//             int pid = atoi(entry->d_name);
//             unsigned long long proc2 = get_process_cpu_time(pid);

//             if (proc_cpu[pid] > 0 && total_diff > 0) {
//                 double usage = 100.0 * (proc2 - proc_cpu[pid]) / total_diff;
//                 if (usage > 0.1) { // print only if noticeable usage
//                     printf("%d\t%.2f%%\n", pid, usage);
//                     fprintf(log, "PID %d: %.2f%% CPU\n", pid, usage);
//                 }
//             }
//         }
//     }

//     fclose(log);
//     closedir(proc_dir);

//     printf("\nCPU usage saved in cpu_usage.log\n");
//     printf("Recommendation: Check high CPU%% processes and optimize them.\n");

//     return 0;
// }

// 

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("Tracking CPU usage for 5 seconds...\n\n");

    FILE *log = fopen("cpu_usage.log", "w");
    if (!log) {
        perror("Cannot open log file");
        return 1;
    }

    for (int i = 1; i <= 5; i++) {
        printf("=== Iteration %d ===\n", i);

        FILE *fp = popen("ps -Ao pid,pcpu,comm --sort=-%cpu | head -n 10", "r");
        if (!fp) {
            perror("Failed to run ps command");
            fclose(log);
            return 1;
        }

        char line[256];
        fprintf(log, "=== Iteration %d ===\n", i);
        printf("PID\tCPU%%\tCOMMAND\n");
        printf("-----------------------------\n");

        fgets(line, sizeof(line), fp);
        while (fgets(line, sizeof(line), fp)) {
            fprintf(log, "%s", line);
            printf("%s", line);
        }

        pclose(fp);
        printf("\nSleeping 5 seconds before next check...\n\n");
        sleep(5);
    }

    fclose(log);
    printf("\n✅ CPU usage logged in cpu_usage.log\n");
    return 0;
}