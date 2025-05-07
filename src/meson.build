sources = files(
# 'main.c'         ,
  'main_codegen.c' ,
  'memory.c'       ,
  'tokens.c'       ,
  'operators.c'    ,
  'unicode.c'      ,
  'loc.c'          ,
  'mod.c'          ,
  'valor.c'        ,
  'generic_vec.c'  ,
  'fields.c'       ,
  'tipos/core.c'   ,
  'tipos/arena.c'  ,

)
subdir('ast')
sources += sources_ast

subdir('scanner')
sources += sources_scanner

subdir('parser')
sources += sources_parser

subdir('string')
sources += sources_string

subdir('diag')
sources += sources_diag

subdir('sym')
sources += sources_sym

subdir('codegen_c')
sources += sources_codegen_c
