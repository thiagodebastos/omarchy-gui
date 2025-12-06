#ifndef CONFIG_WINDOW_H
#define CONFIG_WINDOW_H

#include "pages/MonitorsPage.h"

#include <glib.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/notebook.h>
#include <gtkmm/window.h>

class ConfigWindow : public Gtk::Window
{
public:
    ConfigWindow();
    ~ConfigWindow() override;

protected:
    // Signal handlers
    void on_button_quit();
    void on_notebook_switch_page(Gtk::Widget* page, guint page_num);


private:
    // Child widgets
    Gtk::Box      m_vBox;
    Gtk::Notebook m_notebook;
    // Placeholder labels for pages not yet implemented
    Gtk::Label m_labelAudio, m_labelWifi, m_labelBluetooth, m_labelPower,
        m_labelKeybinds, m_labelInput, m_labelDNS, m_labelSecurity, m_labelConfig;

    // Implemented pages
    MonitorsPage m_monitorsPage;


    Gtk::Box    m_buttonBox;
    Gtk::Button m_buttonQuit;
};

#endif // !CONFIG_WINDOW_H
