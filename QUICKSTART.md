# Getting Started - Quick Start Guide

## Installation (5 minutes)

### 1. Install Dependencies

```bash
# Debian/Ubuntu
sudo apt-get update
sudo apt-get install -y libgtkmm-4.0-dev libvtk9-dev cmake build-essential
```

### 2. Clone/Navigate to Project
```bash
cd ~/Documents/Programming/CandCPP/BootloaderSimulation
```

### 3. Build
```bash
mkdir -p build
cd build
cmake ..
make
```

### 4. Run
```bash
./BootloaderSim
```

## First Run - What to Expect

When you launch the application:

1. **Window opens** showing a green-on-black terminal screen
2. **Message appears**: "System powered OFF"
3. **Three buttons visible**: Step, Reset, Auto Boot
4. **Three OS buttons**: Disabled (grayed out) - will activate at boot menu

## Basic Tutorial (2 minutes)

### Scenario 1: Manual Linux Boot

1. Click **"Step"** button (5 times)
   - Watch each boot stage appear
   - Notice program counter changing
   - See memory increasing

2. At **boot menu**, click **"1. Linux"** button

3. Click **"Step"** twice more to complete boot

4. See Linux login prompt: `username@localhost:~$`

### Scenario 2: Auto Windows Boot

1. Click **"Auto Boot"** button
   - Boot automatically progresses
   - One stage per second
   - Watch the sequence unfold

2. At boot menu, **Windows is automatically selected**

3. Watch complete Windows boot sequence automatically

4. See Windows prompt: `C:\Users\Administrator>`

### Scenario 3: UEFI Shell

1. Click **"Step"** to reach boot menu (5 clicks)

2. Click **"3. UEFI Shell"** button

3. Click **"Step"** twice

4. See UEFI prompt: `Shell>`

## UI Overview

```
┌─────────────────────────────────────────────┐
│ BootloaderSimulation - Real Boot Sequence   │
├─────────────────────────────────────────────┤
│  [Step] [Reset] [Auto Boot]                 │
│  [1. Linux] [2. Windows] [3. UEFI Shell]    │
├─────────────────────────────────────────────┤
│                                             │
│  ════════════════════════════════════════   │
│  BOOTLOADER SIMULATION - SYSTEM BOOT        │
│  ════════════════════════════════════════   │
│                                             │
│  Boot Stage: BIOS/UEFI Initialization       │
│  Selected OS: None                          │
│                                             │
│  [*] Initializing BIOS/UEFI...              │
│  [*] Running Power-On Self Test (POST)      │
│  [*] Detecting hardware...                  │
│      - CPU: Detected                        │
│      - RAM: 8192 MB                         │
│      - Storage: 256 GB SSD                  │
│  [*] Program Counter: 0xFFFF                │
│  [*] Memory Used: 10 KB                     │
│                                             │
│  (scroll down for more)                     │
│                                             │
└─────────────────────────────────────────────┘
```

## What Each Button Does

### Control Buttons (Always Active)

| Button | Action | Effect |
|--------|--------|--------|
| **Step** | Advance one boot stage | Moves to next stage, updates display |
| **Reset** | Restart simulation | Returns to OFF state, clears display |
| **Auto Boot** | Auto-advance boot | Progresses 1 stage/second, auto-selects Linux if at menu |

### OS Selection Buttons (Active Only at Boot Menu)

| Button | Action | Boot Path |
|--------|--------|-----------|
| **1. Linux** | Select Linux | GRUB → Linux Kernel → Shell |
| **2. Windows** | Select Windows | ntoskrnl → Windows Services → Explorer |
| **3. UEFI Shell** | Select UEFI | UEFI Environment → Shell |

## Boot Stages Explained

### Stage 1: OFF/IDLE
- System is powered down
- No activity
- **Next**: BIOS (on Step)

### Stage 2: BIOS/UEFI
- Hardware self-test (POST)
- CPU, RAM, Storage detected
- **Memory**: Increases from 0 to 10 KB
- **PC**: 0xFFFF (BIOS ROM address)

### Stage 3: MBR/GPT
- Master Boot Record loaded
- Boot sector read from disk
- **Memory**: 10 to 20 KB
- **PC**: 0x7C00 (MBR standard address)

### Stage 4: Boot Menu ⭐ Menu Selection Point
- Choose your OS here
- Click one of three buttons
- Menu remains until you select
- **Memory**: 20 to 30 KB

### Stage 5: Bootloader
- **Linux**: GRUB Stage 2 bootloader
- **Windows**: ntoskrnl + HAL setup
- **UEFI**: UEFI Shell initialization
- **Memory**: 30 KB to 100-150 KB depending on OS

### Stage 6: Kernel
- OS-specific kernel loading
- **Linux**: 8 MB, address 0xC0000000
- **Windows**: 6 MB, address 0x400000
- **UEFI**: 4 MB, address 0x5000000

### Stage 7: Complete ✓ Ready for Use
- System fully booted
- Shows OS-specific prompt
- **Linux**: `username@localhost:~$`
- **Windows**: `C:\Users\Administrator>`
- **UEFI**: `Shell>`

## Common Workflows

### Learn the Linux Boot Process
```
1. Click Step 5 times (reach boot menu)
2. Click "1. Linux"
3. Click Step 2 times
4. Observe each stage's messages
5. Click Reset to start over
```

### Compare All Three OS Boots
```
1. Click Auto Boot (boots with Linux)
2. Wait for completion (~7 seconds)
3. Click Reset
4. Click Step 5 times (to menu)
5. Click "2. Windows"
6. Click Auto Boot (watch Windows boot)
7. Compare memory and messages
```

### Examine Program Counter Changes
```
1. Observe PC values at each stage:
   - BIOS: 0xFFFF
   - MBR: 0x7C00
   - Linux Bootloader: 0x10000
   - Linux Kernel: 0xC0000000
   - Windows Bootloader: 0x200000
   - Windows Kernel: 0x400000
```

### Monitor Memory Growth
```
Stage         | Linux | Windows | UEFI
─────────────────────────────────────
OFF           | 0 KB  | 0 KB    | 0 KB
BIOS          | 10 KB | 10 KB   | 10 KB
MBR           | 20 KB | 20 KB   | 20 KB
Boot Menu     | 30 KB | 30 KB   | 30 KB
Bootloader    | 100KB | 150KB   | 120KB
Kernel        | 8 MB  | 6 MB    | 4 MB
Complete      | 16 MB | 20 MB   | 2 MB
```

## Tips & Tricks

### Speed Control
- **Fast**: Click "Step" rapidly
- **Medium**: Click "Auto Boot" (1 sec per stage)
- **Slow**: Take time between clicks

### Focus on Specific Stages
1. Click Step to reach the stage you want
2. Observe messages carefully
3. Note program counter and memory
4. Reset and repeat

### Compare Boot Sequences
1. Boot one OS completely
2. Reset
3. Boot different OS
4. Compare messages and values

### Understand Addressing
- Different OSes use different memory addresses
- Watch how bootloader addresses differ
- See how kernel addresses vary by OS

## Keyboard Shortcuts
- Currently: None (use mouse/touchpad)
- Future: Could add numeric keys (1-3 for menu)

## Troubleshooting

### Application Won't Start
**Problem**: Nothing happens when clicking launcher

**Solution**:
```bash
cd build
./BootloaderSim
```

Check for error messages in terminal

### Buttons Don't Respond
**Problem**: Click but nothing happens

**Solution**:
- Try clicking in center of button
- Ensure window is focused
- Try different button

### Display Issues
**Problem**: Text hard to read or garbled

**Solution**:
- Adjust window size
- Check if terminal font is monospace
- Try resizing window

### Colors Wrong
**Problem**: Not green-on-black

**Solution**:
- Check GTK theme settings
- Verify CSS loaded correctly
- Restart application

## Next Steps

After mastering the basics:

1. **Read ARCHITECTURE.md** for technical details
2. **Explore boot_engine.c** to understand state machine
3. **Modify display messages** for customization
4. **Add new boot stages** to experiment
5. **Try adding a new OS** boot path

## Questions?

Refer to:
- **README.md** - Full documentation
- **ARCHITECTURE.md** - Technical deep dive
- **boot_engine.h** - Boot engine interface
- **boot_engine.c** - State machine implementation

---

**Happy Booting!** 🚀

**Version**: 1.0.0  
**Last Updated**: December 2025
