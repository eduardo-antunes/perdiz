#pragma once

#include <stddef.h>
#include <stdint.h>
#include "string/view.h"

// Auto-explicativo, usado para implementações de hashmap e hashset
uint64_t hash_sv(StringView str);
