# Bootloader Simulation - Architecture Documentation

## Overview

This document provides a detailed technical overview of the bootloader simulator's architecture, design patterns, and component interactions.

## System Design

### Layered Architecture

```
┌────────────────────────────────────────┐
│      Presentation Layer (GTKmm)        │
│  ─────────────────────────────────────  │
│  • BootScreen (Terminal Display)       │
│  • BootloaderSimWindow (Main Window)   │
│  • Event Handlers (Callbacks)          │
│  • Button Controls                     │
└────────────────┬─────────────────────┘
                 │
        ┌────────▼────────┐
        │   Business      │
        │   Logic Layer   │
        │  ─────────────  │
        │  • State Mgt    │
        │  • Boot Logic   │
        │  • Auto-boot    │
        └────────┬────────┘
                 │
┌────────────────▼─────────────────────┐
│       Engine Layer (C)                │
│  ─────────────────────────────────────  │
│  • boot_engine.c (State Machine)       │
│  • Memory Management                   │
│  • Program Counter Simulation          │
│  • Boot Stage Transitions              │
└────────────────────────────────────────┘
```

## Component Details

### 1. Boot Engine (C) - Core Simulator

**File**: `boot_engine.c` & `boot_engine.h`

#### Data Structures

```c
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
```

#### Key Functions

**`void init_machine_state(MachineState* state)`**
- Initializes boot state to OFF
- Clears program counter and memory
- Resets boot option selection
- Called on application startup and reset

**`void select_boot_option(MachineState* state, BootOption option)`**
- Sets the user-selected OS
- Called when user clicks boot menu button
- Triggers different boot paths

**`void advance_boot_stage(MachineState* state)`**
- Transitions to next boot stage
- Updates memory and program counter based on OS
- Prints status to console
- Core state machine logic

**`const char* get_stage_name(BootStage stage)`**
- Returns display name for boot stage
- Used for UI rendering
- Maps enum to human-readable text

**`const char* get_option_name(BootOption option)`**
- Returns display name for selected OS
- Used in status displays

#### Boot Path Logic

Different memory and program counter values based on selected OS:

```
Linux Boot Path:
OFF (0KB) → BIOS (10KB) → MBR (20KB) → MENU (30KB) → 
LOADER (100KB) → KERNEL (8MB) → COMPLETE (16MB)

Windows Boot Path:
OFF (0KB) → BIOS (10KB) → MBR (20KB) → MENU (30KB) → 
LOADER (150KB) → KERNEL (6MB) → COMPLETE (20MB)

UEFI Shell Path:
OFF (0KB) → BIOS (10KB) → MBR (20KB) → MENU (30KB) → 
LOADER (120KB) → KERNEL (4MB) → COMPLETE (2MB)
```

### 2. GUI Layer (C++) - User Interface

**File**: `main.cpp`

#### BootScreen Class

Custom widget for terminal-style output.

```cpp
class BootScreen : public Gtk::Box {
    Gtk::TextView* m_text_view;
    Glib::RefPtr<Gtk::TextBuffer> m_text_buffer;
    
    void clear_screen();          // Clear all text
    void append_line(string);     // Add line with newline
    void scroll_to_end();         // Auto-scroll to bottom
    std::string get_text();       // Retrieve all text
};
```

**Styling**: Green text on black background using CSS providers for authentic terminal look.

#### BootloaderSimWindow Class

Main application window managing the simulation.

```cpp
class BootloaderSimWindow : public Gtk::ApplicationWindow {
    // State
    MachineState m_state;
    bool m_auto_boot_running;
    sigc::connection m_auto_boot_conn;
    
    // UI Elements
    BootScreen m_boot_screen;
    Gtk::Box m_main_box, m_button_box, m_menu_box;
    Gtk::Button m_step_button, m_reset_button, m_auto_button;
    Gtk::Button m_linux_button, m_windows_button, m_uefi_button;
    
    // Event Handlers
    void on_step_button_clicked();
    void on_reset_button_clicked();
    void on_auto_boot_clicked();
    void on_linux_clicked();
    void on_windows_clicked();
    void on_uefi_clicked();
    bool on_auto_boot_step();
    
    // Display Logic
    void display_boot_screen();
    std::string format_hex(unsigned int value);
};
```

#### Event Flow

```
User Action
    ↓
Button Signal (sigc::signal)
    ↓
Event Handler (on_X_clicked)
    ↓
State Update (boot_engine functions)
    ↓
Display Update (display_boot_screen)
    ↓
GUI Refresh (Gtk Update)
    ↓
Visual Feedback
```

#### Signal Connections

```cpp
// Control buttons
m_step_button.signal_clicked().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_step_button_clicked)
);

// Boot menu buttons (disabled until MENU stage)
m_linux_button.signal_clicked().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_linux_clicked)
);

// Auto-boot timer
Glib::signal_timeout().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_auto_boot_step),
    1000  // 1 second interval
);
```

### 3. Display System

#### Screen Content Mapping

Each boot stage has specific display content:

**BOOT_STAGE_OFF**
```
[*] System powered OFF
[*] Press 'Step' or 'Auto Boot' to begin boot sequence
```

**BOOT_STAGE_BIOS**
```
[*] Initializing BIOS/UEFI...
[*] Running Power-On Self Test (POST)
[*] Detecting hardware...
    - CPU: Detected
    - RAM: 8192 MB
    - Storage: 256 GB SSD
[*] Program Counter: 0xFFFF
[*] Memory Used: 10 KB
```

**BOOT_STAGE_MENU**
```
[✓] MBR loaded successfully
[*] Please select a boot option:

  1. Linux (Default)    - Linux kernel and OS
  2. Windows            - Windows NT bootloader
  3. UEFI Shell         - UEFI firmware shell
```

**BOOT_STAGE_LOADER** (OS-specific)
```
Linux:
[*] Loading Secondary Bootloader (GRUB Stage 2)...

Windows:
[*] Loading Windows NT Bootloader...
[*] Initializing Boot Configuration Database (BCD)...

UEFI:
[*] Entering UEFI Shell mode...
```

**BOOT_STAGE_COMPLETE** (OS-specific)
```
Linux:
username@localhost:~$

Windows:
C:\Users\Administrator>

UEFI:
Shell>
```

## Data Flow Diagram

### Step Mode
```
User clicks Step
      ↓
on_step_button_clicked()
      ↓
advance_boot_stage(&m_state)
      ↓
Boot engine updates:
  - current_stage++
  - program_counter = new_value
  - memory_usage = new_value
      ↓
display_boot_screen()
      ↓
GTKmm renders changes
      ↓
User sees new boot message
```

### Auto Boot Mode
```
User clicks Auto Boot
      ↓
on_auto_boot_clicked()
      ↓
Glib::signal_timeout(1000ms) connects
      ↓
Every 1 second:
  on_auto_boot_step() called
      ↓
If menu stage & no selection:
  Auto-select Linux
      ↓
advance_boot_stage()
      ↓
display_boot_screen()
      ↓
Repeat until COMPLETE
      ↓
Timer disconnects
      ↓
User sees final login screen
```

### Menu Selection Flow
```
At BOOT_STAGE_MENU:
      ↓
Menu buttons enabled
      ↓
User clicks: Linux/Windows/UEFI
      ↓
on_linux/windows/uefi_clicked()
      ↓
select_boot_option(&m_state, BOOT_OPTION_*)
      ↓
display_boot_screen()
  (shows selected OS in header)
      ↓
User clicks Step to continue
      ↓
advance_boot_stage()
  (uses selected_option for boot path)
      ↓
OS-specific bootloader shown
```

## Key Design Decisions

### 1. C/C++ Separation
- **C for Engine**: Simplicity, portability, educational clarity
- **C++ for GUI**: Object-oriented, signal handling, modern features
- **Interface**: C functions called from C++ through extern "C"

### 2. State Machine Pattern
- Linear progression through boot stages
- Conditional branching based on OS selection
- Easy to trace and understand boot flow

### 3. Memory Model
- Realistic progression through boot
- Different path for each OS
- Demonstrates real boot sequence complexity

### 4. Program Counter Simulation
- Authentic memory addressing
- OS-specific address spaces
- Visual indication of boot progress

### 5. Terminal Emulation
- Green-on-black for authenticity
- Monospace font for alignment
- Auto-scroll for continuous display
- Clear stage separation

## Integration Points

### GTKmm Integration
```cpp
// Create application
auto app = Gtk::Application::create("org.bootloader.simulator");

// Signal handling
app->signal_activate().connect([&] {
    auto window = Gtk::make_managed<BootloaderSimWindow>();
    app->add_window(*window);
    window->present();
});

// Run event loop
return app->run(argc, argv);
```

### Boot Engine Integration
```cpp
// Initialize C struct
init_machine_state(&m_state);

// Advance simulation
advance_boot_stage(&m_state);

// Select OS
select_boot_option(&m_state, BOOT_OPTION_LINUX);

// Get display names
get_stage_name(m_state.current_stage);
get_option_name(m_state.selected_option);
```

## Extensibility Points

### Adding New Boot Stages
1. Add enum value in `boot_engine.h`
2. Add case in `advance_boot_stage()`
3. Update `get_stage_name()`
4. Add UI branch in `display_boot_screen()`

### Adding New OS Options
1. Extend `BootOption` enum
2. Add selection button to GUI
3. Create boot path logic with distinct values
4. Add display messages for new stages
5. Create final login screen message

### Adding Real VTK Visualization
1. Replace `VtkDisplay.h` placeholder implementation
2. Create 3D model of boot components
3. Animate state transitions
4. Map boot stages to 3D visualization
5. Render memory layout dynamically

## Performance Considerations

### Memory Efficiency
- Uses stack allocation for structures
- No unnecessary dynamic allocation
- Stateless boot engine functions
- Single MachineState object maintained

### CPU Usage
- Event-driven architecture
- Timer-based auto-boot (not busy loop)
- Efficient GTK rendering
- Minimal display updates

### Responsiveness
- Instant button response
- No blocking operations
- Smooth 1-second auto-boot timing
- Clean state transitions

## Testing Strategy

### Unit Testing (Boot Engine)
```c
void test_boot_sequence() {
    MachineState state;
    init_machine_state(&state);
    // Verify initial state
    
    select_boot_option(&state, BOOT_OPTION_LINUX);
    // Verify option set
    
    for (int i = 0; i < 6; i++) {
        advance_boot_stage(&state);
        // Verify progression
    }
}
```

### Integration Testing (GUI)
- Button clicks update state
- Display reflects state changes
- Auto-boot completes all stages
- Reset clears state properly

### User Acceptance Testing
- All three OS paths work
- Menu selection changes boot sequence
- Memory values are realistic
- Program counter progresses logically

## Future Architecture Enhancements

1. **Plugin System**: Load custom boot paths dynamically
2. **Event System**: Publish/subscribe for boot events
3. **Boot Profiles**: Save/load custom boot configurations
4. **Debugging Interface**: Step through boot with breakpoints
5. **Statistics Engine**: Collect and display boot metrics
6. **Real Hardware Interface**: Connect to actual bootloader code

---

**Last Updated**: December 2025
**Version**: 1.0.0
