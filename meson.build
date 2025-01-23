project('rascunho', 'c',
  default_options : ['c_std=c11']
)

inc_dir = include_directories('include')
sources = files(
  # Raiz do projeto
  'src/debug.c'     ,
  'src/main.c'      ,
  'src/memory.c'    ,
  'src/tokens.c'    ,
  'src/operators.c' ,
  'src/unicode.c'   ,
  'src/loc.c'       ,
  'src/valor.c'     ,

  # Utilitários genéricos
  'src/utils/vec.c'       ,
  'src/utils/vec_arena.c' ,

  # Análise léxica
  'src/scanner/core.c'        ,
  'src/scanner/numbers.c'     ,
  'src/scanner/identifiers.c' ,
  'src/scanner/text.c'        ,

  # Símbolos (análise semântica)
  'src/symbols/env.c'   ,
  'src/symbols/core.c'  ,
  'src/symbols/scope.c' ,

  # Diagnósticos
  'src/diagnostics/vec.c'                   ,
  'src/diagnostics/init_utils.c'            ,
  'src/diagnostics/pretty_print/core.c'     ,
  'src/diagnostics/pretty_print/printers.c' ,

  # Árvore sintática abstrata (pretty_print)
  'src/ast/pretty_print/core.c'          ,
  'src/ast/pretty_print/expr_printers.c' ,
  'src/ast/pretty_print/lval_printers.c' ,
  'src/ast/pretty_print/stmt_printers.c' ,

  # Árvore sintática abstrata (expressões)
  'src/ast/expr/init_utils.c' ,
  'src/ast/expr/fold.c'       ,
  'src/ast/expr/arena.c'      ,

  # Árvore sintática abstrata (lvalues)
  'src/ast/lval/init_utils.c' ,
  'src/ast/lval/arena.c'      ,

  # Árvore sintática abstrata (instruções)
  'src/ast/stmt/init_utils.c' ,
  'src/ast/stmt/arena.c'      ,

  # Utilitários para strings
  'src/strings/hash.c'  ,
  'src/strings/lines.c' ,
  'src/strings/core.c'  ,
  'src/strings/view.c'  ,
  'src/strings/repo.c'  ,

  # Gerência de tipos
  'src/tipos/core.c'  ,
  'src/tipos/arena.c' ,

  # Análise sintática
  'src/parser/core.c'                ,
  'src/parser/expr/core.c'           ,
  'src/parser/expr/primary.c'        ,
  'src/parser/stmt/core.c'           ,
  'src/parser/stmt/conditionals.c'   ,
  'src/parser/stmt/loops.c'          ,
  'src/parser/stmt/blocks.c'         ,
  'src/parser/stmt/error_recovery.c' ,
  'src/parser/etc/lvalues.c'         ,
  'src/parser/etc/tipos.c'           ,
)

utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : utf8proc,
)
