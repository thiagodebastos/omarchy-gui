#include "MonitorsPage.h"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <sstream>
#include <stdexcept>

using json = nlohmann::json;

namespace
{
// Helper function to execute shell commands and capture output
std::string exec_command(const std::string& cmd)
{
    std::array<char, 256> buffer{};
    std::string           result;

    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe)
    {
        throw std::runtime_error("popen() failed!");
    }

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
    {
        result += buffer.data();
    }

    return result;
}

// Execute a command without capturing output (fire and forget)
void exec_command_async(const std::string& cmd)
{
    std::string full_cmd = cmd + " &";
    // NOLINTNEXTLINE(concurrency-mt-unsafe)
    std::system(full_cmd.c_str());
}
} // namespace

// ============================================================================
// MonitorRow Implementation
// ============================================================================

MonitorRow::MonitorRow(const MonitorInfo& info) :
Gtk::Box(Gtk::Orientation::HORIZONTAL, 12),
m_monitorName(info.name),
m_labelBox(Gtk::Orientation::VERTICAL, 4)
{
    set_margin(8);

    // Store the original config string for re-enabling
    m_originalConfig = std::to_string(info.width) + "x" +
                       std::to_string(info.height) + "@" +
                       std::to_string(static_cast<int>(info.refreshRate));

    // Left side: monitor name and details stacked vertically
    m_nameLabel.set_text(info.name);
    m_nameLabel.set_halign(Gtk::Align::START);
    m_nameLabel.add_css_class("heading");

    std::ostringstream details;
    details << info.width << "x" << info.height << " @ "
            << static_cast<int>(info.refreshRate) << "Hz";
    if (!info.description.empty())
    {
        details << " - " << info.description;
    }
    m_detailLabel.set_text(details.str());
    m_detailLabel.set_halign(Gtk::Align::START);
    m_detailLabel.add_css_class("dim-label");

    m_labelBox.append(m_nameLabel);
    m_labelBox.append(m_detailLabel);
    m_labelBox.set_hexpand(true);

    // Right side: toggle switch
    m_switch.set_active(info.enabled);
    m_switch.set_valign(Gtk::Align::CENTER);
    m_switch.property_active().signal_changed().connect(
        sigc::mem_fun(*this, &MonitorRow::on_switch_toggled));

    append(m_labelBox);
    append(m_switch);
}

void MonitorRow::on_switch_toggled()
{
    std::string cmd;

    if (m_switch.get_active())
    {
        // Re-enable monitor with original settings
        cmd = "hyprctl keyword monitor \"" + m_monitorName + ", " +
              m_originalConfig + ", auto, 1\"";
        std::cout << "Enabling monitor: " << m_monitorName << "\n";
    }
    else
    {
        // Disable monitor
        cmd = "hyprctl keyword monitor \"" + m_monitorName + ", disable\"";
        std::cout << "Disabling monitor: " << m_monitorName << "\n";
    }

    std::cout << "Executing: " << cmd << "\n";
    exec_command_async(cmd);
}

// ============================================================================
// MonitorsPage Implementation
// ============================================================================

MonitorsPage::MonitorsPage() :
Gtk::Box(Gtk::Orientation::VERTICAL, 16),
m_monitorsContainer(Gtk::Orientation::VERTICAL, 8)
{
    set_margin(20);

    // Page title
    m_titleLabel.set_text("Monitors");
    m_titleLabel.set_halign(Gtk::Align::START);
    m_titleLabel.add_css_class("title-1");

    m_monitorsContainer.set_margin_top(12);

    append(m_titleLabel);
    append(m_monitorsContainer);

    // Query and display monitors
    refresh_monitors();
}

void MonitorsPage::refresh_monitors()
{
    // Clear existing rows
    for (auto* row : m_monitorRows)
    {
        m_monitorsContainer.remove(*row);
    }
    m_monitorRows.clear();

    // Query current monitors
    auto monitors = query_monitors();

    // Create a row for each monitor
    for (const auto& mon : monitors)
    {
        auto* row = Gtk::make_managed<MonitorRow>(mon);
        m_monitorRows.push_back(row);
        m_monitorsContainer.append(*row);
    }

    // If no monitors found, show a message
    if (monitors.empty())
    {
        auto* label = Gtk::make_managed<Gtk::Label>(
            "No monitors detected. Is Hyprland running?");
        label->add_css_class("dim-label");
        m_monitorsContainer.append(*label);
    }
}

// Parse monitor info from hyprctl JSON output using nlohmann/json
std::vector<MonitorInfo> MonitorsPage::query_monitors()
{
    std::vector<MonitorInfo> monitors;

    try
    {
        std::string output = exec_command("hyprctl monitors -j 2>/dev/null");

        if (output.empty())
        {
            return monitors;
        }

        auto data = json::parse(output);

        for (const auto& mon : data)
        {
            MonitorInfo info;
            info.name        = mon.value("name", "");
            info.description = mon.value("description", "");
            info.width       = mon.value("width", 0);
            info.height      = mon.value("height", 0);
            info.refreshRate = mon.value("refreshRate", 0.0f);
            info.enabled     = true; // If it shows up in monitors, it's enabled

            monitors.push_back(info);
        }
    } catch (const std::exception& e)
    {
        std::cerr << "Error querying monitors: " << e.what() << "\n";
    }

    return monitors;
}
