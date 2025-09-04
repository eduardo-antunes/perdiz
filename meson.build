project('perdiz', 'c',
  default_options : [
    'c_std=c11', # C11
    'unity=on', # compilações mais rápidas
    'default_library=static', # para desenvolvimento
  ],
  version : '1.0.0',
  meson_version : '>=1.1',
)

subdir('src') # define a variável sources
subdir('include') # gera cabeçalhos de configuração

utf8proc = dependency('libutf8proc')
include_dir = include_directories('include')

executable('perdiz', sources,
  include_directories : include_dir,
  dependencies : utf8proc,
  install : true,
)

subdir('lib') # compila bibliotecas
