library('perdiz_prelude', 'perdiz_prelude.c', 'perdiz_files.c',
  include_directories : include_dir,
  dependencies : utf8proc,
  install : true,
)
install_headers('perdiz_prelude.h')

datadir = get_option('datadir') / meson.project_name()
install_data('preludio.prd', install_dir : datadir)
