project('sancar', ['c', 'cpp'],
  version: '1.3.2',
  meson_version: '>= 1.1',
  license: 'GPL-2.0-or-later',
)

gnome = import('gnome')
i18n = import('i18n')

app_id = 'io.github.sabriunal.Sancar'
resource_path = '/io/github/sabriunal/Sancar'

localedir = get_option('prefix') / get_option('localedir')
datadir = get_option('prefix') / get_option('datadir')

podir = meson.project_source_root() / 'po'
itsdir = meson.project_source_root() / 'data'

# Dependencies

# The core of the game needs GLib only; the application over it is built
# with Qt and Kirigami.
glib_dep = dependency('glib-2.0', version: '>= 2.80')

qt = import('qt6')
qt_dep = dependency('qt6',
  modules: ['Core', 'Gui', 'Widgets', 'Qml', 'Quick', 'QuickControls2', 'Svg'],
  version: '>= 6.10',
)
kf_deps = [
  dependency('KF6I18n', version: '>= 6.8', method: 'cmake', modules: ['KF6::I18n', 'KF6::I18nQml']),
  dependency('KF6Config', version: '>= 6.8', method: 'cmake', modules: ['KF6::ConfigCore']),
  dependency('KF6CoreAddons', version: '>= 6.8', method: 'cmake', modules: ['KF6::CoreAddons']),
  dependency('KF6ColorScheme', version: '>= 6.19', method: 'cmake', modules: ['KF6::ColorScheme']),
]
cc = meson.get_compiler('c')
libm_dep = cc.find_library('m', required: false)

conf = configuration_data()
conf.set_quoted('APP_ID', app_id)
conf.set_quoted('RESOURCE_PATH', resource_path)
conf.set_quoted('PACKAGE_URL', 'https://sabriunal.github.io/sancar/')
conf.set_quoted('PACKAGE_BUG_URL', 'https://github.com/sabriunal/Sancar/issues')
conf.set_quoted('VERSION', meson.project_version())
configure_file(output: 'config.h', configuration: conf)

config_h_inc = include_directories('.')

# Subdirs
subdir('data')
subdir('src')
subdir('tests')
subdir('po')

gnome.post_install(
  glib_compile_schemas: true,
  gtk_update_icon_cache: true,
  update_desktop_database: true,
)
