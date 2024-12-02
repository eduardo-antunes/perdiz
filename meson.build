project('rascunho', 'c',
  default_options : ['c_std=c11']
  )

inc_dir = include_directories('include')
sources = files(
  # Raiz do projeto
  'src/debug.c'       ,
  'src/main.c'        ,
  'src/tokens.c'      ,
  'src/unicode.c'     ,
  'src/loc.c'         ,

  # Análise léxica
  'src/scanner/core.c'        ,
  'src/scanner/numbers.c'     ,
  'src/scanner/identifiers.c' ,
  'src/scanner/text.c'        ,

  # Diagnósticos
  'src/diagnostics/vec.c'          ,
  'src/diagnostics/utils.c'        ,
  'src/diagnostics/pretty_print.c' ,

  # Árvore sintática abstrata
  'src/ast/expr_utils.c'   ,
  'src/ast/pretty_print.c' ,

  # Utilitários
  'src/utils/hash.c'        ,
  'src/utils/lines.c'       ,
  'src/utils/strings.c'     ,
  'src/utils/string_repo.c' ,

  # Gerência de memória
  'src/memory/utils.c'      ,
  'src/memory/expr_arena.c' ,
)

utf8proc = dependency('libutf8proc')
executable('rasc', sources,
  include_directories : inc_dir,
  dependencies : utf8proc,
  )
