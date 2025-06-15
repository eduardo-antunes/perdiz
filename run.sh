#!/bin/sh
# ------------------------------------------------------------------------------
# run.sh: utilitário de conveniência para compilar o programa (caso ele já não
# tenha sido compilado ou mudanças tenham sido feitas no código) e executá-lo
# em um comando só. Muito útil
#-------------------------------------------------------------------------------

ninja -C build && ./build/perdiz
