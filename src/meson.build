sources = files(
  'debug.c'     ,
  'main.c'      ,
  'memory.c'    ,
  'tokens.c'    ,
  'operators.c' ,
  'unicode.c'   ,
  'loc.c'       ,
  'valor.c'     ,

  'utils/vec.c'       ,
  'utils/vec_arena.c' ,
  'tipos/core.c'      ,
  'tipos/arena.c'     ,

)
subdir('ast')
sources += sources_ast

subdir('scanner')
sources += sources_scanner

subdir('parser')
sources += sources_parser

subdir('strings')
sources += sources_strings

subdir('diagnostics')
sources += sources_diagnostics

subdir('symbols')
sources += sources_symbols
