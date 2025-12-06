# Config Management Strategy

## Current Approach: Runtime-Only

Omarchy GUI uses **runtime commands** to modify settings without touching config files directly.

### How It Works

```
User toggles switch in GUI
         |
         v
hyprctl keyword monitor "HDMI-A-1, disable"
         |
         v
Hyprland applies change immediately
```

### Implementation

```cpp
// In MonitorRow::on_switch_toggled()
if (m_switch.get_active())
{
    cmd = "hyprctl keyword monitor \"" + m_monitorName + ", " +
          m_originalConfig + ", auto, 1\"";
}
else
{
    cmd = "hyprctl keyword monitor \"" + m_monitorName + ", disable\"";
}
exec_command_async(cmd);
```

### Characteristics

| Aspect | Behavior |
|--------|----------|
| Changes apply | Instantly |
| Persist across reboot | No |
| Config files modified | No |
| Risk of corruption | None |

### Supported Runtime Commands

#### Monitors
```bash
hyprctl keyword monitor "NAME, disable"
hyprctl keyword monitor "NAME, 1920x1080@60, auto, 1"
```

#### Input
```bash
hyprctl keyword input:sensitivity 0.5
hyprctl keyword input:accel_profile flat
```

#### Misc
```bash
hyprctl keyword misc:vrr 1
hyprctl keyword general:gaps_in 5
```

### When to Use

This approach is ideal for:
- Quick toggles (monitor enable/disable)
- Testing settings before committing
- Settings that don't need to persist

### Future: Persistent Settings

If persistent settings are needed later, consider:
1. Maintaining a JSON shadow config (`~/.config/omarchy/settings.json`)
2. Generating Hyprland configs from templates
3. Writing to a dedicated `~/.config/hypr/omarchy.conf` that users `source` in their main config

This keeps the GUI simple while avoiding direct manipulation of user config files.
