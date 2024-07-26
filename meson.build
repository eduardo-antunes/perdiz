project('rascunho', 'cpp',
  default_options : ['cpp_std=c++20']
  )

inc_dir = include_directories('include')
sources = files(
  'src/tokens.cpp' ,
  'src/scanner.cpp',
  'src/main.cpp'   ,
)

utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : utf8proc,
  )
