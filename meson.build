project('rascunho', 'cpp',
  default_options : ['cpp_std=c++20']
  )

inc_dir = include_directories('include')
sources = files(
  'src/debug.cpp'          ,
  'src/scanner.cpp'        ,
  # 'src/parser/main.cpp'    ,
  # 'src/parser/errors.cpp'  ,
  # 'src/parser/stmt.cpp'    ,
  # 'src/parser/expr.cpp'    ,

  'src/data.cpp'           ,
  'src/errors.cpp'         ,
  'src/symbols.cpp'        ,
  'src/op.cpp'             ,
  'src/str.cpp'            ,
  'src/main.cpp'           ,
)

fmt = dependency('fmt')
utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : [utf8proc, fmt],
  )
