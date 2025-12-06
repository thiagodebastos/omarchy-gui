#ifndef MONITORS_PAGE_H
#define MONITORS_PAGE_H

#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/switch.h>
#include <string>
#include <vector>

// Represents a single monitor's state
struct MonitorInfo
{
    std::string name;        // e.g., "HDMI-A-1", "eDP-1"
    std::string description; // e.g., "Dell Inc. 27"
    int         width;
    int         height;
    float       refreshRate;
    bool        enabled;
};

// A row widget for toggling a single monitor
class MonitorRow : public Gtk::Box
{
public:
    MonitorRow(const MonitorInfo& info);

    std::string get_monitor_name() const
    {
        return m_monitorName;
    }
    bool is_enabled() const
    {
        return m_switch.get_active();
    }

private:
    void on_switch_toggled();

    std::string m_monitorName;
    std::string m_originalConfig; // Store original config for re-enabling
    Gtk::Box    m_labelBox;
    Gtk::Label  m_nameLabel;
    Gtk::Label  m_detailLabel;
    Gtk::Switch m_switch;
};

// The full Monitors settings page
class MonitorsPage : public Gtk::Box
{
public:
    MonitorsPage();

private:
    void                     refresh_monitors();
    std::vector<MonitorInfo> query_monitors();

    Gtk::Label               m_titleLabel;
    Gtk::Box                 m_monitorsContainer;
    std::vector<MonitorRow*> m_monitorRows;
};

#endif // MONITORS_PAGE_H
