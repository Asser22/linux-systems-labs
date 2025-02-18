#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function prototypes
void get_host_name(char *hostname);
void get_cpu_info(char *cpu_type, char *cpu_model, int *cpu_cores);
void get_kernel_version(char *kernel_version);
void get_memory_info(long *mem_configured, long *mem_available);
void get_uptime(long *days, long *hours, long *minutes, long *seconds);
void get_cpu_times(long *user_mode, long *system_mode, long *idle_mode);

int main() {
    char hostname[BUFFER_SIZE] = "Unknown";
    char cpu_type[BUFFER_SIZE] = "Unknown";
    char cpu_model[BUFFER_SIZE] = "Unknown";
    char kernel_version[BUFFER_SIZE] = "Unknown";
    int cpu_cores = 0;
    long mem_configured = 0, mem_available = 0;
    long days = 0, hours = 0, minutes = 0, seconds = 0;
    long user_mode = 0, system_mode = 0, idle_mode = 0;

    // Retrieve system information
    get_host_name(hostname);
    get_cpu_info(cpu_type, cpu_model, &cpu_cores);
    get_kernel_version(kernel_version);
    get_memory_info(&mem_configured, &mem_available);
    get_uptime(&days, &hours, &minutes, &seconds);
    get_cpu_times(&user_mode, &system_mode, &idle_mode);

    // Print formatted system information
    printf("----------------------------------------------------------------------------\n");
    printf("                             System Information                             \n");
    printf("----------------------------------------------------------------------------\n");
    printf("Current Host Name:           %s\n", hostname);
    printf("CPU Type:                    %s\n", cpu_type);
    printf("CPU Model:                   %s\n", cpu_model);
    printf("CPU Cores:                   %d\n", cpu_cores);
    printf("Kernel Version:              %s\n", kernel_version);
    printf("Memory Configured:           %ld kB\n", mem_configured);
    printf("Memory Available:            %ld kB\n", mem_available);
    printf("Uptime:                      %ld:%02ld:%02ld:%02ld\n", days, hours, minutes, seconds);
    printf("Time Spent in User Mode:     %ld ms\n", user_mode);
    printf("Time Spent in System Mode:   %ld ms\n", system_mode);
    printf("Time Spent in Idle Mode:     %ld ms\n", idle_mode);
    printf("----------------------------------------------------------------------------\n");

    return 0;
}

// Function to get hostname
void get_host_name(char *hostname) {
    FILE *file = fopen("/proc/sys/kernel/hostname", "r");
    if (file) {
        fgets(hostname, BUFFER_SIZE, file);
        hostname[strcspn(hostname, "\n")] = '\0';  // Remove newline
        fclose(file);
    }
}

void get_cpu_info(char *cpu_type, char *cpu_model, int *cpu_cores) {
    FILE *file = fopen("/proc/cpuinfo", "r");
    char buffer[BUFFER_SIZE];
    int cores_count = 0;  // Counter for processors

    if (!file) return;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        if (strncmp(buffer, "CPU implementer", 15) == 0) {
            if (strstr(buffer, "0x61")) {
                strcpy(cpu_type, "Apple Silicon");
                strcpy(cpu_model, "Apple Silicon (M1/M2/M3)");
            }
        }
        if (strncmp(buffer, "vendor_id", 9) == 0) {
            sscanf(buffer, "vendor_id : %[^\n]", cpu_type);
        }
        if (strncmp(buffer, "model", 5) == 0) {
            sscanf(buffer, "model : %[^\n]", cpu_model);
        }
        if (strncmp(buffer, "cpu cores", 9) == 0) {
            sscanf(buffer, "cpu cores : %d", cpu_cores);
        }
        if (strncmp(buffer, "processor", 9) == 0) {
            cores_count++;  // Count occurrences of "processor" field
        }
    }

    fclose(file);

    // If `cpu cores` wasn't found, use counted processors instead
    if (*cpu_cores == 0) {
        *cpu_cores = cores_count;
    }
}

// Function to get kernel version
void get_kernel_version(char *kernel_version) {
    FILE *file = fopen("/proc/version", "r");
    if (file) {
        fgets(kernel_version, BUFFER_SIZE, file);
        kernel_version[strcspn(kernel_version, "\n")] = '\0';  // Remove newline
        fclose(file);
    }
}

// Function to get memory information
void get_memory_info(long *mem_configured, long *mem_available) {
    FILE *file = fopen("/proc/meminfo", "r");
    char buffer[BUFFER_SIZE];

    if (!file) return;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        if (strncmp(buffer, "MemTotal:", 9) == 0) {
            sscanf(buffer, "MemTotal: %ld kB", mem_configured);
        }
        if (strncmp(buffer, "MemAvailable:", 12) == 0) {
            sscanf(buffer, "MemAvailable: %ld kB", mem_available);
        }
    }

    fclose(file);
}

// Function to get uptime
void get_uptime(long *days, long *hours, long *minutes, long *seconds) {
    FILE *file = fopen("/proc/uptime", "r");
    double uptime_seconds = 0;

    if (!file) return;

    fscanf(file, "%lf", &uptime_seconds);
    fclose(file);

    *days = (long)(uptime_seconds / 86400);
    *hours = (long)(uptime_seconds / 3600) % 24;
    *minutes = (long)(uptime_seconds / 60) % 60;
    *seconds = (long)uptime_seconds % 60;
}

// Function to get CPU usage times
void get_cpu_times(long *user_mode, long *system_mode, long *idle_mode) {
    FILE *file = fopen("/proc/stat", "r");
    char buffer[BUFFER_SIZE];
    char cpu_label[16];
    long user, nice, system, idle;

    if (!file) return;

    if (fgets(buffer, BUFFER_SIZE, file)) {
        sscanf(buffer, "%s %ld %ld %ld %ld", cpu_label, &user, &nice, &system, &idle);
        *user_mode = user * 10;
        *system_mode = system * 10;
        *idle_mode = idle * 10;
    }

    fclose(file);
}
