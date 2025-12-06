## Features

### Shell

Looking for a way to render both a side nav and then views for each config panel I found the Notebook class. I can actually build the whole settings app inside a notebook and use `set_tab_pos()` to render the tabs to the left.

```cpp
void Gtk::Notebook::set_tab_pos ( PositionType  pos ) 
```

### SideNav

The SideNav can be made from a [ScrolledWindow](https://gnome.pages.gitlab.gnome.org/gtkmm/classGtk_1_1ScrolledWindow.html)

- [ ]  Search
- [ ]  User Avatar
- [ ]  Audio
- [ ]  WiFi
- [ ]  Bluetooth
- [ ]  Power
- [ ]  Monitors
- [ ]  Keybinds
- [ ]  Input
- [ ]  Defaults
- [ ]  DNS
- [ ]  Security
- [ ]  Config

#### Search

#### User Avatar

#### Audio

#### WiFi

#### Bluetooth

#### Power

#### Monitors

#### Keybinds

#### Input

#### Defaults

#### DNS

#### Security

#### Config
