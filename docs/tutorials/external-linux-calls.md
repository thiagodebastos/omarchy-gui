# External Linux Calls

This document explains how Omarchy GUI executes external Linux commands to interact with system tools like Hyprland, PipeWire, NetworkManager, etc.

## Overview

The application needs to:
1. **Query system state** - Read current configuration (e.g., list monitors)
2. **Apply changes** - Execute commands to modify settings (e.g., disable a monitor)

We use two helper functions for this, defined in an anonymous namespace to keep them file-local.

## The Command Execution Pattern

### File: `src/pages/MonitorsPage.cpp`

```cpp
#include <array>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
// Execute a command and capture its stdout output
std::string exec_command(const std::string& cmd)
{
    std::array<char, 256> buffer{};
    std::string           result;

    // popen() runs the command in a shell and returns a FILE* for reading output
    std::unique_ptr<FILE, decltype(&pclose)> pipe(
        popen(cmd.c_str(), "r"),
        pclose  // Custom deleter: calls pclose() when unique_ptr is destroyed
    );

    if (!pipe)
    {
        throw std::runtime_error("popen() failed!");
    }

    // Read all output from the command
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
    {
        result += buffer.data();
    }

    return result;
}

// Execute a command without waiting for output (fire-and-forget)
void exec_command_async(const std::string& cmd)
{
    std::string full_cmd = cmd + " &";  // Append & to run in background
    // NOLINTNEXTLINE(concurrency-mt-unsafe)
    std::system(full_cmd.c_str());
}
} // namespace
```

## How It Works

### `exec_command()` - Synchronous with Output Capture

Used when you need to **read data** from a command.

```
┌─────────────────┐     popen()      ┌─────────────────┐
│  Omarchy GUI    │ ───────────────> │  Shell Process  │
│                 │                  │  (runs command) │
│  Reads stdout   │ <─────────────── │                 │
│  into string    │     stdout pipe  │  e.g., hyprctl  │
└─────────────────┘                  └─────────────────┘
```

**Example Usage:**
```cpp
// Query Hyprland for monitor info in JSON format
std::string output = exec_command("hyprctl monitors -j 2>/dev/null");

// Query PipeWire for audio sinks
std::string sinks = exec_command("pactl list sinks short");

// Get current WiFi connection
std::string wifi = exec_command("nmcli -t -f active,ssid dev wifi | grep '^yes'");
```

**Key Points:**
- `popen()` creates a pipe and forks a shell to run the command
- `"r"` mode means we're reading from the command's stdout
- `2>/dev/null` redirects stderr to suppress error messages
- `pclose()` waits for the command to finish and returns exit status
- `std::unique_ptr` with custom deleter ensures `pclose()` is always called

### `exec_command_async()` - Fire and Forget

Used when you want to **apply a change** without blocking the UI.

```
┌─────────────────┐    system()     ┌─────────────────┐
│  Omarchy GUI    │ ──────────────> │  Shell Process  │
│                 │                 │  (runs in bg)   │
│  Continues      │                 │                 │
│  immediately    │                 │  e.g., hyprctl  │
└─────────────────┘                 └─────────────────┘
        │                                   │
        │ UI stays responsive               │ Command runs
        v                                   v
```

**Example Usage:**
```cpp
// Disable a monitor
exec_command_async("hyprctl keyword monitor \"HDMI-A-1, disable\"");

// Set audio volume
exec_command_async("pactl set-sink-volume @DEFAULT_SINK@ 50%");

// Connect to WiFi
exec_command_async("nmcli device wifi connect \"MyNetwork\" password \"secret\"");
```

**Key Points:**
- `&` at the end backgrounds the process
- `std::system()` returns immediately after spawning
- UI thread is not blocked
- No way to get command output or exit status

## Common Linux Tools for Settings

### Hyprland (Window Manager)

```cpp
// List monitors (JSON)
exec_command("hyprctl monitors -j");

// Disable monitor
exec_command_async("hyprctl keyword monitor \"HDMI-A-1, disable\"");

// Enable monitor with settings
exec_command_async("hyprctl keyword monitor \"HDMI-A-1, 1920x1080@60, auto, 1\"");

// List keybinds
exec_command("hyprctl binds -j");
```

### PipeWire / PulseAudio (Audio)

```cpp
// List audio sinks
exec_command("pactl list sinks short");

// Set volume (0-100%)
exec_command_async("pactl set-sink-volume @DEFAULT_SINK@ 75%");

// Mute/unmute
exec_command_async("pactl set-sink-mute @DEFAULT_SINK@ toggle");

// Get current volume
exec_command("pactl get-sink-volume @DEFAULT_SINK@");
```

### NetworkManager (WiFi/Network)

```cpp
// List available WiFi networks
exec_command("nmcli -t -f SSID,SIGNAL,SECURITY dev wifi list");

// Connect to WiFi
exec_command_async("nmcli device wifi connect \"SSID\" password \"pass\"");

// Disconnect
exec_command_async("nmcli device disconnect wlan0");

// Get connection status
exec_command("nmcli -t -f STATE general");
```

### Bluetooth (bluetoothctl)

```cpp
// List paired devices
exec_command("bluetoothctl devices");

// Connect to device
exec_command_async("bluetoothctl connect AA:BB:CC:DD:EE:FF");

// Power on/off
exec_command_async("bluetoothctl power on");
```

### Power Management

```cpp
// Get battery status
exec_command("cat /sys/class/power_supply/BAT0/capacity");

// Set power profile (if power-profiles-daemon is installed)
exec_command_async("powerprofilesctl set balanced");
```

## Parsing Command Output

### Simple Line-Based Parsing

```cpp
std::string output = exec_command("nmcli -t -f SSID,SIGNAL dev wifi list");
std::istringstream stream(output);
std::string line;

while (std::getline(stream, line))
{
    // Each line is "SSID:SIGNAL"
    size_t sep = line.find(':');
    std::string ssid = line.substr(0, sep);
    std::string signal = line.substr(sep + 1);
}
```

### JSON Parsing with nlohmann/json

The project uses [nlohmann/json](https://github.com/nlohmann/json) (v3.12.0) for robust JSON parsing:

```cpp
#include <nlohmann/json.hpp>
using json = nlohmann::json;

std::string output = exec_command("hyprctl monitors -j");
auto data = json::parse(output);

for (const auto& mon : data)
{
    MonitorInfo info;
    info.name        = mon.value("name", "");        // With default value
    info.description = mon.value("description", "");
    info.width       = mon.value("width", 0);
    info.height      = mon.value("height", 0);
    info.refreshRate = mon.value("refreshRate", 0.0f);
}
```

**Key benefits:**
- `.value("key", default)` returns the value or default if missing
- Automatic type conversion
- Proper error handling via exceptions
- Iterating arrays with range-based for loops

## Error Handling

### Check Command Availability

```cpp
std::string check = exec_command("which hyprctl 2>/dev/null");
if (check.empty())
{
    // hyprctl not installed or not in PATH
    show_error("Hyprland tools not found");
}
```

### Handle Command Failure

For `exec_command()`, check for empty output or parse errors:

```cpp
try
{
    std::string output = exec_command("hyprctl monitors -j 2>/dev/null");
    if (output.empty() || output.find("error") != std::string::npos)
    {
        // Command failed
    }
}
catch (const std::runtime_error& e)
{
    // popen() itself failed
}
```

## Security Considerations

1. **Never pass untrusted input directly to commands** - Always sanitize or escape user input
2. **Use full paths when possible** - e.g., `/usr/bin/hyprctl` instead of just `hyprctl`
3. **Avoid shell injection** - If building commands with user input, validate carefully

```cpp
// BAD: User could inject "; rm -rf /"
std::string cmd = "nmcli wifi connect \"" + user_ssid + "\"";

// BETTER: Validate input first
if (user_ssid.find_first_of("\";|&$") != std::string::npos)
{
    // Reject invalid characters
    return;
}
```

## Threading Considerations

- `exec_command()` blocks the calling thread - avoid calling from the main GTK thread for slow commands
- `exec_command_async()` doesn't block but provides no feedback
- For long-running commands, consider using `Glib::spawn_async()` with proper signal handling
