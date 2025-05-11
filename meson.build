project('perdiz', 'c',
  default_options : ['c_std=c11']
)

subdir('src') # define a variável sources
include_dir = include_directories('include')

utf8proc = dependency('libutf8proc')
math = meson.get_compiler('c').find_library('m')

executable('perdiz', sources,
  include_directories : include_dir,
  dependencies : [ utf8proc, math ],
)
