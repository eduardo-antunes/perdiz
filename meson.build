project('rascunho', 'cpp',
  default_options : ['cpp_std=c++20']
  )

inc_dir = include_directories('include')
sources = files(
  # Geral
  'src/op.cpp'          ,
  'src/str.cpp'         ,
  'src/tipos.cpp'       ,
  'src/enums.cpp'       ,
  'src/main.cpp'        ,
  'src/debug.cpp'       ,
  'src/symbols.cpp'     ,
  'src/diagnostics.cpp' ,

  # Arquivos do scanner
  'src/utf8-utils.cpp'          ,
  'src/scanner/core.cpp'        ,
  'src/scanner/numbers.cpp'     ,
  'src/scanner/identifiers.cpp' ,
  'src/scanner/text.cpp'        ,

  # Arquivos do parser
  'src/parser/core.cpp'  ,
  'src/parser/expr.cpp'  ,
  'src/parser/decl.cpp'  ,
  'src/parser/stmt.cpp'  ,
  'src/parser/cond.cpp'  ,
  'src/parser/loops.cpp' ,
)

fmt = dependency('fmt')
utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : [utf8proc, fmt],
  )
