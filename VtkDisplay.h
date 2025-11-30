#ifndef VTK_DISPLAY_H
#define VTK_DISPLAY_H

#include <gtkmm.h>
#include "boot_engine.h"

class vtkRenderer;
class vtkRenderWindow;

class VtkDisplay : public Gtk::Box
{
public:
    VtkDisplay();
    virtual ~VtkDisplay();

    void update_visualization(const MachineState& state);

protected:
    vtkRenderer* m_renderer;
    vtkRenderWindow* m_renderWindow;
    
    void setup_vtk_pipeline();
    void refresh_vtk_window();

private:
    MachineState m_state;
};

#endif