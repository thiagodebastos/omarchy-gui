# Omarchy GUI Architecture

## Overview

Omarchy GUI is a GTKMM 4 application that provides a graphical interface for configuring Omarchy Linux settings. It follows a macOS System Preferences-style layout with a notebook (tabbed interface) where each tab represents a settings category.

## Project Structure

```
src/
  main.cpp              # Application entry point
  ConfigWindow.h/cpp    # Main application window with notebook
  pages/                # Individual settings pages
    MonitorsPage.h/cpp  # Monitor configuration page
    AudioPage.h/cpp     # (future) Audio settings
    ...
  components/           # Reusable UI components
    SideNav.h           # (placeholder)
```

## Application Flow

```
main.cpp
    |
    v
Gtk::Application::create()
    |
    v
make_window_and_run<ConfigWindow>()
    |
    v
ConfigWindow (constructor)
    |
    +---> Creates Gtk::Notebook (tabs on left side)
    |
    +---> Appends each page to notebook:
          - MonitorsPage (implemented)
          - Placeholder labels for other pages
    |
    v
GTK Main Loop (handles events)
    |
    v
User interacts with pages
    |
    v
Pages execute system commands (e.g., hyprctl)
```

## Key Components

### ConfigWindow

The main application window that hosts all settings pages.

**Responsibilities:**

- Window setup (title, size)
- Creates and manages the `Gtk::Notebook`
- Holds instances of all page classes
- Provides quit functionality

**Key Members:**

```cpp
Gtk::Box      m_vBox;           // Vertical layout container
Gtk::Notebook m_notebook;       // Tabbed page container
MonitorsPage  m_monitorsPage;   // Settings page instance
```

### Page Classes (e.g., MonitorsPage)

Each page is a self-contained widget that inherits from `Gtk::Box`.

**Responsibilities:**

- Query system state on construction
- Display relevant settings with appropriate widgets
- Handle user interactions
- Execute system commands to apply changes

**Pattern:**

```cpp
class SomePage : public Gtk::Box {
public:
    SomePage();  // Query state, build UI
private:
    void on_some_action();  // Signal handler
    // Child widgets...
};
```

### Row Widgets (e.g., MonitorRow)

Reusable row components for list-style settings.

**Pattern:**

```cpp
class SomeRow : public Gtk::Box {
public:
    SomeRow(const SomeInfo& info);
private:
    void on_toggle();  // Handles state change
    // Label, switch, or other controls
};
```

## Widget Hierarchy

```
ConfigWindow (Gtk::Window)
  +-- m_vBox (Gtk::Box, VERTICAL)
        +-- m_notebook (Gtk::Notebook)
        |     +-- MonitorsPage (Gtk::Box)
        |     |     +-- m_titleLabel
        |     |     +-- m_monitorsContainer (Gtk::Box)
        |     |           +-- MonitorRow (Gtk::Box)
        |     |           |     +-- m_labelBox (Gtk::Box)
        |     |           |     |     +-- m_nameLabel
        |     |           |     |     +-- m_detailLabel
        |     |           |     +-- m_switch
        |     |           +-- MonitorRow ...
        |     +-- (other pages)
        +-- m_buttonBox (Gtk::Box)
              +-- m_buttonQuit
```

## Memory Management

GTKMM uses a parent-child ownership model:

1. **Member widgets** (e.g., `Gtk::Label m_label`) - Lifetime tied to parent class
2. **Managed widgets** (e.g., `Gtk::make_managed<Label>()`) - GTK manages lifetime; destroyed when removed from parent

**Rule:** Use `Gtk::make_managed<T>()` for dynamically created widgets that get added to containers.

## Signal Handling

GTKMM uses libsigc++ for type-safe signals:

```cpp
// Connect a member function to a signal
m_switch.property_active().signal_changed().connect(
    sigc::mem_fun(*this, &MonitorRow::on_switch_toggled));

// Connect to button click
m_button.signal_clicked().connect(
    sigc::mem_fun(*this, &SomeClass::on_button_clicked));
```

## External Command Execution

See [External Linux Calls](tutorials/external-linux-calls.md) for the pattern used to execute system commands like `hyprctl`.

## Adding New Pages

See [Creating Notebook Pages Tutorial](tutorials/creating-notebook-pages.md) for a step-by-step guide.
