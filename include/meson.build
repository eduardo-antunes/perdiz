conf = configuration_data()
conf.set_quoted('perdiz_version', meson.project_version())

dev = get_option('perdiz_dev')
conf.set10('perdiz_dev', dev)

if dev
  conf.set_quoted('perdiz_data_dir', 'lib')
else
  prefix = get_option('prefix')
  datadir = prefix / get_option('datadir') / meson.project_name()
  conf.set_quoted('perdiz_data_dir', datadir)
endif

configure_file(
  input : 'projconfig.h.in',
  output : 'projconfig.h',
  configuration : conf,
)
