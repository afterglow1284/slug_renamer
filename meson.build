project(
  'slug_renamer',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3'],
)

dependencies = [
]

sources = [
  'src/main.c',
  'src/renamer.c'
]

incdirs = include_directories('include')
exe = executable(
  'slug_renamer',
  sources,
  dependencies : dependencies,
  install : false,
  include_directories : incdirs,
)

meson.add_install_script('install.sh')
