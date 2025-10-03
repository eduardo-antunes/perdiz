#!/bin/sh
# ------------------------------------------------------------------------------
# make_deb.sh: executa o processo exato para geração do pacote debian,
# utilizando a suite de ferramentas do debhelper. O processo baseia-se nos
# arquivos no diretório debian na branch debian/latest; tais arquivos foram
# inicialmente gerados via debmake e preenchidos com os dados do projeto.
# Eles devem ser alterados somente quando a ideia é lançar uma nova versão.
#
# Ao final da execução do script dentro da pasta perdiz, haverá um diretório
# irmão dessa pasta chamado perdiz-deb. O pacote gerado estará em seu interior.
# NOTA: ao atualizar a versão nos arquivos em debian/, atualize a variável
# perdiz_version (e perdiz_revision) aqui! MUITO IMPORTANTE.
# ------------------------------------------------------------------------------

perdiz_version='1.0.0'
perdiz_revision='1'

# Assume que a pasta atual é a pasta do projeto (razoável)
# e cria o diretório apropriado
original_dir="$PWD"
perdiz_dir="$(basename "$PWD")"
perdiz_src_dir="perdiz-${perdiz_version}"
cd ..; mkdir perdiz-deb; cd perdiz-deb
cp -r "../$perdiz_dir" "$perdiz_src_dir"

# Apagamos algumas coisas desnecessárias no diretório fonte:
# coisas do git, diretórios build e .cache, docs e entradas
cd "$perdiz_src_dir"
rm -rf .cache .git build docs entradas
rm .gitignore
rm make_deb.sh # esse próprio script também é desnecessário!
cd ..

# Criamos o tarball do código-fonte. Veja o xkcd 1168
perdiz_tar_name="perdiz_${perdiz_version}-${perdiz_revision}.orig.tar.gz"
tar czf "$perdiz_tar_name" "$perdiz_src_dir"

# Configuramos a geração do pacote para utilizar meson e efetuamos a geração
cd "$perdiz_src_dir"
dh_auto_configure --buildsystem=meson
dpkg-buildpackage --root-command=fakeroot --unsigned-source --unsigned-changes

# Pronto! Regressamos ao diretório original
cd "$original_dir"
