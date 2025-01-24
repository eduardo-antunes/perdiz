project('rascunho', 'c',
  default_options : ['c_std=c11']
)

subdir('src') # define a var. sources
inc_dir = include_directories('include')

utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : utf8proc,
)
