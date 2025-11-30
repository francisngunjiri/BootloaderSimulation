#include "boot_engine.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_PLUGINS 10
#define MAX_EVENTS 100

static int plugin_count = 0;
static struct {
    char name[64];
    void (*callback)(MachineState*);
} plugins[MAX_PLUGINS];

static struct BootEvent event_log[MAX_EVENTS];
static int event_count = 0;
static int boot_start_time = 0;

void init_machine_state(MachineState* state) {
    if (!state) return;
    state->current_stage = BOOT_STAGE_OFF;
    state->selected_option = BOOT_OPTION_NONE;
    state->program_counter = 0x0000;
    state->memory_usage = 0;
    boot_start_time = (int)(clock() / (CLOCKS_PER_SEC / 1000));
}

void select_boot_option(MachineState* state, BootOption option) {
    if (!state) return;
    state->selected_option = option;
}

void advance_boot_stage(MachineState* state) {
    if (!state) return;
    
    if (state->current_stage < BOOT_STAGE_COMPLETE) {
        state->current_stage++;
    }

    switch (state->current_stage) {
        case BOOT_STAGE_BIOS:
            state->program_counter = 0xFFFF;
            state->memory_usage = 10;
            break;
        case BOOT_STAGE_MBR:
            state->program_counter = 0x7C00;
            state->memory_usage = 20;
            break;
        case BOOT_STAGE_MENU:
            state->program_counter = 0x8000;
            state->memory_usage = 30;
            break;
        case BOOT_STAGE_LOADER:
            if (state->selected_option == BOOT_OPTION_WINDOWS) {
                state->program_counter = 0x200000;
                state->memory_usage = 150;
            } else if (state->selected_option == BOOT_OPTION_UEFI) {
                state->program_counter = 0x4000000;
                state->memory_usage = 120;
            } else {
                state->program_counter = 0x10000;
                state->memory_usage = 100;
            }
            break;
        case BOOT_STAGE_KERNEL:
            if (state->selected_option == BOOT_OPTION_WINDOWS) {
                state->program_counter = 0x400000;
                state->memory_usage = 1024 * 6;
            } else if (state->selected_option == BOOT_OPTION_UEFI) {
                state->program_counter = 0x5000000;
                state->memory_usage = 1024 * 4;
            } else {
                state->program_counter = 0xC0000000;
                state->memory_usage = 1024 * 8;
            }
            break;
        case BOOT_STAGE_COMPLETE:
            state->program_counter = 0x0000;
            if (state->selected_option == BOOT_OPTION_WINDOWS) {
                state->memory_usage = 1024 * 20;
                printf("Windows Boot Complete! System Ready.\n");
            } else if (state->selected_option == BOOT_OPTION_UEFI) {
                state->memory_usage = 1024 * 2;
                printf("UEFI Shell Ready. Waiting for commands.\n");
            } else {
                state->memory_usage = 1024 * 16;
                printf("Linux Boot Complete! System Ready.\n");
            }
            break;
        default:
            break;
    }
    
    struct BootEvent event;
    event.event_name = get_stage_name(state->current_stage);
    event.timestamp_ms = (int)(clock() / (CLOCKS_PER_SEC / 1000)) - boot_start_time;
    event.stage_id = state->current_stage;
    event.pc_value = state->program_counter;
    event.memory_value = state->memory_usage;
    boot_event_log(&event);
    
    printf("Stage: %s | PC: 0x%X | Memory: %u KB\n", 
           get_stage_name(state->current_stage), 
           state->program_counter, 
           state->memory_usage);
}

const char* get_stage_name(BootStage stage) {
    switch (stage) {
        case BOOT_STAGE_OFF: return "OFF/IDLE";
        case BOOT_STAGE_BIOS: return "BIOS/UEFI Initialization";
        case BOOT_STAGE_MBR: return "Load MBR/GPT (Sector 0)";
        case BOOT_STAGE_MENU: return "Boot Menu";
        case BOOT_STAGE_LOADER: return "Load Bootloader";
        case BOOT_STAGE_KERNEL: return "Load Kernel";
        case BOOT_STAGE_COMPLETE: return "System Ready";
    }
    return "UNKNOWN";
}

const char* get_option_name(BootOption option) {
    switch (option) {
        case BOOT_OPTION_LINUX: return "Linux";
        case BOOT_OPTION_WINDOWS: return "Windows";
        case BOOT_OPTION_UEFI: return "UEFI Shell";
        case BOOT_OPTION_NONE: return "None";
    }
    return "UNKNOWN";
}

void boot_event_log(struct BootEvent* event) {
    if (!event || event_count >= MAX_EVENTS) return;
    event_log[event_count++] = *event;
}

void boot_statistics_init(BootStatistics* stats) {
    if (!stats) return;
    stats->total_stages_completed = 0;
    stats->peak_memory_usage = 0;
    stats->final_program_counter = 0;
    stats->total_boot_time_ms = 0;
    stats->selected_os = BOOT_OPTION_NONE;
    stats->stage_count = 0;
}

void boot_statistics_update(MachineState* state, BootStatistics* stats) {
    if (!state || !stats) return;
    
    stats->total_stages_completed = state->current_stage;
    stats->selected_os = state->selected_option;
    stats->final_program_counter = state->program_counter;
    
    if (state->memory_usage > stats->peak_memory_usage) {
        stats->peak_memory_usage = state->memory_usage;
    }
    
    if (state->current_stage == BOOT_STAGE_COMPLETE) {
        stats->total_boot_time_ms = (int)(clock() / (CLOCKS_PER_SEC / 1000)) - boot_start_time;
        stats->stage_count = event_count;
    }
}

void boot_statistics_print(BootStatistics* stats) {
    if (!stats) return;
    
    printf("\n=== Boot Statistics ===\n");
    printf("OS Selected: %s\n", get_option_name(stats->selected_os));
    printf("Stages Completed: %d\n", stats->total_stages_completed);
    printf("Peak Memory Usage: %u KB\n", stats->peak_memory_usage);
    printf("Final Program Counter: 0x%X\n", stats->final_program_counter);
    printf("Total Boot Time: %d ms\n", stats->total_boot_time_ms);
    printf("Total Events Logged: %d\n", stats->stage_count);
    printf("======================\n\n");
}

void boot_profile_save(const char* filename, struct BootProfile* profile) {
    if (!filename || !profile) return;
    
    FILE* f = fopen(filename, "wb");
    if (f) {
        fwrite(profile, sizeof(struct BootProfile), 1, f);
        fclose(f);
        printf("Profile saved to %s\n", filename);
    }
}

void boot_profile_load(const char* filename, struct BootProfile* profile) {
    if (!filename || !profile) return;
    
    FILE* f = fopen(filename, "rb");
    if (f) {
        fread(profile, sizeof(struct BootProfile), 1, f);
        fclose(f);
        printf("Profile loaded from %s\n", filename);
    }
}

void boot_profile_apply(MachineState* state, struct BootProfile* profile) {
    if (!state || !profile) return;
    
    select_boot_option(state, profile->boot_option);
    printf("Profile applied: %s\n", profile->profile_name);
}

void boot_debugger_init(struct BootDebugger* debugger) {
    if (!debugger) return;
    debugger->breakpoint_stage = -1;
    debugger->is_stepping = 0;
    debugger->step_count = 0;
}

void boot_debugger_set_breakpoint(struct BootDebugger* debugger, int stage) {
    if (!debugger) return;
    debugger->breakpoint_stage = stage;
    printf("Breakpoint set at stage %d\n", stage);
}

void boot_debugger_step(struct BootDebugger* debugger) {
    if (!debugger) return;
    debugger->is_stepping = 1;
    debugger->step_count++;
    printf("Step %d\n", debugger->step_count);
}

int boot_debugger_check_breakpoint(struct BootDebugger* debugger, int current_stage) {
    if (!debugger) return 0;
    return (debugger->breakpoint_stage == current_stage);
}

int boot_plugin_register(const char* plugin_name, void (*callback)(MachineState*)) {
    if (!plugin_name || !callback || plugin_count >= MAX_PLUGINS) {
        return -1;
    }
    
    strncpy(plugins[plugin_count].name, plugin_name, 63);
    plugins[plugin_count].callback = callback;
    plugin_count++;
    
    printf("Plugin registered: %s\n", plugin_name);
    return plugin_count - 1;
}

void boot_plugin_execute(MachineState* state, const char* plugin_name) {
    if (!state || !plugin_name) return;
    
    for (int i = 0; i < plugin_count; i++) {
        if (strcmp(plugins[i].name, plugin_name) == 0) {
            printf("Executing plugin: %s\n", plugin_name);
            plugins[i].callback(state);
            return;
        }
    }
    
    printf("Plugin not found: %s\n", plugin_name);
}