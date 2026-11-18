#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/make-hardcode-gsettings-patch/fixtures/example-project-wrapped-settings-constructor/main.c"
#include <gio/gio.h>
#include <glib-object.h>

void my_settings_new(const char *schema_id) {
  return g_settings_new(schema_id);
}

int main() {
  g_autoptr (GSettings) settings;
  settings = my_settings_new("org.gnome.evolution-data-server.addressbook");

  return 0;
}
