project('rascunho', 'cpp',
  default_options : ['cpp_std=c++20']
  )

inc_dir = include_directories('include')
sources = files(
  'src/scanner.cpp'        ,
  # 'src/parser/main.cpp'    ,
  # 'src/parser/errors.cpp'  ,
  # 'src/parser/stmt.cpp'    ,
  # 'src/parser/expr.cpp'    ,

  'src/op.cpp'          ,
  'src/str.cpp'         ,
  'src/data.cpp'        ,
  'src/main.cpp'        ,
  'src/debug.cpp'       ,
  'src/symbols.cpp'     ,
  'src/diagnostics.cpp' ,
)

fmt = dependency('fmt')
utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : [utf8proc, fmt],
  )
