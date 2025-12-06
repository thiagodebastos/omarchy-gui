// https://gnome.pages.gitlab.gnome.org/gtkmm-documentation/chapter-basics.html
#include "ConfigWindow.h"
#include <gtkmm.h>

int main(int argc, char* argv[])
{
    auto app = Gtk::Application::create("com.example.omarchy");

    return app->make_window_and_run<ConfigWindow>(argc, argv);
}
