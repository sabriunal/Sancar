# The sources are in two parts: the core of the game, in core/, which needs
# no user interface, and the application, in qt/. The game in the browser,
# in web/, is built by tools/build-web.py.

app_c_flags = [
  '-DGNOMELOCALEDIR="@0@"'.format(localedir),
  '-DGETTEXT_PACKAGE="@0@"'.format(meson.project_name()),
]

subdir('core')
subdir('qt')
