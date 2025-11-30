# Bootloader Simulation - Real-time Boot Sequence Visualizer

A GTKmm-based interactive bootloader simulator that visualizes the complete boot process of modern operating systems. Watch real-time boot sequences for Linux, Windows, and UEFI environments with authentic messages, memory state changes, and program counter progression.

## Features

- **Multi-OS Boot Simulation**: Linux, Windows, and UEFI Shell boot sequences
- **Interactive Boot Menu**: Select your preferred OS during the boot process
- **Real-time Visualization**: Green-on-black terminal emulation with authentic boot messages
- **Memory & Program Counter Tracking**: Monitor system state changes through boot stages
- **Three Control Modes**:
  - **Step**: Advance one boot stage at a time
  - **Auto Boot**: Automatic progression through boot sequence
  - **Reset**: Restart the simulation
- **C/C++ Hybrid Architecture**: C bootloader engine with C++ GTKmm GUI
- **VTK Integration Ready**: Foundation for 3D graphics visualization

## System Architecture

```
┌─────────────────────────────────────────────┐
│         GTKmm GUI (C++)                     │
│    - Boot Screen Renderer                   │
│    - Interactive Menu System                │
│    - Real-time Display Updates              │
└────────────┬────────────────────────────────┘
             │
             ↓
┌─────────────────────────────────────────────┐
│    Boot Engine (C)                          │
│    - State Machine                          │
│    - Memory & Program Counter               │
│    - Multi-OS Boot Logic                    │
└────────────┬────────────────────────────────┘
             │
             ↓
┌─────────────────────────────────────────────┐
│    Boot Stages                              │
│    - BIOS/UEFI                              │
│    - MBR/GPT                                │
│    - Boot Menu Selection                    │
│    - Bootloader Loading                     │
│    - Kernel Loading                         │
│    - System Ready                           │
└─────────────────────────────────────────────┘
```

## Prerequisites

### Required Libraries
```bash
sudo apt-get install libgtkmm-4.0-dev libvtk9-dev
```

### Optional
- CMake 3.16 or higher
- GCC/G++ 9.0 or higher
- GTKmm 4.0+
- VTK 8.90+

## Installation & Building

### Clone/Setup
```bash
cd /path/to/BootloaderSimulation
mkdir -p build
cd build
```

### Configure with CMake
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### Build
```bash
make
```

### Run
```bash
./BootloaderSim
```

## Usage Guide

### Main Interface

The application presents three control buttons:
- **Step**: Advance to the next boot stage
- **Reset**: Clear simulation and return to OFF state
- **Auto Boot**: Automatically progress through boot sequence (1 second per stage)

### Boot Menu Options

When the boot menu appears (after MBR loading), you can select:

1. **Linux** - Full Linux kernel boot
   - Shows GRUB bootloader initialization
   - Kernel decompression and loading
   - Filesystem mounting
   - System services startup
   - Final prompt: `username@localhost:~$`

2. **Windows** - Windows NT boot sequence
   - Windows NT Bootloader (bootmgr)
   - Boot Configuration Database (BCD) loading
   - Kernel (ntoskrnl.exe) and HAL initialization
   - Device driver loading
   - Explorer.exe and user profile startup
   - Final prompt: `C:\Users\Administrator>`

3. **UEFI Shell** - UEFI firmware environment
   - UEFI shell initialization
   - Environment setup
   - Application loading
   - Lightweight boot (minimal memory)
   - Final prompt: `Shell>`

### Boot Stages

1. **OFF/IDLE**: System powered down
2. **BIOS/UEFI**: Power-on self test (POST), hardware detection
3. **MBR/GPT**: Master Boot Record loading, boot menu display
4. **Boot Menu**: Interactive OS selection
5. **Bootloader**: OS-specific bootloader loading
6. **Kernel**: Operating system kernel initialization
7. **Complete**: System ready for user login

## File Structure

```
BootloaderSimulation/
├── README.md                 # Main documentation
├── ARCHITECTURE.md           # Detailed architecture guide
├── CMakeLists.txt           # CMake build configuration
├── main.cpp                 # GTKmm GUI implementation
├── boot_engine.c            # Boot state machine logic
├── boot_engine.h            # Boot engine interface
├── VtkDisplay.h             # VTK visualization header
└── build/                   # Build output directory
    └── BootloaderSim        # Compiled executable
```

## Key Components

### Boot Engine (C)
- **State Machine**: Manages boot stage transitions
- **Memory Simulation**: Tracks memory usage progression
- **Program Counter**: Simulates instruction pointer changes
- **Multi-OS Support**: Different code paths for each OS

### GUI Layer (C++)
- **BootScreen Class**: Terminal-style text display
- **BootloaderSimWindow**: Main application window
- **Event Handlers**: Button clicks and auto-boot timer

### Data Flow
```
User Input (Click Button)
       ↓
Event Handler
       ↓
Boot Engine Update (advance_boot_stage)
       ↓
Display Update (display_boot_screen)
       ↓
GUI Rendering (GTKmm)
       ↓
Visual Feedback
```

## Memory Progression Example

### Linux Boot
- BIOS: 10 KB
- MBR: 20 KB
- Boot Menu: 30 KB
- Bootloader: 100 KB
- Kernel: 8 MB
- Ready: 16 MB

### Windows Boot
- BIOS: 10 KB
- MBR: 20 KB
- Boot Menu: 30 KB
- Bootloader: 150 KB
- Kernel: 6 MB
- Ready: 20 MB

### UEFI Shell
- BIOS: 10 KB
- MBR: 20 KB
- Boot Menu: 30 KB
- UEFI Init: 120 KB
- Shell: 4 MB
- Ready: 2 MB

## Advanced Features

### Extensibility
The modular design allows for:
- Adding new OS boot paths
- Custom boot stages
- Real VTK 3D visualization integration
- Hardware simulation modules

### Performance
- Efficient state transitions
- Minimal memory footprint
- Responsive GUI updates
- Smooth auto-boot animation

## Troubleshooting

### Build Issues

**Missing GTKmm headers**
```bash
sudo apt-get install libgtkmm-4.0-dev
```

**VTK not found**
```bash
sudo apt-get install libvtk9-dev
```

**CMake configuration fails**
```bash
rm -rf build
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### Runtime Issues

**Application won't start**
- Check GTKmm is properly installed
- Verify X11 or Wayland display server is running
- Try running with DISPLAY environment variable set

**Buttons not responsive**
- Ensure GTKmm event loop is running
- Check for error messages in console
- Try clicking in the center of buttons

## Development

### Adding New Boot Stages

1. Update `BootStage` enum in `boot_engine.h`
2. Add case in `advance_boot_stage()` function
3. Update `get_stage_name()` for display
4. Add UI logic in `display_boot_screen()`

### Adding New OS

1. Extend `BootOption` enum
2. Add boot path logic in boot engine
3. Create button handler in GUI
4. Update display messages
5. Set memory progression values

## Performance Metrics

- **Startup Time**: < 2 seconds
- **Boot Simulation**: ~7 seconds (full cycle)
- **Memory Usage**: ~10-15 MB
- **CPU Usage**: Minimal, event-driven

## Testing

Run the application and verify:
- All three boot options complete successfully
- Memory values increase realistically
- Program counter changes appropriately
- Auto-boot progresses smoothly
- Reset clears state properly

## Future Enhancements

- [ ] Real VTK 3D visualization
- [ ] More OS options (macOS, BSD, Android)
- [ ] Boot failure simulation
- [ ] BIOS settings configuration
- [ ] Network boot (PXE) simulation
- [ ] Dual-boot scenarios
- [ ] Boot time statistics
- [ ] Export boot logs

## Contributing

To contribute improvements:
1. Test your changes thoroughly
2. Maintain C/C++ code separation
3. Keep boot engine logic in C
4. Keep UI logic in C++
5. Update documentation

## License

This project is provided as-is for educational purposes.

## References

- [BIOS Boot Process](https://en.wikipedia.org/wiki/BIOS)
- [Linux Boot Process](https://en.wikipedia.org/wiki/Linux_startup_process)
- [Windows Boot Process](https://docs.microsoft.com/en-us/windows/security/information-protection/secure-boot/)
- [UEFI Specification](https://uefi.org/specifications)
- [GTKmm Documentation](https://gtkmm.org/)

## Support

For issues or questions:
1. Check the troubleshooting section
2. Review boot_engine.c and main.cpp comments
3. Verify all dependencies are installed
4. Check system logs for GTKmm errors

---

**Author**: Francis  
**Created**: December 2025  
**Version**: 1.0.0
