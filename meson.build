project('perdiz', 'c',
  default_options : [
    'c_std=c11', # C11
    'unity=on' , # compilações mais rápidas
  ]
)

subdir('src') # define a variável sources
include_dir = include_directories('include')
utf8proc = dependency('libutf8proc')

executable('perdiz', sources,
  include_directories : include_dir,
  dependencies : utf8proc,
  install : true,
)

subdir('lib') # compila bibliotecas
