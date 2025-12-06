#include "ConfigWindow.h"
#include <glib.h>
#include <gtkmm/enums.h>
#include <gtkmm/label.h>
#include <gtkmm/widget.h>
#include <iostream>
#include <sigc++/functors/mem_fun.h>

ConfigWindow::ConfigWindow() :
m_vBox(Gtk::Orientation::VERTICAL),
m_labelAudio("Audio settings"),
m_labelBluetooth("Bluetooth settings"),
m_buttonQuit("Quit")
{
    set_title("Omarchy Settings");
    set_default_size(400, 400);
    m_vBox.set_margin(10);
    set_child(m_vBox);

    // Add the Notebook, with the button underneath it

    m_notebook.set_margin(10);
    m_notebook.set_expand();
    m_notebook.set_tab_pos(Gtk::PositionType::LEFT);
    m_vBox.append(m_notebook);
    m_vBox.append(m_buttonBox);

    m_buttonBox.set_halign(Gtk::Align::START);
    m_buttonBox.append(m_buttonQuit);

    m_buttonQuit.set_hexpand(true);
    m_buttonQuit.set_halign(Gtk::Align::START);

    m_buttonQuit.signal_clicked().connect(
        sigc::mem_fun(*this, &ConfigWindow::on_button_quit));

    // for (Gtk::Label& label : m_labels)
    // {
    // }

    // Add the Notebook pages
    m_notebook.append_page(m_labelAudio, "  Audio");
    m_notebook.append_page(m_labelWifi, "  WiFi");
    m_notebook.append_page(m_labelBluetooth, "󰂯  Bluetooth");
    m_notebook.append_page(m_labelPower, "  Power");
    m_notebook.append_page(m_monitorsPage, "󰍹  Monitors");
    m_notebook.append_page(m_labelKeybinds, "󰌌  Keybinds");
    m_notebook.append_page(m_labelInput, "󱡬  Input");
    m_notebook.append_page(m_labelDNS, "󰇖  DNS");
    m_notebook.append_page(m_labelSecurity, "󰒃  Security");
    m_notebook.append_page(m_labelConfig, "  Config");
};

ConfigWindow::~ConfigWindow() = default;

void ConfigWindow::on_button_quit()
{
    set_visible(false);
};

void ConfigWindow::on_notebook_switch_page(Gtk::Widget* /* page */, guint page_num)
{
    std::cout << "Switched to tab with index: " << page_num << "\n";
    // You can also use m_Notebook.get_current_page() to get this index.
}
