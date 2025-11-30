#include "boot_engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void custom_plugin_handler(MachineState* state) {
    printf("  [PLUGIN] Custom bootloader detected!\n");
    printf("  [PLUGIN] Applying custom memory settings\n");
    state->memory_usage += 256;
}

void example_plugin_handler(MachineState* state) {
    printf("  [PLUGIN] Example plugin executed\n");
    printf("  [PLUGIN] Current PC: 0x%X\n", state->program_counter);
}

void demonstrate_statistics() {
    printf("\n========== STATISTICS EXAMPLE ==========\n");
    
    MachineState state;
    BootStatistics stats;
    
    init_machine_state(&state);
    boot_statistics_init(&stats);
    
    select_boot_option(&state, BOOT_OPTION_LINUX);
    
    for (int i = 0; i < 7; i++) {
        advance_boot_stage(&state);
        boot_statistics_update(&state, &stats);
    }
    
    boot_statistics_print(&stats);
}

void demonstrate_profiles() {
    printf("\n========== PROFILES EXAMPLE ==========\n");
    
    struct BootProfile linux_profile;
    struct BootProfile windows_profile;
    
    strcpy(linux_profile.profile_name, "Linux Server");
    linux_profile.boot_option = BOOT_OPTION_LINUX;
    linux_profile.custom_stages = 0;
    linux_profile.flags = 0;
    
    strcpy(windows_profile.profile_name, "Windows Workstation");
    windows_profile.boot_option = BOOT_OPTION_WINDOWS;
    windows_profile.custom_stages = 0;
    windows_profile.flags = 1;
    
    boot_profile_save("linux_profile.bin", &linux_profile);
    boot_profile_save("windows_profile.bin", &windows_profile);
    
    struct BootProfile loaded_profile;
    boot_profile_load("linux_profile.bin", &loaded_profile);
    
    MachineState state;
    init_machine_state(&state);
    boot_profile_apply(&state, &loaded_profile);
}

void demonstrate_debugger() {
    printf("\n========== DEBUGGER EXAMPLE ==========\n");
    
    struct BootDebugger debugger;
    boot_debugger_init(&debugger);
    
    boot_debugger_set_breakpoint(&debugger, BOOT_STAGE_KERNEL);
    
    MachineState state;
    init_machine_state(&state);
    select_boot_option(&state, BOOT_OPTION_LINUX);
    
    printf("Stepping through boot:\n");
    for (int i = 0; i < 6; i++) {
        boot_debugger_step(&debugger);
        advance_boot_stage(&state);
        
        if (boot_debugger_check_breakpoint(&debugger, state.current_stage)) {
            printf("  [BREAKPOINT] Execution paused at: %s\n", get_stage_name(state.current_stage));
        }
    }
}

void demonstrate_plugins() {
    printf("\n========== PLUGINS EXAMPLE ==========\n");
    
    boot_plugin_register("custom_bootloader", custom_plugin_handler);
    boot_plugin_register("example_mod", example_plugin_handler);
    
    MachineState state;
    init_machine_state(&state);
    select_boot_option(&state, BOOT_OPTION_LINUX);
    
    advance_boot_stage(&state);
    boot_plugin_execute(&state, "custom_bootloader");
    
    advance_boot_stage(&state);
    boot_plugin_execute(&state, "example_mod");
}

void demonstrate_events() {
    printf("\n========== EVENTS EXAMPLE ==========\n");
    
    MachineState state;
    init_machine_state(&state);
    select_boot_option(&state, BOOT_OPTION_UEFI);
    
    for (int i = 0; i < 7; i++) {
        advance_boot_stage(&state);
    }
    
    printf("Events were logged internally during boot sequence\n");
}

int main() {
    printf("Bootloader Simulation - Advanced Features Demo\n\n");
    
    demonstrate_statistics();
    demonstrate_profiles();
    demonstrate_debugger();
    demonstrate_plugins();
    demonstrate_events();
    
    printf("\n========== DEMO COMPLETE ==========\n");
    printf("All features demonstrated successfully!\n");
    
    return 0;
}
