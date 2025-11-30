# Developer Guide

## Project Overview

The Bootloader Simulator is an educational tool demonstrating OS boot sequences with:
- **C backend** - Boot state machine and logic
- **C++ frontend** - GTKmm GUI and display
- **Multi-OS support** - Linux, Windows, UEFI paths

## Directory Structure

```
BootloaderSimulation/
├── CMakeLists.txt           # Build configuration
├── README.md                # Main documentation
├── ARCHITECTURE.md          # Technical design
├── QUICKSTART.md            # User guide
├── DEVELOPER.md             # This file
├── boot_engine.h            # C interface header
├── boot_engine.c            # C state machine implementation
├── main.cpp                 # C++ GUI implementation
├── VtkDisplay.h             # VTK visualization (placeholder)
└── build/                   # Build output
    ├── BootloaderSim        # Executable
    ├── CMakeCache.txt
    ├── Makefile
    └── ...
```

## Build System

### CMake Configuration

```cmake
# Key settings in CMakeLists.txt
set(CMAKE_CXX_STANDARD 17)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM gtkmm-4.0)
find_package(VTK COMPONENTS CommonCore RenderingContextOpenGL2 InteractionStyle)
```

### Build Steps

```bash
# Configure
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Build
make

# Clean rebuild
rm -rf build && mkdir build && cd build && cmake .. && make

# Debug build
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=TRUE ..
```

## Code Structure

### boot_engine.h - Public Interface

```c
// Enums
typedef enum { BOOT_OPTION_NONE, BOOT_OPTION_LINUX, ... } BootOption;
typedef enum { BOOT_STAGE_OFF, BOOT_STAGE_BIOS, ... } BootStage;

// Data structure
typedef struct {
    BootStage current_stage;
    BootOption selected_option;
    unsigned int program_counter;
    unsigned int memory_usage;
} MachineState;

// Public functions
void init_machine_state(MachineState* state);
void select_boot_option(MachineState* state, BootOption option);
void advance_boot_stage(MachineState* state);
const char* get_stage_name(BootStage stage);
const char* get_option_name(BootOption option);
```

### boot_engine.c - Implementation

#### State Transition Logic

```c
void advance_boot_stage(MachineState* state) {
    // Increment stage
    if (state->current_stage < BOOT_STAGE_COMPLETE) {
        state->current_stage++;
    }
    
    // Update state based on new stage AND selected OS
    switch (state->current_stage) {
        case BOOT_STAGE_KERNEL:
            if (state->selected_option == BOOT_OPTION_WINDOWS) {
                // Windows-specific values
                state->program_counter = 0x400000;
                state->memory_usage = 1024 * 6;
            } else if (state->selected_option == BOOT_OPTION_UEFI) {
                // UEFI-specific values
                state->program_counter = 0x5000000;
                state->memory_usage = 1024 * 4;
            } else {
                // Linux default
                state->program_counter = 0xC0000000;
                state->memory_usage = 1024 * 8;
            }
            break;
        // ... other stages
    }
}
```

#### Key Implementation Details

- **Null pointer checks**: All functions validate input
- **Conditional branching**: Boot path depends on `selected_option`
- **Linear progression**: Stages increase sequentially
- **Console output**: Printf for debugging/logging

### main.cpp - GUI Implementation

#### Class Hierarchy

```cpp
Gtk::ApplicationWindow
└── BootloaderSimWindow
    ├── m_boot_screen (BootScreen)
    ├── m_button_box (Gtk::Box)
    ├── m_menu_box (Gtk::Box)
    └── m_main_box (Gtk::Box)

Gtk::Box
└── BootScreen
    ├── m_text_view (Gtk::TextView)
    └── m_text_buffer (Gtk::TextBuffer)
```

#### Event System

```cpp
// Signal connections
m_step_button.signal_clicked().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_step_button_clicked)
);

// Timer for auto-boot
m_auto_boot_conn = Glib::signal_timeout().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_auto_boot_step),
    1000  // milliseconds
);
```

## Adding Features

### Add New Boot Stage

1. **Update header** (`boot_engine.h`):
```c
typedef enum {
    BOOT_STAGE_OFF,
    BOOT_STAGE_BIOS,
    BOOT_STAGE_NEW_STAGE,  // ← Add here
    BOOT_STAGE_COMPLETE
} BootStage;
```

2. **Update engine** (`boot_engine.c`):
```c
const char* get_stage_name(BootStage stage) {
    switch (stage) {
        case BOOT_STAGE_NEW_STAGE:
            return "New Stage Description";
        // ...
    }
}

void advance_boot_stage(MachineState* state) {
    // ...
    case BOOT_STAGE_NEW_STAGE:
        state->program_counter = 0x12345;
        state->memory_usage = 50;
        break;
    // ...
}
```

3. **Update GUI** (`main.cpp`):
```cpp
void BootloaderSimWindow::display_boot_screen() {
    // ... existing code ...
    else if (m_state.current_stage == BOOT_STAGE_NEW_STAGE) {
        m_boot_screen.append_line("[*] New stage message");
        m_boot_screen.append_line("[*] More details...");
    }
    // ...
}
```

### Add New Operating System

1. **Update header** (`boot_engine.h`):
```c
typedef enum {
    BOOT_OPTION_LINUX,
    BOOT_OPTION_WINDOWS,
    BOOT_OPTION_MACOS,  // ← Add here
    BOOT_OPTION_UEFI
} BootOption;
```

2. **Update engine** (`boot_engine.c`):
```c
void advance_boot_stage(MachineState* state) {
    switch (state->current_stage) {
        case BOOT_STAGE_KERNEL:
            if (state->selected_option == BOOT_OPTION_MACOS) {
                state->program_counter = 0x200000;
                state->memory_usage = 1024 * 7;
            }
            // ... handle other options
            break;
    }
}

const char* get_option_name(BootOption option) {
    switch (option) {
        case BOOT_OPTION_MACOS: return "macOS";
        // ...
    }
}
```

3. **Update GUI** (`main.cpp`):
```cpp
// In class header:
Gtk::Button m_macos_button;

// In constructor:
m_macos_button("4. macOS")
m_menu_box.append(m_macos_button);
m_macos_button.signal_clicked().connect(
    sigc::mem_fun(*this, &BootloaderSimWindow::on_macos_clicked)
);

// Event handler:
void BootloaderSimWindow::on_macos_clicked() {
    select_boot_option(&m_state, BOOT_OPTION_MACOS);
    display_boot_screen();
}

// Display logic:
else if (m_state.current_stage == BOOT_STAGE_LOADER) {
    if (m_state.selected_option == BOOT_OPTION_MACOS) {
        m_boot_screen.append_line("[*] Loading Darwin Boot Manager...");
        // ... macOS-specific messages
    }
}
```

### Modify Boot Messages

Messages are in `main.cpp` in the `display_boot_screen()` function:

```cpp
void BootloaderSimWindow::display_boot_screen() {
    // ...
    else if (m_state.current_stage == BOOT_STAGE_BIOS) {
        // Edit these lines:
        m_boot_screen.append_line("[*] Initializing BIOS/UEFI...");
        m_boot_screen.append_line("[*] Running Power-On Self Test (POST)");
        // ... etc
    }
}
```

### Change Visual Styling

Terminal colors in `BootScreen` constructor:

```cpp
BootScreen() : Gtk::Box(Gtk::Orientation::VERTICAL, 0) {
    // CSS styling
    auto css = Gtk::CssProvider::create();
    css->load_from_data(
        "window { background-color: #000000; }"
        ".boot-screen { background-color: #000000; color: #00FF00; }"
        // Edit colors here:
        // - #000000 = Black background
        // - #00FF00 = Green text
        // - Change to: #FFFFFF (white), #FF0000 (red), etc.
    );
}
```

## Debugging

### Print Debug Info

```c
// In boot_engine.c
void advance_boot_stage(MachineState* state) {
    printf("DEBUG: Transitioning to stage %d\n", state->current_stage);
    printf("DEBUG: Selected option: %d\n", state->selected_option);
    // ... existing code
}
```

### View Full Boot Log

Add to boot_engine.c:

```c
FILE* log_file = fopen("boot.log", "a");
if (log_file) {
    fprintf(log_file, "Stage %d | PC: 0x%X | Mem: %u KB\n",
            state->current_stage, 
            state->program_counter, 
            state->memory_usage);
    fclose(log_file);
}
```

### GTKmm Debugging

```cpp
// In main.cpp
void BootloaderSimWindow::on_step_button_clicked() {
    std::cout << "Step clicked" << std::endl;
    std::cout << "Current stage: " << m_state.current_stage << std::endl;
    std::cout << "Memory: " << m_state.memory_usage << std::endl;
    // ... rest of code
}
```

### Compile with Debug Symbols

```bash
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
gdb ./BootloaderSim
```

## Testing

### Unit Tests (C Functions)

Create `test_boot_engine.c`:

```c
#include "boot_engine.h"
#include <assert.h>

void test_init() {
    MachineState state;
    init_machine_state(&state);
    
    assert(state.current_stage == BOOT_STAGE_OFF);
    assert(state.selected_option == BOOT_OPTION_NONE);
    assert(state.program_counter == 0x0000);
    assert(state.memory_usage == 0);
    
    printf("✓ test_init passed\n");
}

void test_boot_progression() {
    MachineState state;
    init_machine_state(&state);
    
    select_boot_option(&state, BOOT_OPTION_LINUX);
    
    for (int i = 0; i < 7; i++) {
        advance_boot_stage(&state);
    }
    
    assert(state.current_stage == BOOT_STAGE_COMPLETE);
    assert(state.memory_usage > 0);
    
    printf("✓ test_boot_progression passed\n");
}

int main() {
    test_init();
    test_boot_progression();
    printf("\nAll tests passed!\n");
    return 0;
}
```

Compile and run:
```bash
gcc -o test_boot_engine test_boot_engine.c boot_engine.c
./test_boot_engine
```

### Integration Tests (GUI + Engine)

Manual testing checklist:
- [ ] Step button works at each stage
- [ ] Reset returns to OFF
- [ ] Auto boot completes
- [ ] Menu buttons activate at correct stage
- [ ] Each OS boots successfully
- [ ] Memory values are realistic
- [ ] Program counter changes per stage

## Performance Optimization

### Memory Usage
- Current: ~10-15 MB (with GTKmm overhead)
- Optimization: Reduce GTKmm complexity if needed

### CPU Usage
- Event-driven, minimal when idle
- Auto-boot uses timer (not busy-loop)
- Display updates only on state change

### Bottlenecks
1. GTKmm text rendering (acceptable)
2. Font rendering (minimal impact)
3. Window compositing (hardware accelerated)

## Common Pitfalls

### Null Pointer Dereference
```c
// BAD: No null check
void advance_boot_stage(MachineState* state) {
    state->current_stage++;  // Crashes if state is NULL
}

// GOOD: Check pointer
void advance_boot_stage(MachineState* state) {
    if (!state) return;
    state->current_stage++;
}
```

### Memory Leak in GUI
```cpp
// BAD: Allocates but doesn't manage
void setup() {
    auto ptr = new Gtk::Label("text");
    container->append(*ptr);
    // Memory leak!
}

// GOOD: Use make_managed
void setup() {
    auto ptr = Gtk::make_managed<Gtk::Label>("text");
    container->append(*ptr);  // Managed by GTKmm
}
```

### Signal Connection After Delete
```cpp
// BAD: Signal can fire after object deleted
m_button.signal_clicked().connect([this] {
    on_click();  // 'this' might be invalid
});

// GOOD: Use sigc::mem_fun
m_button.signal_clicked().connect(
    sigc::mem_fun(*this, &Window::on_click)
);  // GTK+ handles lifecycle
```

## Release Checklist

Before releasing new version:
- [ ] All three OS boot successfully
- [ ] No memory leaks (valgrind)
- [ ] Compile warnings fixed
- [ ] Code commented appropriately
- [ ] README updated
- [ ] Version number bumped
- [ ] Test on clean machine

## Resources

### GTKmm
- [Official Documentation](https://gtkmm.org/en/documentation.html)
- [Reference Manual](https://developer.gnome.org/gtkmm/)
- [Tutorials](https://developer.gnome.org/gtkmm/stable/index.html.en)

### VTK (When Implementing)
- [VTK Official](https://vtk.org/)
- [GTK/VTK Integration](https://www.paraview.org/)

### Boot Sequences
- [Linux Boot](https://en.wikipedia.org/wiki/Linux_startup_process)
- [Windows Boot](https://docs.microsoft.com/en-us/windows/security/information-protection/secure-boot/secure-boot-overview)
- [UEFI](https://uefi.org/specifications)

## Future Enhancements

- [ ] Real VTK 3D visualization
- [ ] Boot failure scenarios
- [ ] Performance profiling display
- [ ] Boot configuration options
- [ ] Network boot (PXE) simulation
- [ ] Save/load boot state
- [ ] Export boot log
- [ ] Real hardware interfacing

---

**Version**: 1.0.0  
**Last Updated**: December 2025

For questions or contributions, refer to README.md
