# the application, with Qt and Kirigami: the core of the game, shown with
# QML

qt_moc = qt.compile_moc(
  headers: ['sancar-game.h'],
  include_directories: [config_h_inc, core_inc],
  dependencies: qt_dep,
)

qt_qml = qt.compile_resources(
  sources: 'sancar.qrc',
)

app_args = [
  '-DGETTEXT_PACKAGE="@0@"'.format(meson.project_name()),
  '-DGNOMELOCALEDIR="@0@"'.format(localedir),
  # GIO names fields "signals" and "slots"
  '-DQT_NO_KEYWORDS',
]

app_dependencies = core_dependencies + [qt_dep] + kf_deps

# the game for the QML and the setting up of the application, which its
# tests use too
sancar_lib = static_library('sancar-app',
  [
    'application.cpp',
    'application.h',
    'color-theme.cpp',
    'color-theme.h',
    'language.cpp',
    'language.h',
    'sancar-game.cpp',
    'sancar-game.h',
    'tile-image-provider.cpp',
    'tile-image-provider.h',
    'view-bridge.c',
    'view-bridge.h',
    qt_moc,
  ],
  dependencies: app_dependencies,
  link_with: atomix_lib,
  include_directories: [config_h_inc, core_inc],
  c_args: app_args,
  cpp_args: app_args,
  override_options: ['cpp_std=c++17'],
  install: false,
)

# where the headers of the application are, for its tests
qt_inc = include_directories('.')

# the resources register themselves when the program starts, so they are
# built into each program rather than into a library, where the linker
# would leave them out
app_resources = [
  qt_qml,
  theme_resources,
  level_resources,
]

executable(meson.project_name(),
  ['main.cpp'] + app_resources,
  dependencies: app_dependencies,
  link_with: [sancar_lib, atomix_lib],
  include_directories: [config_h_inc, core_inc],
  c_args: app_args,
  cpp_args: app_args,
  override_options: ['cpp_std=c++17'],
  install: true,
)
