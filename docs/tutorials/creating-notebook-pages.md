# Tutorial: Creating Notebook Pages

This tutorial walks through creating a new settings page for the Omarchy GUI notebook interface.

## Prerequisites

- Familiarity with C++ classes and inheritance
- Basic understanding of GTKMM widgets (Box, Label, Button, Switch)

## Step 1: Create the Header File

Create a new header file in `src/pages/`. For this example, we'll create an `AudioPage`.

**`src/pages/AudioPage.h`**
```cpp
#ifndef AUDIO_PAGE_H
#define AUDIO_PAGE_H

#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gtkmm/scale.h>
#include <gtkmm/switch.h>
#include <string>

// Data structure for audio device info
struct AudioDevice
{
    std::string name;
    std::string description;
    int         volume;      // 0-100
    bool        muted;
};

// Row widget for a single audio device
class AudioDeviceRow : public Gtk::Box
{
public:
    explicit AudioDeviceRow(const AudioDevice& device);

private:
    void on_volume_changed();
    void on_mute_toggled();

    std::string m_deviceName;
    Gtk::Box    m_labelBox;
    Gtk::Label  m_nameLabel;
    Gtk::Label  m_descLabel;
    Gtk::Scale  m_volumeSlider;
    Gtk::Switch m_muteSwitch;
};

// The full Audio settings page
class AudioPage : public Gtk::Box
{
public:
    AudioPage();

private:
    void refresh_devices();

    Gtk::Label m_titleLabel;
    Gtk::Box   m_devicesContainer;
};

#endif // AUDIO_PAGE_H
```

### Key Points:

1. **Inherit from `Gtk::Box`** - Pages are containers that hold other widgets
2. **Define data structures** - Create structs to hold queried data (e.g., `AudioDevice`)
3. **Create row classes** - For list-style settings, create a reusable row widget
4. **Declare child widgets as members** - This ties their lifetime to the page

## Step 2: Create the Implementation File

**`src/pages/AudioPage.cpp`**
```cpp
#include "AudioPage.h"
#include <iostream>

// ============================================================================
// AudioDeviceRow Implementation
// ============================================================================

AudioDeviceRow::AudioDeviceRow(const AudioDevice& device) :
Gtk::Box(Gtk::Orientation::HORIZONTAL, 12),  // Horizontal layout, 12px spacing
m_deviceName(device.name),
m_labelBox(Gtk::Orientation::VERTICAL, 4)
{
    set_margin(8);

    // Left side: device name and description
    m_nameLabel.set_text(device.name);
    m_nameLabel.set_halign(Gtk::Align::START);
    m_nameLabel.add_css_class("heading");

    m_descLabel.set_text(device.description);
    m_descLabel.set_halign(Gtk::Align::START);
    m_descLabel.add_css_class("dim-label");

    m_labelBox.append(m_nameLabel);
    m_labelBox.append(m_descLabel);

    // Middle: volume slider
    m_volumeSlider.set_range(0, 100);
    m_volumeSlider.set_value(device.volume);
    m_volumeSlider.set_hexpand(true);
    m_volumeSlider.signal_value_changed().connect(
        sigc::mem_fun(*this, &AudioDeviceRow::on_volume_changed));

    // Right: mute switch
    m_muteSwitch.set_active(!device.muted);  // Active = unmuted
    m_muteSwitch.set_valign(Gtk::Align::CENTER);
    m_muteSwitch.property_active().signal_changed().connect(
        sigc::mem_fun(*this, &AudioDeviceRow::on_mute_toggled));

    // Assemble the row
    append(m_labelBox);
    append(m_volumeSlider);
    append(m_muteSwitch);
}

void AudioDeviceRow::on_volume_changed()
{
    int volume = static_cast<int>(m_volumeSlider.get_value());
    std::cout << "Setting " << m_deviceName << " volume to " << volume << "\n";

    // Execute system command to change volume
    // Example: pactl set-sink-volume <device> <volume>%
}

void AudioDeviceRow::on_mute_toggled()
{
    bool muted = !m_muteSwitch.get_active();
    std::cout << (muted ? "Muting " : "Unmuting ") << m_deviceName << "\n";

    // Execute system command to mute/unmute
    // Example: pactl set-sink-mute <device> <1|0>
}

// ============================================================================
// AudioPage Implementation
// ============================================================================

AudioPage::AudioPage() :
Gtk::Box(Gtk::Orientation::VERTICAL, 16),  // Vertical layout, 16px spacing
m_devicesContainer(Gtk::Orientation::VERTICAL, 8)
{
    set_margin(20);

    // Page title
    m_titleLabel.set_text("Audio");
    m_titleLabel.set_halign(Gtk::Align::START);
    m_titleLabel.add_css_class("title-1");

    m_devicesContainer.set_margin_top(12);

    append(m_titleLabel);
    append(m_devicesContainer);

    // Query and display audio devices
    refresh_devices();
}

void AudioPage::refresh_devices()
{
    // TODO: Query audio devices using pactl or pipewire
    // For now, add a placeholder

    auto* placeholder = Gtk::make_managed<Gtk::Label>("Audio devices will appear here");
    placeholder->add_css_class("dim-label");
    m_devicesContainer.append(*placeholder);
}
```

### Key Points:

1. **Constructor initializer list** - Initialize base class and member containers with orientation/spacing
2. **`set_margin()`** - Add padding around the page content
3. **CSS classes** - Use GTK's built-in classes: `"heading"`, `"dim-label"`, `"title-1"`
4. **`set_hexpand(true)`** - Makes a widget fill available horizontal space
5. **`Gtk::make_managed<T>()`** - For dynamically created widgets; GTK manages their memory
6. **Signal connections** - Use `sigc::mem_fun(*this, &Class::method)` to connect signals

## Step 3: Register the Page in ConfigWindow

### Update `ConfigWindow.h`:

```cpp
#include "pages/AudioPage.h"
#include "pages/MonitorsPage.h"
// ... other includes

class ConfigWindow : public Gtk::Window
{
    // ...
private:
    // Implemented pages
    MonitorsPage m_monitorsPage;
    AudioPage    m_audioPage;      // <-- Add this

    // Placeholder labels for unimplemented pages
    Gtk::Label m_labelWifi, m_labelBluetooth; // Remove m_labelAudio
    // ...
};
```

### Update `ConfigWindow.cpp`:

```cpp
// Change this line:
m_notebook.append_page(m_labelAudio, "  Audio");

// To this:
m_notebook.append_page(m_audioPage, "  Audio");
```

## Step 4: Update CMakeLists.txt

Add the new source file:

```cmake
add_executable(OmarchyGUI
  src/main.cpp
  src/ConfigWindow.cpp
  src/pages/MonitorsPage.cpp
  src/pages/AudioPage.cpp        # <-- Add this
)
```

## Step 5: Build and Test

```bash
cmake -B build
cmake --build build
./build/bin/OmarchyGUI
```

## Common Widget Patterns

### Toggle Switch Row
```cpp
Gtk::Box    row(Gtk::Orientation::HORIZONTAL, 12);
Gtk::Label  label("Enable Feature");
Gtk::Switch toggle;

label.set_hexpand(true);
label.set_halign(Gtk::Align::START);

row.append(label);
row.append(toggle);
```

### Dropdown Selection
```cpp
#include <gtkmm/dropdown.h>
#include <gtkmm/stringlist.h>

auto options = Gtk::StringList::create({"Option 1", "Option 2", "Option 3"});
Gtk::DropDown dropdown(options);
```

### Button with Action
```cpp
Gtk::Button button("Apply");
button.signal_clicked().connect(
    sigc::mem_fun(*this, &MyClass::on_apply_clicked));
```

### Slider with Value
```cpp
Gtk::Scale slider;
slider.set_range(0, 100);
slider.set_value(50);
slider.set_draw_value(true);  // Show numeric value
```

## Next Steps

- See [External Linux Calls](external-linux-calls.md) to learn how to execute system commands
- Check the [GTKMM 4 Documentation](https://gnome.pages.gitlab.gnome.org/gtkmm-documentation/) for more widgets
