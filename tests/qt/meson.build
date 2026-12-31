# the tests of the application: its board, played with the keys, its best
# scores, and its window with its shortcuts, without a screen, and the
# validation of its desktop file and metainfo
qt_test_dep = dependency('qt6', modules: ['Test'])

foreach name : ['board', 'scores-dialog', 'window']
  qt_test_moc = qt.compile_moc(
    sources: 'test-' + name + '.cpp',
    include_directories: [config_h_inc, core_inc, qt_inc],
    dependencies: qt_dep,
  )
  qt_test = executable('test-' + name,
    ['test-' + name + '.cpp', 'sancar-test.h', qt_test_moc] + app_resources,
    dependencies: app_dependencies + [qt_test_dep],
    link_with: [sancar_lib, atomix_lib],
    include_directories: [config_h_inc, core_inc, qt_inc],
    c_args: app_args,
    cpp_args: app_args,
    override_options: ['cpp_std=c++17'],
    install: false,
  )
  test(name, qt_test,
    args: ['-o', '-,tap'],
    protocol: 'tap',
    depends: test_schemas,
    timeout: 120,
    env: [
      'G_DEBUG=fatal-warnings',
      # with the sanitizers, the leaks of the libraries are not Sancar's
      'LSAN_OPTIONS=suppressions=' + meson.current_source_dir() / 'lsan.supp',
      'GIO_USE_VFS=local',
      'GSETTINGS_SCHEMA_DIR=' + test_schemas_dir,
      'GSETTINGS_BACKEND=memory',
      'QT_QPA_PLATFORM=offscreen',
      'LANGUAGE=C',
    ],
  )
endforeach

if desktop_file_validate.found()
  test('validate-desktop', desktop_file_validate, args: [desktop_file])
endif

if appstreamcli.found()
  test('validate-metainfo',
    appstreamcli,
    args: ['validate', '--no-net', '--explain', appstream_file],
  )
endif
