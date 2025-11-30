#include <gtkmm.h>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <chrono>

#include "boot_engine.h"
#include "VtkDisplay.h"

class vtkRenderer {};
class vtkRenderWindow {};

class BootScreen : public Gtk::Box {
public:
    BootScreen() : Gtk::Box(Gtk::Orientation::VERTICAL, 0) {
        set_hexpand(true);
        set_vexpand(true);
        
        auto css = Gtk::CssProvider::create();
        css->load_from_data(
            "window { background-color: #000000; }"
            ".boot-screen { background-color: #000000; color: #00FF00; font-family: 'Courier New', monospace; font-size: 12px; }"
            ".boot-text { color: #00FF00; font-family: 'Courier New', monospace; }"
            ".boot-menu { color: #FFFF00; background-color: #000033; padding: 10px; }"
            ".boot-selected { background-color: #00FF00; color: #000000; }"
        );
        Gtk::StyleContext::add_provider_for_display(Gdk::Display::get_default(), css, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        
        m_text_view = Gtk::make_managed<Gtk::TextView>();
        m_text_view->set_editable(false);
        m_text_view->add_css_class("boot-screen");
        m_text_view->set_monospace(true);
        m_text_buffer = m_text_view->get_buffer();
        
        auto scrolled = Gtk::make_managed<Gtk::ScrolledWindow>();
        scrolled->set_child(*m_text_view);
        scrolled->set_hexpand(true);
        scrolled->set_vexpand(true);
        append(*scrolled);
        
        clear_screen();
    }
    
    void clear_screen() {
        m_text_buffer->set_text("");
    }
    
    void append_line(const std::string& text) {
        auto end_iter = m_text_buffer->end();
        m_text_buffer->insert(end_iter, text + "\n");
        scroll_to_end();
    }
    
    void scroll_to_end() {
        auto mark = m_text_buffer->create_mark(m_text_buffer->end(), false);
        m_text_view->scroll_to(mark, 0.0);
    }
    
    std::string get_text() {
        return m_text_buffer->get_text();
    }

private:
    Gtk::TextView* m_text_view;
    Glib::RefPtr<Gtk::TextBuffer> m_text_buffer;
};

VtkDisplay::VtkDisplay()
    : Gtk::Box(Gtk::Orientation::VERTICAL, 5)
{
    set_hexpand(true);
    set_vexpand(true);
    
    Gtk::Label* placeholder = Gtk::make_managed<Gtk::Label>("VTK/OpenGL 3D Visualization Placeholder\n(Showing memory map, register changes, or boot flow)");
    placeholder->set_margin(20);
    placeholder->add_css_class("title-3");
    append(*placeholder);
    
    m_renderer = nullptr;
    m_renderWindow = nullptr;
}

VtkDisplay::~VtkDisplay() {
}

void VtkDisplay::update_visualization(const MachineState& state) {
    m_state = state;
    
    Gtk::Label* placeholder = dynamic_cast<Gtk::Label*>(get_first_child());
    if (placeholder) {
        std::stringstream ss;
        ss << "VTK/OpenGL 3D Visualization Placeholder\n";
        ss << "Current Stage: " << get_stage_name(state.current_stage) << "\n";
        ss << "Simulating PC change: 0x" << std::hex << std::uppercase << state.program_counter << "\n";
        ss << "Simulating Memory usage: " << std::dec << state.memory_usage << " KB";
        placeholder->set_text(ss.str());
    }
}

void VtkDisplay::setup_vtk_pipeline() {}
void VtkDisplay::refresh_vtk_window() {}


class BootloaderSimWindow : public Gtk::ApplicationWindow
{
public:
    BootloaderSimWindow();
    virtual ~BootloaderSimWindow() {}

protected:
    void on_step_button_clicked();
    void on_reset_button_clicked();
    void on_auto_boot_clicked();
    void on_linux_clicked();
    void on_windows_clicked();
    void on_uefi_clicked();
    bool on_auto_boot_step();
    void display_boot_screen();
    std::string format_hex(unsigned int value);
    
    Gtk::Box m_main_box;
    Gtk::Box m_button_box;
    Gtk::Box m_menu_box;
    Gtk::Button m_step_button;
    Gtk::Button m_reset_button;
    Gtk::Button m_auto_button;
    Gtk::Button m_linux_button;
    Gtk::Button m_windows_button;
    Gtk::Button m_uefi_button;
    BootScreen m_boot_screen;

    MachineState m_state;
    bool m_auto_boot_running;
    sigc::connection m_auto_boot_conn;
};

BootloaderSimWindow::BootloaderSimWindow()
    : Gtk::ApplicationWindow(),
      m_main_box(Gtk::Orientation::VERTICAL, 10),
      m_button_box(Gtk::Orientation::HORIZONTAL, 10),
      m_menu_box(Gtk::Orientation::HORIZONTAL, 5),
      m_step_button("Step"),
      m_reset_button("Reset"),
      m_auto_button("Auto Boot"),
      m_linux_button("1. Linux"),
      m_windows_button("2. Windows"),
      m_uefi_button("3. UEFI Shell"),
      m_auto_boot_running(false)
{
    set_title("Bootloader Simulation - Real-time Boot Sequence");
    set_default_size(1000, 700);
    set_resizable(true);
    
    init_machine_state(&m_state);

    m_button_box.set_margin(10);
    m_button_box.set_halign(Gtk::Align::CENTER);
    m_button_box.append(m_step_button);
    m_button_box.append(m_reset_button);
    m_button_box.append(m_auto_button);

    m_menu_box.set_margin(10);
    m_menu_box.set_halign(Gtk::Align::CENTER);
    m_linux_button.set_sensitive(false);
    m_windows_button.set_sensitive(false);
    m_uefi_button.set_sensitive(false);
    m_menu_box.append(m_linux_button);
    m_menu_box.append(m_windows_button);
    m_menu_box.append(m_uefi_button);

    m_main_box.append(m_button_box);
    m_main_box.append(m_menu_box);
    m_main_box.append(*Gtk::make_managed<Gtk::Separator>());
    m_main_box.append(m_boot_screen);
    
    set_child(m_main_box);

    m_step_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_step_button_clicked));
    m_reset_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_reset_button_clicked));
    m_auto_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_auto_boot_clicked));
    m_linux_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_linux_clicked));
    m_windows_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_windows_clicked));
    m_uefi_button.signal_clicked().connect(sigc::mem_fun(*this, &BootloaderSimWindow::on_uefi_clicked));
    
    display_boot_screen();
}

void BootloaderSimWindow::display_boot_screen() {
    m_boot_screen.clear_screen();
    
    m_boot_screen.append_line("");
    m_boot_screen.append_line("================================================================================");
    m_boot_screen.append_line("                     BOOTLOADER SIMULATION - SYSTEM BOOT");
    m_boot_screen.append_line("================================================================================");
    m_boot_screen.append_line("");
    m_boot_screen.append_line("Boot Stage: " + std::string(get_stage_name(m_state.current_stage)));
    m_boot_screen.append_line("Selected OS: " + std::string(get_option_name(m_state.selected_option)));
    m_boot_screen.append_line("");
    
    if (m_state.current_stage == BOOT_STAGE_OFF) {
        m_boot_screen.append_line("[*] System powered OFF");
        m_boot_screen.append_line("[*] Press 'Step' or 'Auto Boot' to begin boot sequence");
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
    else if (m_state.current_stage == BOOT_STAGE_BIOS) {
        m_boot_screen.append_line("[*] Initializing BIOS/UEFI...");
        m_boot_screen.append_line("[*] Running Power-On Self Test (POST)");
        m_boot_screen.append_line("[*] Detecting hardware...");
        m_boot_screen.append_line("    - CPU: Detected");
        m_boot_screen.append_line("    - RAM: 8192 MB");
        m_boot_screen.append_line("    - Storage: 256 GB SSD");
        m_boot_screen.append_line("[*] Program Counter: 0x" + format_hex(m_state.program_counter));
        m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
    else if (m_state.current_stage == BOOT_STAGE_MBR) {
        m_boot_screen.append_line("[✓] BIOS initialized successfully");
        m_boot_screen.append_line("[*] Loading Master Boot Record (MBR)...");
        m_boot_screen.append_line("[*] Reading boot sector from disk...");
        m_boot_screen.append_line("[*] Boot device: /dev/sda (Primary HDD)");
        m_boot_screen.append_line("[*] MBR loaded at address: 0x" + format_hex(m_state.program_counter));
        m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
    else if (m_state.current_stage == BOOT_STAGE_MENU) {
        m_boot_screen.append_line("[✓] MBR loaded successfully");
        m_boot_screen.append_line("[*] Please select a boot option:");
        m_boot_screen.append_line("");
        m_boot_screen.append_line("  1. Linux (Default)         - Linux kernel and OS");
        m_boot_screen.append_line("  2. Windows                 - Windows NT bootloader");
        m_boot_screen.append_line("  3. UEFI Shell              - UEFI firmware shell");
        m_boot_screen.append_line("");
        m_boot_screen.append_line("[*] Program Counter: 0x" + format_hex(m_state.program_counter));
        m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
        m_linux_button.set_sensitive(true);
        m_windows_button.set_sensitive(true);
        m_uefi_button.set_sensitive(true);
    }
    else if (m_state.current_stage == BOOT_STAGE_LOADER) {
        m_boot_screen.append_line("[✓] Boot option selected: " + std::string(get_option_name(m_state.selected_option)));
        if (m_state.selected_option == BOOT_OPTION_WINDOWS) {
            m_boot_screen.append_line("[*] Loading Windows NT Bootloader...");
            m_boot_screen.append_line("[*] Initializing Boot Configuration Database (BCD)...");
            m_boot_screen.append_line("[*] Loading bootmgr...");
        } else if (m_state.selected_option == BOOT_OPTION_UEFI) {
            m_boot_screen.append_line("[*] Entering UEFI Shell mode...");
            m_boot_screen.append_line("[*] Initializing UEFI environment...");
            m_boot_screen.append_line("[*] Loading UEFI shell extensions...");
        } else {
            m_boot_screen.append_line("[*] Loading Secondary Bootloader (GRUB Stage 2)...");
            m_boot_screen.append_line("[*] Decompressing bootloader...");
            m_boot_screen.append_line("[*] Verifying bootloader integrity...");
        }
        m_boot_screen.append_line("[*] Bootloader loaded at: 0x" + format_hex(m_state.program_counter));
        m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
    else if (m_state.current_stage == BOOT_STAGE_KERNEL) {
        m_boot_screen.append_line("[✓] Bootloader loaded successfully");
        if (m_state.selected_option == BOOT_OPTION_WINDOWS) {
            m_boot_screen.append_line("[*] Loading Windows Kernel (ntoskrnl.exe)...");
            m_boot_screen.append_line("[*] Loading HAL (Hardware Abstraction Layer)...");
            m_boot_screen.append_line("[*] Initializing Device Drivers...");
        } else if (m_state.selected_option == BOOT_OPTION_UEFI) {
            m_boot_screen.append_line("[*] UEFI Shell initialized");
            m_boot_screen.append_line("[*] Loading UEFI applications...");
        } else {
            m_boot_screen.append_line("[*] Loading Linux Kernel (bzImage)...");
            m_boot_screen.append_line("[*] Decompressing kernel image...");
            m_boot_screen.append_line("[*] Setting up memory map...");
        }
        m_boot_screen.append_line("[*] Kernel/System loaded at: 0x" + format_hex(m_state.program_counter));
        m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
    else if (m_state.current_stage == BOOT_STAGE_COMPLETE) {
        m_boot_screen.append_line("[✓] Kernel loaded successfully");
        if (m_state.selected_option == BOOT_OPTION_WINDOWS) {
            m_boot_screen.append_line("[✓] Windows Registry loaded");
            m_boot_screen.append_line("[*] Starting Windows services...");
            m_boot_screen.append_line("[*] Initializing Display Driver...");
            m_boot_screen.append_line("[*] Starting Explorer.exe...");
            m_boot_screen.append_line("[*] Loading user profile...");
            m_boot_screen.append_line("");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("                        WINDOWS READY");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("C:\\Users\\Administrator> ");
        } else if (m_state.selected_option == BOOT_OPTION_UEFI) {
            m_boot_screen.append_line("[✓] UEFI Shell Ready");
            m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
            m_boot_screen.append_line("");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("                        UEFI SHELL v2.2");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("Shell> ");
        } else {
            m_boot_screen.append_line("[✓] Root filesystem mounted");
            m_boot_screen.append_line("[*] Starting system services...");
            m_boot_screen.append_line("[*] Starting network services...");
            m_boot_screen.append_line("[*] Starting X11 server...");
            m_boot_screen.append_line("[*] Loading desktop environment...");
            m_boot_screen.append_line("[*] Memory Used: " + std::to_string(m_state.memory_usage) + " KB");
            m_boot_screen.append_line("");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("                        LOGIN SUCCESSFUL");
            m_boot_screen.append_line("================================================================================");
            m_boot_screen.append_line("username@localhost:~$ ");
        }
        m_linux_button.set_sensitive(false);
        m_windows_button.set_sensitive(false);
        m_uefi_button.set_sensitive(false);
    }
}

std::string BootloaderSimWindow::format_hex(unsigned int value) {
    std::stringstream ss;
    ss << std::hex << std::uppercase << value;
    return ss.str();
}

void BootloaderSimWindow::on_step_button_clicked()
{
    if (m_state.current_stage == BOOT_STAGE_COMPLETE) {
        m_boot_screen.append_line("(Boot sequence complete. Press 'Reset' to restart)");
        return;
    }
    
    advance_boot_stage(&m_state);
    display_boot_screen();
    
    if (m_state.current_stage == BOOT_STAGE_COMPLETE) {
        m_step_button.set_sensitive(false);
    }
}

void BootloaderSimWindow::on_reset_button_clicked()
{
    if (m_auto_boot_running) {
        m_auto_boot_conn.disconnect();
        m_auto_boot_running = false;
        m_auto_button.set_label("Auto Boot");
    }
    
    init_machine_state(&m_state);
    m_step_button.set_sensitive(true);
    display_boot_screen();
}

bool BootloaderSimWindow::on_auto_boot_step() {
    if (m_state.current_stage >= BOOT_STAGE_COMPLETE) {
        m_auto_boot_running = false;
        m_auto_button.set_label("Auto Boot");
        m_step_button.set_sensitive(true);
        m_reset_button.set_sensitive(true);
        return false;
    }
    
    advance_boot_stage(&m_state);
    display_boot_screen();
    return true;
}

void BootloaderSimWindow::on_auto_boot_clicked()
{
    if (m_auto_boot_running) {
        m_auto_boot_conn.disconnect();
        m_auto_boot_running = false;
        m_auto_button.set_label("Auto Boot");
        m_step_button.set_sensitive(true);
        m_reset_button.set_sensitive(true);
    } else {
        if (m_state.current_stage == BOOT_STAGE_COMPLETE) {
            init_machine_state(&m_state);
            display_boot_screen();
        }
        
        if (m_state.current_stage == BOOT_STAGE_MENU && m_state.selected_option == BOOT_OPTION_NONE) {
            select_boot_option(&m_state, BOOT_OPTION_LINUX);
        }
        
        m_auto_boot_running = true;
        m_auto_button.set_label("Stop Auto Boot");
        m_step_button.set_sensitive(false);
        m_reset_button.set_sensitive(false);
        
        m_auto_boot_conn = Glib::signal_timeout().connect(
            sigc::mem_fun(*this, &BootloaderSimWindow::on_auto_boot_step),
            1000
        );
    }
}

void BootloaderSimWindow::on_linux_clicked() {
    select_boot_option(&m_state, BOOT_OPTION_LINUX);
    display_boot_screen();
}

void BootloaderSimWindow::on_windows_clicked() {
    select_boot_option(&m_state, BOOT_OPTION_WINDOWS);
    display_boot_screen();
}

void BootloaderSimWindow::on_uefi_clicked() {
    select_boot_option(&m_state, BOOT_OPTION_UEFI);
    display_boot_screen();
}

int main(int argc, char* argv[])
{
    auto app = Gtk::Application::create("org.bootloader.simulator");
    
    app->signal_activate().connect([&] {
        auto window = Gtk::make_managed<BootloaderSimWindow>();
        app->add_window(*window);
        window->present();
    });
    
    return app->run(argc, argv);
}