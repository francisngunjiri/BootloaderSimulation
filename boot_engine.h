#ifndef BOOT_ENGINE_H
#define BOOT_ENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BOOT_OPTION_NONE,
    BOOT_OPTION_LINUX,
    BOOT_OPTION_WINDOWS,
    BOOT_OPTION_UEFI
} BootOption;

typedef enum {
    BOOT_STAGE_OFF,
    BOOT_STAGE_BIOS,
    BOOT_STAGE_MBR,
    BOOT_STAGE_MENU,
    BOOT_STAGE_LOADER,
    BOOT_STAGE_KERNEL,
    BOOT_STAGE_COMPLETE
} BootStage;

typedef struct {
    BootStage current_stage;
    BootOption selected_option;
    unsigned int program_counter;
    unsigned int memory_usage;
} MachineState;

struct BootEvent {
    const char* event_name;
    int timestamp_ms;
    int stage_id;
    unsigned int pc_value;
    unsigned int memory_value;
};

typedef struct {
    int total_stages_completed;
    unsigned int peak_memory_usage;
    unsigned int final_program_counter;
    int total_boot_time_ms;
    BootOption selected_os;
    int stage_count;
} BootStatistics;

struct BootProfile {
    char profile_name[64];
    BootOption boot_option;
    unsigned int custom_stages;
    int flags;
};

struct BootDebugger {
    int breakpoint_stage;
    int is_stepping;
    int step_count;
};

void init_machine_state(MachineState* state);

void advance_boot_stage(MachineState* state);

void select_boot_option(MachineState* state, BootOption option);

const char* get_stage_name(BootStage stage);

const char* get_option_name(BootOption option);

void boot_event_log(struct BootEvent* event);

void boot_statistics_update(MachineState* state, BootStatistics* stats);

void boot_statistics_init(BootStatistics* stats);

void boot_statistics_print(BootStatistics* stats);

void boot_profile_save(const char* filename, struct BootProfile* profile);

void boot_profile_load(const char* filename, struct BootProfile* profile);

void boot_profile_apply(MachineState* state, struct BootProfile* profile);

void boot_debugger_init(struct BootDebugger* debugger);

void boot_debugger_set_breakpoint(struct BootDebugger* debugger, int stage);

void boot_debugger_step(struct BootDebugger* debugger);

int boot_debugger_check_breakpoint(struct BootDebugger* debugger, int current_stage);

int boot_plugin_register(const char* plugin_name, void (*callback)(MachineState*));

void boot_plugin_execute(MachineState* state, const char* plugin_name);

#ifdef __cplusplus
}
#endif

#endif